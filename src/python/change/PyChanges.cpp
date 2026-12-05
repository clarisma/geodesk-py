// Copyright (c) 2024 Clarisma / GeoDesk contributors
// SPDX-License-Identifier: LGPL-3.0-only

#include "PyChanges.h"
#include <clarisma/data/HashMap.h>
#include <clarisma/io/FilePath.h>
#include "Changes.h"
#include "ChangeSpec.h"
#include "ChangeWriter.h"
#include "PyChangedFeature.h"
#include "python/feature/PyFeature.h"
#include "python/util/util.h"

using namespace clarisma;

PyChanges* PyChanges::createNew(PyTypeObject* type, PyObject* args, PyObject* kwargs)
{
	PyChanges* self = (PyChanges*)TYPE.tp_alloc(&TYPE, 0);
	if (self)
	{
		self->changes_ = new Changes(nullptr);	// TODO: tags
	}
	return self;
}

void PyChanges::dealloc(PyChanges* self)
{
	self->changes_->clear();
	self->changes_->release();
    Py_TYPE(self)->tp_free(self);
}

PyObject* PyChanges::getattro(PyChanges* self, PyObject *attr)
{
	// TODO
	Py_RETURN_NONE;
}


/*
PyObject* PyChanges::repr(PyChanges* self)
{
	// TODO
	Py_RETURN_NONE;
}

PyObject* PyChanges::richcompare(PyChanges* self, PyObject* other, int op)
{
	// TODO
	Py_RETURN_NONE;
}
 */

PyObject* PyChanges::str(PyChanges* self)
{
	// TODO
	Py_RETURN_NONE;
}


PyObject* PyChanges::createFeature(PyChanges* self, PyObject* const* args, Py_ssize_t argCount, PyObject* kwargs)
{
	ChangeSpec spec(self->changes_,
		ChangeSpec::GEOMETRY |
		ChangeSpec::COORDINATE |
		ChangeSpec::NODES |
		ChangeSpec::MEMBERS);
	if (!spec.parse(args, argCount, kwargs)) return nullptr;
	return spec.create();
}

PyObject* PyChanges::modifyFeature(PyChanges* self, PyObject* const* args, Py_ssize_t argCount, PyObject* kwargs)
{
	if (argCount == 0)
	{
		PyErr_SetString(PyExc_TypeError,
			"Expected Feature or Iterable[Feature]");
		return nullptr;
	}
	PyChangedFeature* changed =
		(PyChangedFeature*)getitem(self, PyTuple_GET_ITEM(args, 0));
	if (!changed) return nullptr;

	ChangeSpec spec(self->changes_,
		ChangeSpec::COORDINATE |
		ChangeSpec::NODES |
		ChangeSpec::MEMBERS);
	if (!spec.parse(args+1, argCount - 1, kwargs)) return nullptr;

	// TODO: multiple features
	spec.applyTo(changed);
	return changed;
}

PyObject* PyChanges::deleteFeature(PyChanges* self, PyObject* args, PyObject* kwargs)
{
	// Dummy implementation
	Py_RETURN_NONE;
}

PyObject* PyChanges::validate(PyChanges* self, PyObject* args, PyObject* kwargs)
{
	// Dummy implementation
	Py_RETURN_TRUE;
}

PyObject* PyChanges::save(PyChanges* self, PyObject* args, PyObject* kwargs)
{
	PyObject* fileNameObj = Python::checkSingleArg(args, kwargs, &PyUnicode_Type);
	if (!fileNameObj) return nullptr;
	std::string_view fileName = Python::stringAsStringView(fileNameObj);
	std::string fileNameWithExt = FilePath::withDefaultExtension(fileName, ".osc");
	std::string_view ext = FilePath::extension(fileNameWithExt);
	ChangeWriter writer(fileNameWithExt.c_str());
	writer.write(self->changes_, (ext != ".osm" && ext != ".xml"));
	Py_RETURN_NONE;
}

PyObject* PyChanges::getitem(PyChanges* self, PyObject* key)
{
	if (Py_TYPE(key) == &PyFeature::TYPE)
	{
		return self->changes_->modify((PyFeature*)key);
	}
	if (Py_TYPE(key) == &PyAnonymousNode::TYPE)
	{
		return self->changes_->modify((PyAnonymousNode*)key);
	}
	if (Py_TYPE(key) == &PyUnicode_Type)
	{
		return self->changes_->getTag(key);
	}
	PyErr_SetString(PyExc_TypeError, "Expected Feature or string");
	return nullptr;
}


int PyChanges::setitem(PyChanges* self, PyObject* key, PyObject* value)
{
	if (PyUnicode_Check(key))
	{
		return self->changes_->setTag(key, value);
	}
	PyErr_SetString(PyExc_TypeError, "key: Expected string");
	return -1;
}



PyMappingMethods PyChanges::MAPPING_METHODS =
{
	nullptr,         // mp_length (optional)
	(binaryfunc)getitem,         // mp_subscript
	(objobjargproc)setitem       // mp_ass_subscript
};

PyMethodDef PyChanges::METHODS[] =
{
	{
		"create",
		(PyCFunction)createFeature,
		METH_FASTCALL | METH_KEYWORDS,
		"Create a new feature"
	},
	{
		"modify",
		(PyCFunction)modifyFeature,
		METH_FASTCALL | METH_KEYWORDS,
		"Modify a feature"
	},
	{
		"delete",
		(PyCFunction)deleteFeature,
		METH_VARARGS | METH_KEYWORDS,
		"Delete a feature"
	},
	{
		"validate",
		(PyCFunction)validate,
		METH_VARARGS | METH_KEYWORDS,
		"Validate all changes"
	},
	{
		"save",
		(PyCFunction)save,
		METH_VARARGS | METH_KEYWORDS,
		"Save changes as .osc file"
	},
	{nullptr, nullptr, 0, nullptr}
};


PyTypeObject PyChanges::TYPE =
{
	.tp_name = "geodesk.Changes",
	.tp_basicsize = (Py_ssize_t)sizeof(PyChanges),
	.tp_dealloc = (destructor)dealloc,
	// .tp_repr = (reprfunc)repr,
	.tp_as_mapping = &MAPPING_METHODS,
	.tp_str = (reprfunc)str,
	// .tp_getattro = (getattrofunc)getattro,
	.tp_flags = Py_TPFLAGS_DEFAULT, // | Py_TPFLAGS_DISALLOW_INSTANTIATION,
	.tp_doc = "Changes objects",
	.tp_methods = METHODS,
	.tp_new = (newfunc)createNew,
	// .tp_richcompare = (richcmpfunc)richcompare,
};


// Copyright (c) 2024 Clarisma / GeoDesk contributors
// SPDX-License-Identifier: LGPL-3.0-only

#include "filters.h"
#include "python/feature/PyFeature.h"


PyFeatures* filters::members_of(PyFeatures* self, PyObject* args, PyObject* kwargs)
{
	PyObject* arg = (PyFeature*)Python::checkSingleArg(args, kwargs, "Feature");
	if (arg == NULL) return NULL;

	if (arg->ob_type == &PyFeature::TYPE)
	{
		PyFeature* feature = (PyFeature*)arg;
		if (feature->feature.isRelation())
		{
			return self->withMembersOf(feature->store, RelationPtr(feature->feature));
		}
		if (feature->feature.isWay())
		{
			// TODO: Should this only return feature nodes?
			return self->withNodesOf(feature->store, WayPtr(feature->feature));
		}
		return PyFeatures::getEmpty();
	}
	if (arg->ob_type == &PyAnonymousNode::TYPE)
	{
		return PyFeatures::getEmpty();
	}

	PyErr_Format(PyExc_TypeError, "Expected Feature (instead of %s)", arg->ob_type->tp_name);
	return NULL;
}

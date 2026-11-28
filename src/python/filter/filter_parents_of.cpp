// Copyright (c) 2024 Clarisma / GeoDesk contributors
// SPDX-License-Identifier: LGPL-3.0-only

#include "filters.h"
#include "python/feature/PyFeature.h"


PyFeatures* filters::parents_of(PyFeatures* self, PyObject* args, PyObject* kwargs)
{
	PyObject* arg = (PyFeature*)Python::checkSingleArg(args, kwargs, "Feature");
	if (arg == NULL) return NULL;

	if (arg->ob_type == &PyFeature::TYPE)
	{
		PyFeature* feature = (PyFeature*)arg;
		return self->withParentsOf(feature->store, feature->feature);
	}
	if (arg->ob_type == &PyAnonymousNode::TYPE)
	{
		Coordinate xy(((PyAnonymousNode*)arg)->x_, ((PyAnonymousNode*)arg)->y_);
		return self->withParentWaysOf(((PyAnonymousNode*)arg)->store, xy);
		// Returns an empty set if this feature set does not include any ways
	}

	PyErr_Format(PyExc_TypeError, "Expected Feature (instead of %s)", arg->ob_type->tp_name);
	return NULL;
}

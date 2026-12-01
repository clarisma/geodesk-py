// Copyright (c) 2025 Clarisma / GeoDesk contributors
// SPDX-License-Identifier: LGPL-3.0-only

#pragma once
#include "PyChangedFeature.h"
#include <clarisma/data/HashMap.h>
#include <clarisma/util/RefCounted.h>
#include <geodesk/geom/Coordinate.h>
#include <geodesk/geom/FixedLonLat.h>
#include "python/util/PythonPtr.h"

using PyChangedFeaturePtr = PythonPtr<PyChangedFeature>;

class Changes : public clarisma::RefCounted
{
public:
    explicit Changes(PyObject* tags);

    void clear();

    PyChangedFeature* createNode(FixedLonLat lonLat);
    PyChangedFeature* createNode(PyObject* first, PyObject* second);
    PyChangedFeature* createFeature2D(int type, PyObject* children);
    PyChangedFeature* createWay(PyObject* children)
    {
        return createFeature2D(PyChangedFeature::Type::WAY, children);
    }
    PyChangedFeature* createRelation(PyObject* children)
    {
        return createFeature2D(PyChangedFeature::Type::RELATION, children);
    }
    PyChangedFeature* modify(const FeatureStore* store, uint64_t id, Coordinate xy);
    PyChangedFeature* modify(const FeatureStore* store, FeaturePtr feature);
    PyChangedFeature* modify(PyFeature* feature);
    PyChangedFeature* modify(PyAnonymousNode* feature);
    PyChangedFeature* tryModify(PyObject* obj);

    PyObject* getTag(PyObject* key) const;
    int setTag(PyObject* key, PyObject* value);
    PyObject* borrowOuter() const { return outerString_.get(); }
    PyObject* borrowInner() const { return innerString_.get(); }

private:
    void addCreated(PyChangedFeature* f);

    bool live_ = true;
    clarisma::HashMap<FixedLonLat, PyChangedFeaturePtr> createdAnonNodes_;
    clarisma::HashMap<Coordinate, PyChangedFeaturePtr> existingAnonNodes_;
    std::vector<PyChangedFeaturePtr> created_[3];
    clarisma::HashMap<uint64_t, PyChangedFeaturePtr> existing_[3];
    PyObjectPtr tags_;              // dictionary of changeset tags
    PyObjectPtr outerString_;
    PyObjectPtr innerString_;

    friend class ChangeWriter;
};

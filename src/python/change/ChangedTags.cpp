// Copyright (c) 2024 Clarisma / GeoDesk contributors
// SPDX-License-Identifier: LGPL-3.0-only

#include "ChangedTags.h"
#include <clarisma/util/StringBuilder.h>
#include <geodesk/feature/FeatureStore.h>
#include <geodesk/feature/TagIterator.h>
#include "python/feature/PyFeature.h"
#include "python/util/PythonPtr.h"
#include "python/util/util.h"


bool ChangedTags::addTag(PyObject* key, PyObject* value)
{
    assert(key);
    assert(value);
    if (!checkKey(key)) return false;
    PyObject* coerced = nullptr;
    if (value != Py_None && (!PySequence_Check(value)
            || PySequence_Size(value) > 0)) [[likely]]
    {
        coerced = coerceValue(value);
    }
    if (!coerced) return false;
    Py_INCREF(key);     // coerced is already a new ref (or null)
    tags_.emplace_back(key, coerced);
    return true;
}

bool ChangedTags::addFromSequence(PyObject* seq)
{
    Py_ssize_t n = PySequence_Fast_GET_SIZE(seq);
    PyObject **items = PySequence_Fast_ITEMS(seq);
    for (int i = 0; i < n; i++)
    {
        PyObject* item = items[i];
        PyObject* key;
        PyObject* value;
        if (PyUnicode_Check(item))		// coord pair or tag
        {
            if (i+1 >= n)
            {
                errorExpectedTag();
                return false;
            }
            key = item;
            i++;
            value = items[i];
        }
        else
        {
            PyObject *childSeq = PySequence_Fast(item,
                "Expected a key/value pair");
            if (!childSeq) return false;
            Py_ssize_t tupleSize = PySequence_Fast_GET_SIZE(childSeq);
            if (tupleSize != 2)
            {
                Py_DECREF(childSeq);
                errorExpectedTag();
                return false;
            }
            key = PyTuple_GET_ITEM(childSeq, 0);
            value = PyTuple_GET_ITEM(childSeq, 1);
            Py_DECREF(childSeq);
            // TODO: is this safe, or do we need to keep the ref???
        }
        if (!addTag(key, value)) return false;
    }
    return true;
}


bool ChangedTags::addFrom(PyObject *obj)
{
    // TODO: Ideally, we want to be able to accept any iterable
    if (PyDict_Check(obj)) return addFromDict(obj);
    PyObject *seq = PySequence_Fast(obj, "Expected a sequence");
    if (!seq) return false;		// should never happen
    bool ok = addFromSequence(seq);
    Py_DECREF(seq);
    return ok;
}

// TODO: limit the number of tags?
// TODO: consistent errors
bool ChangedTags::addFromIterable(PyObject* seq)
{
    PyObjectPtr iter(Python::getPairIterator(seq));
    if (!iter) return false;

    for (;;)
    {
        PyObjectPtr item(PyIter_Next(iter.get()));
        if (!item) break;
        PyObjectPtr pair(PySequence_Fast(
            item.get(), "expected a key-value pair"));
        if (!pair) return false;

        if (PySequence_Fast_GET_SIZE(pair.get()) != 2)
        {
            PyErr_SetString(PyExc_ValueError, "expected a key-value pair");
            return false;
        }

        PyObject* key = PySequence_Fast_GET_ITEM(pair.get(), 0);
        PyObject* value = PySequence_Fast_GET_ITEM(pair.get(), 1);
        if (!addTag(key, value)) return false;
    }
    return !PyErr_Occurred();
}


bool ChangedTags::addFromDict(PyObject* dict)
{
    PyObject* key;
    PyObject* value;
    Py_ssize_t pos = 0;

    while (PyDict_Next(dict, &pos, &key, &value))
    {
        if (!addTag(key, value)) return false;
    }
    return true;
}

bool ChangedTags::applyTo(PyObject* dict) const
{
    for (Tag tag : tags_)
    {
        if (tag.value)  [[likely]]
        {
            if (PyDict_SetItem(dict, tag.key, tag.value) < 0)
            {
                return false;
            }
        }
        else
        {
            if (PyDict_DelItem(dict, tag.key) < 0)
            {
                // Treat "missing key" as a no-op, not an error
                if (!PyErr_ExceptionMatches(PyExc_KeyError)) return false;
                PyErr_Clear();
            }
        }
    }
    return true;
}


void ChangedTags::errorExpectedTag()
{
    PyErr_SetString(PyExc_TypeError, "Expected a key/value pair");
}


PyObject* ChangedTags::coerceValue(PyObject* value)
{
    if (PyUnicode_Check(value)) return Python::newRef(value);
    return coerceNonStringValue(value, true);
}


PyObject* ChangedTags::coerceNonStringValue(PyObject* value, bool allowSequence)
{
    // check for bool must come before numeric
    if (value == Py_True || value == Py_False)
    {
        return PyUnicode_FromString(
            value == Py_True ? "yes" : "no");
            // TODO: cache yes/no?
    }
    if (PyNumber_Check(value)) return PyObject_Str(value);
    if (!allowSequence || !PySequence_Check(value))
    {
        PyErr_SetString(PyExc_ValueError,
            "tag value must be str, number, bool, or sequence thereof");
        return nullptr;
    }
    PyObject* seq = PySequence_Fast(value, "expected sequence");
    if (!seq) return nullptr;
    clarisma::StringBuilder str;

    Py_ssize_t n = PySequence_Fast_GET_SIZE(seq);
    PyObject** items = PySequence_Fast_ITEMS(seq);
    for (Py_ssize_t i = 0; i < n; ++i)
    {
        if (i > 0) str << ';';
        PyObject* item = items[i];
        if (PyUnicode_Check(item))
        {
            str << Python::stringAsStringView(item);
        }
        else
        {
            PyObject* coerced = coerceNonStringValue(item, false);
            if (!coerced)
            {
                Py_DECREF(seq);
                return nullptr;
            }
            str << Python::stringAsStringView(coerced);
            Py_DECREF(coerced);
        }
    }
    Py_DECREF(seq);
    return Python::toStringObject(static_cast<std::string_view>(str));
}


PyObject* ChangedTags::createTags(PyObject* original)
{
    if (original && Py_TYPE(original) == &PyFeature::TYPE)
    {
        PyFeature* feature = (PyFeature*)original;
        return createTags(feature->store, feature->feature);
    }
    return PyDict_New();
}


bool ChangedTags::hasTags(PyObject* original)
{
    if (!original || Py_TYPE(original) != &PyFeature::TYPE)
    {
        return false;
    }
    FeaturePtr feature = ((PyFeature*)original)->feature;
    assert(!feature.isNull());
    return !feature.tags().isEmpty() && !feature.isExceptionNode();
        // We need to check for exception node because we
        // don't treat geodesk::duplicate and geodesk::orphan
        // as real tags
}

PyObject* ChangedTags::createTags(const FeatureStore* store, FeaturePtr feature)
{
    PyObject* dict = PyDict_New();
    if (!dict) return nullptr;

    if (feature.isExceptionNode())  [[unlikely]]
    {
        return dict;    // don't return geodesk:duplicate/orphan
    }

    // TODO: Use TalkWalker, can get global keys as shared string objects
    TagIterator iter(feature.tags(), store->strings());
    for (;;)
    {
        auto [keyStr, tagBits] = iter.next();
        if (keyStr == nullptr) break;

        PyObject* key = Python::toStringObject(keyStr->data(), keyStr->length());
        if (!key)
        {
            Py_DECREF(dict);
            return nullptr;
        }

        PyObject* value = iter.tags().valueAsString(tagBits, store->strings());
        if (!value)
        {
            Py_DECREF(key);
            Py_DECREF(dict);
            return nullptr;
        }

        if (PyDict_SetItem(dict, key, value) < 0)
        {
            Py_DECREF(key);
            Py_DECREF(value);
            Py_DECREF(dict);
            return nullptr;
        }

        Py_DECREF(key);
        Py_DECREF(value);
    }
    return dict;
}

bool ChangedTags::checkKey(PyObject* key)
{
    if (!PyUnicode_Check(key))
    {
        PyErr_SetString(PyExc_ValueError, "key must be str");
        return false;
    }
    if (PyUnicode_GetLength(key) == 0)
    {
        PyErr_SetString(PyExc_ValueError, "key string cannot be empty");
        return false;
    }
    return true;
}

bool ChangedTags::setKeyValue(PyObject* parent, PyObject* tags,
    PyObject* key, PyObject* value)
{
    (void)parent;  // currently unused; kept for future context needs

    if (!checkKey(key)) return false;

    if (value)
    {
        if (value != Py_None && (!PySequence_Check(value)
            || PySequence_Size(value) > 0)) [[likely]]
        {
            PyObject* coerced = coerceValue(value);
            if (!coerced) return false;
            int rc = PyDict_SetItem(tags, key, coerced);
            Py_DECREF(coerced);
            return rc == 0;
        }
    }
    if (PyDict_DelItem(tags, key) == 0) return true;
    // Treat "missing key" as a no-op, not an error
    if (!PyErr_ExceptionMatches(PyExc_KeyError)) return false;
    PyErr_Clear();
    return true;
}








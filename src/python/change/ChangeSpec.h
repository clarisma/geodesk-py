// Copyright (c) 2024 Clarisma / GeoDesk contributors
// SPDX-License-Identifier: LGPL-3.0-only

#pragma once
#include <geos_c.h>
#include <geodesk/geom/FixedLonLat.h>
#include "python/util/PythonPtr.h"
#include "ChangedTags.h"

using namespace geodesk;
class Changes;
class PyChangedFeature;

/*
	A ChangeSpec accepts:
	- one of the following (optional for modify, required for create):
		- CoordinateLike
		- pair of args that are num (treated as CoordinateLike)
		- Geometry					# create() only
		- Iterable[NodeLike]
		- Iterable[Member]
		- nodes=Iterable[NodeLike]
		- members=Iterable[Member]
		- lon=num/lat=num
		- x=num/y=num
		- shape=Geometry			# create() only
	- zero or more: TagSource
	- zero or more: pair of args (first is str, second is TagValue)
	- tags=TagSource

	- The positional arguments can appear in any order
	- kwargs that are not x/y/lon/lat/tags/nodes/members/shape are treated as tags
    - If `tags` is present, it is used to populate the temporary tags dict first
    - All other tag arguments are then added to the tags dict
    - Duplicate tags are not errors, later tags replace earlier ones
    - Tags are applied in the following order tags=, kwarg tags, then
      positional tag sources in the order of their appearance
    - A tag value of `None` or empty string/sequence deletes the given tag
      (For create(), this can be used to supply a template of tags via the
      tags= kwarg, then selectively remove tags by specifying key="")
    - For create(), a positional that could be either Iterable[NodeLike] or
	  Iterable[Member] is always interpreted as Iterable[NodeLike] (wrapping
	  at least one NodeLike into a member tuple would make it an Iterable[Member]);
	  for modify(), the underlying type (way or relation) is determinant
	- For modify(), the supplied geometry argument must be compatible with
	  the underlying type:
    - node: Point or CoordinateLike
    - way: LineString, LinearRing, simple Polygon or Iterable[NodeLike]
    - relation: any

	Types:

	- TagValue=TagValueItem|Sequence[TagValueItem]
	- TagValueItem=str|num|bool|None
	- Tag=TupleLike[str,TagValue]
	- TagSource=Tag|Iterable[Tag]|Mapping[str,TagValue]
	- NodeLike=CoordinateLike|CFeature  # where CFeature must be a node
    - CFeature=Feature|ChangedFeature|AnonymousNode
	- CoordinateLike=Coordinate|Point|TupleLike[num,num]
	- CMemberFeature=CFeature|Geometry|CoordinateLike
	- Member=CMemberFeature|Tuple[CMemberFeature,str]

    - TupleLike can be any Sequence with 2 items
	- Careful! numpy numbers can be a Sequence, always check for Sequence
	  before Number

	- Validate keys at creation time:
	  - max chars
	  - must not be empty
	  - no odd chars

	- Honor "type" passed by user; don't replace with "multipolygon"

	- Accept numpy.bool_?
*/
class ChangeSpec
{
public:
	ChangeSpec(Changes* changes, int accept) :
		changes_(changes), accept_(accept)
	{
		assert(changes);
	}

	// TODO: change to:
	//  bool parse(PyObject* const* args, Py_ssize_t nargs, PyObject* kwargs);
	bool parse(PyObject* const* args, size_t argCount, PyObject* kwargs);
	PyChangedFeature* create();
	bool applyTo(PyChangedFeature* feature) const;

	enum
	{
		GEOMETRY = 1 << 0,
		COORDINATE = 1 << 1,
		NODES = 1 << 2,
		MEMBERS = 1 << 3
	};

private:
	struct Tag
	{
		PyObject* key;
		PyObject* value;
	};

	PyObject* acceptSequence(PyObject* seq, int accept);
	static const char* shapeTypeName(int shapeType);
	bool acceptShapeType(int shapeType);
	bool acceptSequenceArg(PyObject* seq);
	bool acceptCoordinate(PyObject* first, PyObject* second);
	bool acceptChildSequence(PyObject* seq);
	PyChangedFeature* acceptMember(PyObject* obj);
	bool changeTags(PyChangedFeature* feature) const;

	static void errorExpectedTag();

	Changes* changes_ = nullptr;
	int accept_ = 0;
	int received_ = 0;
	FixedLonLat coordinate_;
	PyObjectPtr children_;
	ChangedTags tags_;
	const GEOSGeometry* geom_ = nullptr;
};

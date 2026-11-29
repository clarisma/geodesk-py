# Copyright (c) 2024 Clarisma / GeoDesk contributors
# SPDX-License-Identifier: LGPL-3.0-only

import pytest

if __name__ == '__main__':
    """
    features = Features('c:\\geodesk\\tests\\de.gol')
    routes = features('r[route=bicycle]')
    for rel in routes:
        print(rel)
        for member in rel:
            print(f"- {member} as {member.role}")
    """
    
    # pytest.main(["-rA", "-s", "--durations=9999"])
    # pytest.main(["test_features.py::test_query_parser", "-rA", "--durations=9999"])
    # pytest.main(["test_rtree.py::test_rtree", "-rA", "--durations=9999"])
    # pytest.main(["test_polygonizer.py::test_polygonizer", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_within.py::test_within", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_ways.py::test_waynode_match", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_box.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_area.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["format/test_map.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_match.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_crosses.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_map.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_fast_within.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_intersects.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_performance.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_coordinate.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_format.py::test_numeric_custom_ids", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_build.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["geom/test_mercator.py::test_issue_64", "-rA", "-s", "--durations=9999"])
    # pytest.main(["feature/test_waynodes.py::test_waynodes", "-rA", "-s", "--durations=9999"])
    # pytest.main(["feature/test_query_by_id.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_debug.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["filter/test_containing.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["geom/test_buffer.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["filter/test_with_role.py::test_with_role_and_min_and_max_area", "-rA", "-s", "--durations=9999"])
    # pytest.main(["geom/test_area.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["geom/test_length.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["filter/test_intersecting.py::test_intersecting_contains_mp", "-rA", "-s", "--durations=9999"])
    # pytest.main(["feature/test_bounds.py", "-rA", "--durations=9999"])
    # pytest.main(["filter/test_around.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["filter/test_containing.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["filter/test_around.py::test_around_lon_lat", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_performance.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["change/test_change.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["filter/test_intersecting.py::test_intersecting_contains_mp", "-rA", "-s", "--durations=9999"])
    # pytest.main(["geom/test_centroid.py", "-rA", "-s", "--durations=9999"])
    # pytest.main(["test_parents.py::test_parent_relations", "-rA", "-s", "--durations=9999"])
    pytest.main(["test_concur.py", "-rA", "-s", "--durations=9999"])

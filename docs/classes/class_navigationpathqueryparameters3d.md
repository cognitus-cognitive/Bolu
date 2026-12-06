# NavigationPathQueryParameters3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Provides parameters for 3D navigation path queries.**

## Description

By changing various properties of this object, such as the start and target position, you can configure path queries to the [NavigationServer3D](class_navigationserver3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| `RID[]` | `excluded_regions` | `[]` |
| `RID[]` | `included_regions` | `[]` |
| [RID](class_rid.md) | `map` | `RID()` |
| [int](class_int.md) | `metadata_flags` | `7` |
| [int](class_int.md) | `navigation_layers` | `1` |
| [int](class_int.md) | `path_postprocessing` | `0` |
| [float](class_float.md) | `path_return_max_length` | `0.0` |
| [float](class_float.md) | `path_return_max_radius` | `0.0` |
| [float](class_float.md) | `path_search_max_distance` | `0.0` |
| [int](class_int.md) | `path_search_max_polygons` | `4096` |
| [int](class_int.md) | `pathfinding_algorithm` | `0` |
| [float](class_float.md) | `simplify_epsilon` | `0.0` |
| [bool](class_bool.md) | `simplify_path` | `false` |
| [Vector3](class_vector3.md) | `start_position` | `Vector3(0, 0, 0)` |
| [Vector3](class_vector3.md) | `target_position` | `Vector3(0, 0, 0)` |

## Enumerations & Constants

- [PathfindingAlgorithm] `PATHFINDING_ALGORITHM_ASTAR = 0` — The path query uses the default A* pathfinding algorithm.
- [PathPostProcessing] `PATH_POSTPROCESSING_CORRIDORFUNNEL = 0` — Applies a funnel algorithm to the raw path corridor found by the pathfinding algorithm. This will result in the shortest path possible inside the path corridor. This postprocessing very much depends on the navigation mesh polygon layout and the created corridor. Especially tile- or gridbased layouts can face artificial corners with diagonal movement due to a jagged path corridor imposed by the cell shapes.
- [PathPostProcessing] `PATH_POSTPROCESSING_EDGECENTERED = 1` — Centers every path position in the middle of the traveled navigation mesh polygon edge. This creates better paths for tile- or gridbased layouts that restrict the movement to the cells center.
- [PathPostProcessing] `PATH_POSTPROCESSING_NONE = 2` — Applies no postprocessing and returns the raw path corridor as found by the pathfinding algorithm.
- [PathMetadataFlags] `PATH_METADATA_INCLUDE_NONE = 0` — Don't include any additional metadata about the returned path.
- [PathMetadataFlags] `PATH_METADATA_INCLUDE_TYPES = 1` — Include the type of navigation primitive (region or link) that each point of the path goes through.
- [PathMetadataFlags] `PATH_METADATA_INCLUDE_RIDS = 2` — Include the [RID](class_rid.md)s of the regions and links that each point of the path goes through.
- [PathMetadataFlags] `PATH_METADATA_INCLUDE_OWNERS = 4` — Include the `ObjectID`s of the [Object](class_object.md)s which manage the regions and links each point of the path goes through.
- [PathMetadataFlags] `PATH_METADATA_INCLUDE_ALL = 7` — Include all available metadata about the returned path.

## Property Descriptions

### `excluded_regions` (`RID[]`)

The list of region [RID](class_rid.md)s that will be excluded from the path query. Use `NavigationRegion3D.get_rid` to get the [RID](class_rid.md) associated with a [NavigationRegion3D](class_navigationregion3d.md) node.
			**Note:** The returned array is copied and any changes to it will not update the original property value. To update the value you need to modify the returned array, and then set it to the property again.

### `included_regions` (`RID[]`)

The list of region [RID](class_rid.md)s that will be included by the path query. Use `NavigationRegion3D.get_rid` to get the [RID](class_rid.md) associated with a [NavigationRegion3D](class_navigationregion3d.md) node. If left empty all regions are included. If a region ends up being both included and excluded at the same time it will be excluded.
			**Note:** The returned array is copied and any changes to it will not update the original property value. To update the value you need to modify the returned array, and then set it to the property again.

### `map` (`RID`)

The navigation map [RID](class_rid.md) used in the path query.

### `metadata_flags` (`int`)

Additional information to include with the navigation path.

### `navigation_layers` (`int`)

The navigation layers the query will use (as a bitmask).

### `path_postprocessing` (`int`)

The path postprocessing applied to the raw path corridor found by the `pathfinding_algorithm`.

### `path_return_max_length` (`float`)

The maximum allowed length of the returned path in world units. A path will be clipped when going over this length. A value of `0` or below counts as disabled.

### `path_return_max_radius` (`float`)

The maximum allowed radius in world units that the returned path can be from the path start. The path will be clipped when going over this radius. A value of `0` or below counts as disabled.
			**Note:** This will perform a sphere shaped clip operation on the path with the first path position being the sphere's center position.

### `path_search_max_distance` (`float`)

The maximum distance a searched polygon can be away from the start polygon before the pathfinding cancels the search for a path to the (possibly unreachable or very far away) target position polygon. In this case the pathfinding resets and builds a path from the start polygon to the polygon that was found closest to the target position so far. A value of `0` or below counts as unlimited. In case of unlimited the pathfinding will search all polygons connected with the start polygon until either the target position polygon is found or all available polygon search options are exhausted.

### `path_search_max_polygons` (`int`)

The maximum number of polygons that are searched before the pathfinding cancels the search for a path to the (possibly unreachable or very far away) target position polygon. In this case the pathfinding resets and builds a path from the start polygon to the polygon that was found closest to the target position so far. A value of `0` or below counts as unlimited. In case of unlimited the pathfinding will search all polygons connected with the start polygon until either the target position polygon is found or all available polygon search options are exhausted.

### `pathfinding_algorithm` (`int`)

The pathfinding algorithm used in the path query.

### `simplify_epsilon` (`float`)

The path simplification amount in worlds units.

### `simplify_path` (`bool`)

If `true` a simplified version of the path will be returned with less critical path points removed. The simplification amount is controlled by `simplify_epsilon`. The simplification uses a variant of Ramer-Douglas-Peucker algorithm for curve point decimation.
			Path simplification can be helpful to mitigate various path following issues that can arise with certain agent types and script behaviors. E.g. "steering" agents or avoidance in "open fields".

### `start_position` (`Vector3`)

The pathfinding start position in global coordinates.

### `target_position` (`Vector3`)

The pathfinding target position in global coordinates.

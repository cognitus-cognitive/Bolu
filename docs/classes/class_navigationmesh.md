# NavigationMesh

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A navigation mesh that defines traversable areas and obstacles.**

## Description

A navigation mesh is a collection of polygons that define which areas of an environment are traversable to aid agents in pathfinding through complicated spaces.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `agent_height` | `1.5` |
| [float](class_float.md) | `agent_max_climb` | `0.25` |
| [float](class_float.md) | `agent_max_slope` | `45.0` |
| [float](class_float.md) | `agent_radius` | `0.5` |
| [float](class_float.md) | `border_size` | `0.0` |
| [float](class_float.md) | `cell_height` | `0.25` |
| [float](class_float.md) | `cell_size` | `0.25` |
| [float](class_float.md) | `detail_sample_distance` | `6.0` |
| [float](class_float.md) | `detail_sample_max_error` | `1.0` |
| [float](class_float.md) | `edge_max_error` | `1.3` |
| [float](class_float.md) | `edge_max_length` | `0.0` |
| [AABB](class_aabb.md) | `filter_baking_aabb` | `AABB(0, 0, 0, 0, 0, 0)` |
| [Vector3](class_vector3.md) | `filter_baking_aabb_offset` | `Vector3(0, 0, 0)` |
| [bool](class_bool.md) | `filter_ledge_spans` | `false` |
| [bool](class_bool.md) | `filter_low_hanging_obstacles` | `false` |
| [bool](class_bool.md) | `filter_walkable_low_height_spans` | `false` |
| [int](class_int.md) | `geometry_collision_mask` | `4294967295` |
| [int](class_int.md) | `geometry_parsed_geometry_type` | `2` |
| [int](class_int.md) | `geometry_source_geometry_mode` | `0` |
| [StringName](class_stringname.md) | `geometry_source_group_name` | `&"navigation_mesh_source_group"` |
| [float](class_float.md) | `region_merge_size` | `20.0` |
| [float](class_float.md) | `region_min_size` | `2.0` |
| [int](class_int.md) | `sample_partition_type` | `0` |
| [float](class_float.md) | `vertices_per_polygon` | `6.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_polygon(polygon: PackedInt32Array)` |
| `void` | `clear()` |
| `void` | `clear_polygons()` |
| `void` | `create_from_mesh(mesh: Mesh)` |
| [bool](class_bool.md) | `get_collision_mask_value(layer_number: int) const` |
| [PackedInt32Array](class_packedint32array.md) | `get_polygon(idx: int)` |
| [int](class_int.md) | `get_polygon_count() const` |
| [PackedVector3Array](class_packedvector3array.md) | `get_vertices() const` |
| `void` | `set_collision_mask_value(layer_number: int, value: bool)` |
| `void` | `set_vertices(vertices: PackedVector3Array)` |

## Enumerations & Constants

- [SamplePartitionType] `SAMPLE_PARTITION_WATERSHED = 0` — Watershed partitioning. Generally the best choice if you precompute the navigation mesh, use this if you have large open areas.
- [SamplePartitionType] `SAMPLE_PARTITION_MONOTONE = 1` — Monotone partitioning. Use this if you want fast navigation mesh generation.
- [SamplePartitionType] `SAMPLE_PARTITION_LAYERS = 2` — Layer partitioning. Good choice to use for tiled navigation mesh with medium and small sized tiles.
- [SamplePartitionType] `SAMPLE_PARTITION_MAX = 3` — Represents the size of the `SamplePartitionType` enum.
- [ParsedGeometryType] `PARSED_GEOMETRY_MESH_INSTANCES = 0` — Parses mesh instances as geometry. This includes [MeshInstance3D](class_meshinstance3d.md), [CSGShape3D](class_csgshape3d.md), and [GridMap](class_gridmap.md) nodes.
- [ParsedGeometryType] `PARSED_GEOMETRY_STATIC_COLLIDERS = 1` — Parses [StaticBody3D](class_staticbody3d.md) colliders as geometry. The collider should be in any of the layers specified by `geometry_collision_mask`.
- [ParsedGeometryType] `PARSED_GEOMETRY_BOTH = 2` — Both `PARSED_GEOMETRY_MESH_INSTANCES` and `PARSED_GEOMETRY_STATIC_COLLIDERS`.
- [ParsedGeometryType] `PARSED_GEOMETRY_MAX = 3` — Represents the size of the `ParsedGeometryType` enum.
- [SourceGeometryMode] `SOURCE_GEOMETRY_ROOT_NODE_CHILDREN = 0` — Scans the child nodes of the root node recursively for geometry.
- [SourceGeometryMode] `SOURCE_GEOMETRY_GROUPS_WITH_CHILDREN = 1` — Scans nodes in a group and their child nodes recursively for geometry. The group is specified by `geometry_source_group_name`.
- [SourceGeometryMode] `SOURCE_GEOMETRY_GROUPS_EXPLICIT = 2` — Uses nodes in a group for geometry. The group is specified by `geometry_source_group_name`.
- [SourceGeometryMode] `SOURCE_GEOMETRY_MAX = 3` — Represents the size of the `SourceGeometryMode` enum.

## Property Descriptions

### `agent_height` (`float`)

The minimum floor to ceiling height that will still allow the floor area to be considered walkable.
			**Note:** While baking, this value will be rounded up to the nearest multiple of `cell_height`.

### `agent_max_climb` (`float`)

The minimum ledge height that is considered to still be traversable.
			**Note:** While baking, this value will be rounded down to the nearest multiple of `cell_height`.

### `agent_max_slope` (`float`)

The maximum slope that is considered walkable, in degrees.

### `agent_radius` (`float`)

The distance to erode/shrink the walkable area of the heightfield away from obstructions.
			**Note:** While baking, this value will be rounded up to the nearest multiple of `cell_size`.
			**Note:** The radius must be equal or higher than `0.0`. If the radius is `0.0`, it won't be possible to fix invalid outline overlaps and other precision errors during the baking process. As a result, some obstacles may be excluded incorrectly from the final navigation mesh, or may delete the navigation mesh's polygons.

### `border_size` (`float`)

The size of the non-navigable border around the bake bounding area.
			In conjunction with the `filter_baking_aabb` and a `edge_max_error` value at `1.0` or below the border size can be used to bake tile aligned navigation meshes without the tile edges being shrunk by `agent_radius`.
			**Note:** If this value is not `0.0`, it will be rounded up to the nearest multiple of `cell_size` during baking.

### `cell_height` (`float`)

The cell height used to rasterize the navigation mesh vertices on the Y axis. Must match with the cell height on the navigation map.

### `cell_size` (`float`)

The cell size used to rasterize the navigation mesh vertices on the XZ plane. Must match with the cell size on the navigation map.

### `detail_sample_distance` (`float`)

The sampling distance to use when generating the detail mesh, in cell unit.

### `detail_sample_max_error` (`float`)

The maximum distance the detail mesh surface should deviate from heightfield, in cell unit.

### `edge_max_error` (`float`)

The maximum distance a simplified contour's border edges should deviate the original raw contour.

### `edge_max_length` (`float`)

The maximum allowed length for contour edges along the border of the mesh. A value of `0.0` disables this feature.
			**Note:** While baking, this value will be rounded up to the nearest multiple of `cell_size`.

### `filter_baking_aabb` (`AABB`)

If the baking [AABB](class_aabb.md) has a volume the navigation mesh baking will be restricted to its enclosing area.

### `filter_baking_aabb_offset` (`Vector3`)

The position offset applied to the `filter_baking_aabb` [AABB](class_aabb.md).

### `filter_ledge_spans` (`bool`)

If `true`, marks spans that are ledges as non-walkable.

### `filter_low_hanging_obstacles` (`bool`)

If `true`, marks non-walkable spans as walkable if their maximum is within `agent_max_climb` of a walkable neighbor.

### `filter_walkable_low_height_spans` (`bool`)

If `true`, marks walkable spans as not walkable if the clearance above the span is less than `agent_height`.

### `geometry_collision_mask` (`int`)

The physics layers to scan for static colliders.
			Only used when `geometry_parsed_geometry_type` is `PARSED_GEOMETRY_STATIC_COLLIDERS` or `PARSED_GEOMETRY_BOTH`.

### `geometry_parsed_geometry_type` (`int`)

Determines which type of nodes will be parsed as geometry.

### `geometry_source_geometry_mode` (`int`)

The source of the geometry used when baking.

### `geometry_source_group_name` (`StringName`)

The name of the group to scan for geometry.
			Only used when `geometry_source_geometry_mode` is `SOURCE_GEOMETRY_GROUPS_WITH_CHILDREN` or `SOURCE_GEOMETRY_GROUPS_EXPLICIT`.

### `region_merge_size` (`float`)

Any regions with a size smaller than this will be merged with larger regions if possible.
			**Note:** This value will be squared to calculate the number of cells. For example, a value of 20 will set the number of cells to 400.

### `region_min_size` (`float`)

The minimum size of a region for it to be created.
			**Note:** This value will be squared to calculate the minimum number of cells allowed to form isolated island areas. For example, a value of 8 will set the number of cells to 64.

### `sample_partition_type` (`int`)

Partitioning algorithm for creating the navigation mesh polys.

### `vertices_per_polygon` (`float`)

The maximum number of vertices allowed for polygons generated during the contour to polygon conversion process.

## Method Descriptions

### `add_polygon(polygon: PackedInt32Array)`

Adds a polygon using the indices of the vertices you get when calling `get_vertices`.

### `clear()`

Clears the internal arrays for vertices and polygon indices.

### `clear_polygons()`

Clears the array of polygons, but it doesn't clear the array of vertices.

### `create_from_mesh(mesh: Mesh)`

Initializes the navigation mesh by setting the vertices and indices according to a [Mesh](class_mesh.md).
				**Note:** The given `mesh` must be of type `Mesh.PRIMITIVE_TRIANGLES` and have an index array.

### `get_collision_mask_value(layer_number: int) const`

Returns whether or not the specified layer of the `geometry_collision_mask` is enabled, given a `layer_number` between 1 and 32.

### `get_polygon(idx: int)`

Returns a [PackedInt32Array](class_packedint32array.md) containing the indices of the vertices of a created polygon.

### `get_polygon_count() const`

Returns the number of polygons in the navigation mesh.

### `get_vertices() const`

Returns a [PackedVector3Array](class_packedvector3array.md) containing all the vertices being used to create the polygons.

### `set_collision_mask_value(layer_number: int, value: bool)`

Based on `value`, enables or disables the specified layer in the `geometry_collision_mask`, given a `layer_number` between 1 and 32.

### `set_vertices(vertices: PackedVector3Array)`

Sets the vertices that can be then indexed to create polygons with the `add_polygon` method.

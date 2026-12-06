# VoxelGIData

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Contains baked voxel global illumination data for use in a [VoxelGI](class_voxelgi.md) node.**

## Description

[VoxelGIData](class_voxelgidata.md) contains baked voxel global illumination for use in a [VoxelGI](class_voxelgi.md) node. [VoxelGIData](class_voxelgidata.md) also offers several properties to adjust the final appearance of the global illumination. These properties can be adjusted at run-time without having to bake the [VoxelGI](class_voxelgi.md) node again.
		**Note:** To prevent text-based scene files (`.tscn`) from growing too much and becoming slow to load and save, always save [VoxelGIData](class_voxelgidata.md) to an external binary resource file (`.res`) instead of embedding it within the scene. This can be done by clicking the dropdown arrow next to the [VoxelGIData](class_voxelgidata.md) resource, choosing **Edit**, clicking the floppy disk icon at the top of the Inspector then choosing **Save As...**.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `bias` | `1.5` |
| [float](class_float.md) | `dynamic_range` | `2.0` |
| [float](class_float.md) | `energy` | `1.0` |
| [bool](class_bool.md) | `interior` | `false` |
| [float](class_float.md) | `normal_bias` | `0.0` |
| [float](class_float.md) | `propagation` | `0.5` |
| [bool](class_bool.md) | `use_two_bounces` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `allocate(to_cell_xform: Transform3D, aabb: AABB, octree_size: Vector3, octree_cells: PackedByteArray, data_cells: PackedByteArray, distance_field: PackedByteArray, level_counts: PackedInt32Array)` |
| [AABB](class_aabb.md) | `get_bounds() const` |
| [PackedByteArray](class_packedbytearray.md) | `get_data_cells() const` |
| [PackedInt32Array](class_packedint32array.md) | `get_level_counts() const` |
| [PackedByteArray](class_packedbytearray.md) | `get_octree_cells() const` |
| [Vector3](class_vector3.md) | `get_octree_size() const` |
| [Transform3D](class_transform3d.md) | `get_to_cell_xform() const` |

## Property Descriptions

### `bias` (`float`)

The normal bias to use for indirect lighting and reflections. Higher values reduce self-reflections visible in non-rough materials, at the cost of more visible light leaking and flatter-looking indirect lighting. To prioritize hiding self-reflections over lighting quality, set `bias` to `0.0` and `normal_bias` to a value between `1.0` and `2.0`.

### `dynamic_range` (`float`)

The dynamic range to use (`1.0` represents a low dynamic range scene brightness). Higher values can be used to provide brighter indirect lighting, at the cost of more visible color banding in dark areas (both in indirect lighting and reflections). To avoid color banding, it's recommended to use the lowest value that does not result in visible light clipping.

### `energy` (`float`)

The energy of the indirect lighting and reflections produced by the [VoxelGI](class_voxelgi.md) node. Higher values result in brighter indirect lighting. If indirect lighting looks too flat, try decreasing `propagation` while increasing `energy` at the same time. See also `use_two_bounces` which influences the indirect lighting's effective brightness.

### `interior` (`bool`)

If `true`, [Environment](class_environment.md) lighting is ignored by the [VoxelGI](class_voxelgi.md) node. If `false`, [Environment](class_environment.md) lighting is taken into account by the [VoxelGI](class_voxelgi.md) node. [Environment](class_environment.md) lighting updates in real-time, which means it can be changed without having to bake the [VoxelGI](class_voxelgi.md) node again.

### `normal_bias` (`float`)

The normal bias to use for indirect lighting and reflections. Higher values reduce self-reflections visible in non-rough materials, at the cost of more visible light leaking and flatter-looking indirect lighting. See also `bias`. To prioritize hiding self-reflections over lighting quality, set `bias` to `0.0` and `normal_bias` to a value between `1.0` and `2.0`.

### `propagation` (`float`)

The multiplier to use when light bounces off a surface. Higher values result in brighter indirect lighting. If indirect lighting looks too flat, try decreasing `propagation` while increasing `energy` at the same time. See also `use_two_bounces` which influences the indirect lighting's effective brightness.

### `use_two_bounces` (`bool`)

If `true`, performs two bounces of indirect lighting instead of one. This makes indirect lighting look more natural and brighter at a small performance cost. The second bounce is also visible in reflections. If the scene appears too bright after enabling `use_two_bounces`, adjust `propagation` and `energy`.

## Method Descriptions

### `allocate(to_cell_xform: Transform3D, aabb: AABB, octree_size: Vector3, octree_cells: PackedByteArray, data_cells: PackedByteArray, distance_field: PackedByteArray, level_counts: PackedInt32Array)`

Initializes this [VoxelGIData](class_voxelgidata.md) with the specified data. `octree_cells` must be a multiple of 32. `octree_cells` must be double the size of `data_cells`. The allocated data can be retrieved later using the various getter methods.

### `get_bounds() const`

Returns the bounds of the baked voxel data as an [AABB](class_aabb.md), which should match `VoxelGI.size` after being baked (which only contains the size as a [Vector3](class_vector3.md)).
				**Note:** If the size was modified without baking the VoxelGI data, then the value of `get_bounds` and `VoxelGI.size` will not match.

### `get_data_cells() const`

Returns the baked cell data for this [VoxelGIData](class_voxelgidata.md).

### `get_level_counts() const`

Returns the baked level counts for this [VoxelGIData](class_voxelgidata.md).

### `get_octree_cells() const`

Returns the baked octree cell data for this [VoxelGIData](class_voxelgidata.md).

### `get_octree_size() const`

Returns the baked octree size for this [VoxelGIData](class_voxelgidata.md), which corresponds to the number of subdivisions per axis. This can be viewed in the editor by hovering the **Bake VoxelGI** button at the top of the 3D editor viewport when a [VoxelGI](class_voxelgi.md) node is selected and looking at the **Subdivisions** field in the tooltip.

### `get_to_cell_xform() const`

Returns the baked cell transform for this [VoxelGIData](class_voxelgidata.md).

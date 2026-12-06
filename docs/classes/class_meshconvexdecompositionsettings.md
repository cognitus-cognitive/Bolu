# MeshConvexDecompositionSettings

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Parameters to be used with a [Mesh](class_mesh.md) convex decomposition operation.**

## Description

Parameters to be used with a [Mesh](class_mesh.md) convex decomposition operation.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `convex_hull_approximation` | `true` |
| [int](class_int.md) | `convex_hull_downsampling` | `4` |
| [float](class_float.md) | `max_concavity` | `1.0` |
| [int](class_int.md) | `max_convex_hulls` | `1` |
| [int](class_int.md) | `max_num_vertices_per_convex_hull` | `32` |
| [float](class_float.md) | `min_volume_per_convex_hull` | `0.0001` |
| [int](class_int.md) | `mode` | `0` |
| [bool](class_bool.md) | `normalize_mesh` | `false` |
| [int](class_int.md) | `plane_downsampling` | `4` |
| [bool](class_bool.md) | `project_hull_vertices` | `true` |
| [int](class_int.md) | `resolution` | `10000` |
| [float](class_float.md) | `revolution_axes_clipping_bias` | `0.05` |
| [float](class_float.md) | `symmetry_planes_clipping_bias` | `0.05` |

## Enumerations & Constants

- [Mode] `CONVEX_DECOMPOSITION_MODE_VOXEL = 0` — Constant for voxel-based approximate convex decomposition.
- [Mode] `CONVEX_DECOMPOSITION_MODE_TETRAHEDRON = 1` — Constant for tetrahedron-based approximate convex decomposition.

## Property Descriptions

### `convex_hull_approximation` (`bool`)

If `true`, uses approximation for computing convex hulls.

### `convex_hull_downsampling` (`int`)

Controls the precision of the convex-hull generation process during the clipping plane selection stage. Ranges from `1` to `16`.

### `max_concavity` (`float`)

Maximum concavity. Ranges from `0.0` to `1.0`.

### `max_convex_hulls` (`int`)

The maximum number of convex hulls to produce from the merge operation.

### `max_num_vertices_per_convex_hull` (`int`)

Controls the maximum number of triangles per convex-hull. Ranges from `4` to `1024`.

### `min_volume_per_convex_hull` (`float`)

Controls the adaptive sampling of the generated convex-hulls. Ranges from `0.0` to `0.01`.

### `mode` (`int`)

Mode for the approximate convex decomposition.

### `normalize_mesh` (`bool`)

If `true`, normalizes the mesh before applying the convex decomposition.

### `plane_downsampling` (`int`)

Controls the granularity of the search for the "best" clipping plane. Ranges from `1` to `16`.

### `project_hull_vertices` (`bool`)

If `true`, projects output convex hull vertices onto the original source mesh to increase floating-point accuracy of the results.

### `resolution` (`int`)

Maximum number of voxels generated during the voxelization stage.

### `revolution_axes_clipping_bias` (`float`)

Controls the bias toward clipping along revolution axes. Ranges from `0.0` to `1.0`.

### `symmetry_planes_clipping_bias` (`float`)

Controls the bias toward clipping along symmetry planes. Ranges from `0.0` to `1.0`.

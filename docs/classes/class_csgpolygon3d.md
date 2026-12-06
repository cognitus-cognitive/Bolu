# CSGPolygon3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [CSGPrimitive3D](class_csgprimitive3d.md)

**Extrudes a 2D polygon shape to create a 3D mesh.**

## Description

An array of 2D points is extruded to quickly and easily create a variety of 3D meshes. See also [CSGMesh3D](class_csgmesh3d.md) for using 3D meshes as CSG nodes.
		**Note:** CSG nodes are intended to be used for level prototyping. Creating CSG nodes has a significant CPU cost compared to creating a [MeshInstance3D](class_meshinstance3d.md) with a [PrimitiveMesh](class_primitivemesh.md). Moving a CSG node within another CSG node also has a significant CPU cost, so it should be avoided during gameplay.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `depth` | `1.0` |
| [Material](class_material.md) | `material` | `—` |
| [int](class_int.md) | `mode` | `0` |
| [bool](class_bool.md) | `path_continuous_u` | `—` |
| [float](class_float.md) | `path_interval` | `—` |
| [int](class_int.md) | `path_interval_type` | `—` |
| [bool](class_bool.md) | `path_joined` | `—` |
| [bool](class_bool.md) | `path_local` | `—` |
| [NodePath](class_nodepath.md) | `path_node` | `—` |
| [int](class_int.md) | `path_rotation` | `—` |
| [bool](class_bool.md) | `path_rotation_accurate` | `—` |
| [float](class_float.md) | `path_simplify_angle` | `—` |
| [float](class_float.md) | `path_u_distance` | `—` |
| [PackedVector2Array](class_packedvector2array.md) | `polygon` | `PackedVector2Array(0, 0, 0, 1, 1, 1, 1, 0)` |
| [bool](class_bool.md) | `smooth_faces` | `false` |
| [float](class_float.md) | `spin_degrees` | `—` |
| [int](class_int.md) | `spin_sides` | `—` |

## Enumerations & Constants

- [Mode] `MODE_DEPTH = 0` — The `polygon` shape is extruded along the negative Z axis.
- [Mode] `MODE_SPIN = 1` — The `polygon` shape is extruded by rotating it around the Y axis.
- [Mode] `MODE_PATH = 2` — The `polygon` shape is extruded along the [Path3D](class_path3d.md) specified in `path_node`.
- [PathRotation] `PATH_ROTATION_POLYGON = 0` — The `polygon` shape is not rotated.
			**Note:** Requires the path Z coordinates to continually decrease to ensure viable shapes.
- [PathRotation] `PATH_ROTATION_PATH = 1` — The `polygon` shape is rotated along the path, but it is not rotated around the path axis.
			**Note:** Requires the path Z coordinates to continually decrease to ensure viable shapes.
- [PathRotation] `PATH_ROTATION_PATH_FOLLOW = 2` — The `polygon` shape follows the path and its rotations around the path axis.
- [PathIntervalType] `PATH_INTERVAL_DISTANCE = 0` — When `mode` is set to `MODE_PATH`, `path_interval` will determine the distance, in meters, each interval of the path will extrude.
- [PathIntervalType] `PATH_INTERVAL_SUBDIVIDE = 1` — When `mode` is set to `MODE_PATH`, `path_interval` will subdivide the polygons along the path.

## Property Descriptions

### `depth` (`float`)

When `mode` is `MODE_DEPTH`, the depth of the extrusion.

### `material` (`Material`)

Material to use for the resulting mesh. The UV maps the top half of the material to the extruded shape (U along the length of the extrusions and V around the outline of the `polygon`), the bottom-left quarter to the front end face, and the bottom-right quarter to the back end face.

### `mode` (`int`)

The `mode` used to extrude the `polygon`.

### `path_continuous_u` (`bool`)

When `mode` is `MODE_PATH`, by default, the top half of the `material` is stretched along the entire length of the extruded shape. If `false` the top half of the material is repeated every step of the extrusion.

### `path_interval` (`float`)

When `mode` is `MODE_PATH`, the path interval or ratio of path points to extrusions.

### `path_interval_type` (`int`)

When `mode` is `MODE_PATH`, this will determine if the interval should be by distance (`PATH_INTERVAL_DISTANCE`) or subdivision fractions (`PATH_INTERVAL_SUBDIVIDE`).

### `path_joined` (`bool`)

When `mode` is `MODE_PATH`, if `true` the ends of the path are joined, by adding an extrusion between the last and first points of the path.

### `path_local` (`bool`)

When `mode` is `MODE_PATH`, if `true` the [Transform3D](class_transform3d.md) of the [CSGPolygon3D](class_csgpolygon3d.md) is used as the starting point for the extrusions, not the [Transform3D](class_transform3d.md) of the `path_node`.

### `path_node` (`NodePath`)

When `mode` is `MODE_PATH`, the location of the [Path3D](class_path3d.md) object used to extrude the `polygon`.

### `path_rotation` (`int`)

When `mode` is `MODE_PATH`, the path rotation method used to rotate the `polygon` as it is extruded.

### `path_rotation_accurate` (`bool`)

When `mode` is `MODE_PATH`, if `true` the polygon will be rotated according to the proper tangent of the path at the sampled points. If `false` an approximation is used, which decreases in accuracy as the number of subdivisions decreases.

### `path_simplify_angle` (`float`)

When `mode` is `MODE_PATH`, extrusions that are less than this angle, will be merged together to reduce polygon count.

### `path_u_distance` (`float`)

When `mode` is `MODE_PATH`, this is the distance along the path, in meters, the texture coordinates will tile. When set to 0, texture coordinates will match geometry exactly with no tiling.

### `polygon` (`PackedVector2Array`)

The point array that defines the 2D polygon that is extruded. This can be a convex or concave polygon with 3 or more points. The polygon must *not* have any intersecting edges. Otherwise, triangulation will fail and no mesh will be generated.
			**Note:** If only 1 or 2 points are defined in `polygon`, no mesh will be generated.

### `smooth_faces` (`bool`)

If `true`, applies smooth shading to the extrusions.

### `spin_degrees` (`float`)

When `mode` is `MODE_SPIN`, the total number of degrees the `polygon` is rotated when extruding.

### `spin_sides` (`int`)

When `mode` is `MODE_SPIN`, the number of extrusions made.

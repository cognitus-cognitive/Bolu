# Polygon2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**A 2D polygon.**

## Description

A Polygon2D is defined by a set of points. Each point is connected to the next, with the final point being connected to the first, resulting in a closed polygon. Polygon2Ds can be filled with color (solid or gradient) or filled with a given texture.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `antialiased` | `false` |
| [Color](class_color.md) | `color` | `Color(1, 1, 1, 1)` |
| [int](class_int.md) | `internal_vertex_count` | `0` |
| [float](class_float.md) | `invert_border` | `100.0` |
| [bool](class_bool.md) | `invert_enabled` | `false` |
| [Vector2](class_vector2.md) | `offset` | `Vector2(0, 0)` |
| [PackedVector2Array](class_packedvector2array.md) | `polygon` | `PackedVector2Array()` |
| [Array](class_array.md) | `polygons` | `[]` |
| [NodePath](class_nodepath.md) | `skeleton` | `NodePath("")` |
| [Texture2D](class_texture2d.md) | `texture` | `—` |
| [Vector2](class_vector2.md) | `texture_offset` | `Vector2(0, 0)` |
| [float](class_float.md) | `texture_rotation` | `0.0` |
| [Vector2](class_vector2.md) | `texture_scale` | `Vector2(1, 1)` |
| [PackedVector2Array](class_packedvector2array.md) | `uv` | `PackedVector2Array()` |
| [PackedColorArray](class_packedcolorarray.md) | `vertex_colors` | `PackedColorArray()` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_bone(path: NodePath, weights: PackedFloat32Array)` |
| `void` | `clear_bones()` |
| `void` | `erase_bone(index: int)` |
| [int](class_int.md) | `get_bone_count() const` |
| [NodePath](class_nodepath.md) | `get_bone_path(index: int) const` |
| [PackedFloat32Array](class_packedfloat32array.md) | `get_bone_weights(index: int) const` |
| `void` | `set_bone_path(index: int, path: NodePath)` |
| `void` | `set_bone_weights(index: int, weights: PackedFloat32Array)` |

## Property Descriptions

### `antialiased` (`bool`)

If `true`, polygon edges will be anti-aliased.

### `color` (`Color`)

The polygon's fill color. If `texture` is set, it will be multiplied by this color. It will also be the default color for vertices not set in `vertex_colors`.

### `internal_vertex_count` (`int`)

Number of internal vertices, used for UV mapping.

### `invert_border` (`float`)

Added padding applied to the bounding box when `invert_enabled` is set to `true`. Setting this value too small may result in a "Bad Polygon" error.

### `invert_enabled` (`bool`)

If `true`, the polygon will be inverted, containing the area outside the defined points and extending to the `invert_border`.

### `offset` (`Vector2`)

The offset applied to each vertex.

### `polygon` (`PackedVector2Array`)

The polygon's list of vertices. The final point will be connected to the first.

### `polygons` (`Array`)

The list of polygons, in case more than one is being represented. Every individual polygon is stored as a [PackedInt32Array](class_packedint32array.md) where each [int](class_int.md) is an index to a point in `polygon`. If empty, this property will be ignored, and the resulting single polygon will be composed of all points in `polygon`, using the order they are stored in.

### `skeleton` (`NodePath`)

Path to a [Skeleton2D](class_skeleton2d.md) node used for skeleton-based deformations of this polygon. If empty or invalid, skeletal deformations will not be used.

### `texture` (`Texture2D`)

The polygon's fill texture. Use `uv` to set texture coordinates.

### `texture_offset` (`Vector2`)

Amount to offset the polygon's `texture`. If set to `Vector2(0, 0)`, the texture's origin (its top-left corner) will be placed at the polygon's position.

### `texture_rotation` (`float`)

The texture's rotation in radians.

### `texture_scale` (`Vector2`)

Amount to multiply the `uv` coordinates when using `texture`. Larger values make the texture smaller, and vice versa.

### `uv` (`PackedVector2Array`)

Texture coordinates for each vertex of the polygon. There should be one UV value per polygon vertex. If there are fewer, undefined vertices will use `Vector2(0, 0)`.

### `vertex_colors` (`PackedColorArray`)

Color for each vertex. Colors are interpolated between vertices, resulting in smooth gradients. There should be one per polygon vertex. If there are fewer, undefined vertices will use `color`.

## Method Descriptions

### `add_bone(path: NodePath, weights: PackedFloat32Array)`

Adds a bone with the specified `path` and `weights`.

### `clear_bones()`

Removes all bones from this [Polygon2D](class_polygon2d.md).

### `erase_bone(index: int)`

Removes the specified bone from this [Polygon2D](class_polygon2d.md).

### `get_bone_count() const`

Returns the number of bones in this [Polygon2D](class_polygon2d.md).

### `get_bone_path(index: int) const`

Returns the path to the node associated with the specified bone.

### `get_bone_weights(index: int) const`

Returns the weight values of the specified bone.

### `set_bone_path(index: int, path: NodePath)`

Sets the path to the node associated with the specified bone.

### `set_bone_weights(index: int, weights: PackedFloat32Array)`

Sets the weight values for the specified bone.

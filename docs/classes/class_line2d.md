# Line2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**A 2D polyline that can optionally be textured.**

## Description

This node draws a 2D polyline, i.e. a shape consisting of several points connected by segments. [Line2D](class_line2d.md) is not a mathematical polyline, i.e. the segments are not infinitely thin. It is intended for rendering and it can be colored and optionally textured.
		**Warning:** Certain configurations may be impossible to draw nicely, such as very sharp angles. In these situations, the node uses fallback drawing logic to look decent.
		**Note:** [Line2D](class_line2d.md) is drawn using a 2D mesh.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `antialiased` | `false` |
| [int](class_int.md) | `begin_cap_mode` | `0` |
| [bool](class_bool.md) | `closed` | `false` |
| [Color](class_color.md) | `default_color` | `Color(1, 1, 1, 1)` |
| [int](class_int.md) | `end_cap_mode` | `0` |
| [Gradient](class_gradient.md) | `gradient` | `—` |
| [int](class_int.md) | `joint_mode` | `0` |
| [PackedVector2Array](class_packedvector2array.md) | `points` | `PackedVector2Array()` |
| [int](class_int.md) | `round_precision` | `8` |
| [float](class_float.md) | `sharp_limit` | `2.0` |
| [Texture2D](class_texture2d.md) | `texture` | `—` |
| [int](class_int.md) | `texture_mode` | `0` |
| [float](class_float.md) | `width` | `10.0` |
| [Curve](class_curve.md) | `width_curve` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_point(position: Vector2, index: int = -1)` |
| `void` | `clear_points()` |
| [int](class_int.md) | `get_point_count() const` |
| [Vector2](class_vector2.md) | `get_point_position(index: int) const` |
| `void` | `remove_point(index: int)` |
| `void` | `set_point_position(index: int, position: Vector2)` |

## Enumerations & Constants

- [LineJointMode] `LINE_JOINT_SHARP = 0` — Makes the polyline's joints pointy, connecting the sides of the two segments by extending them until they intersect. If the rotation of a joint is too big (based on `sharp_limit`), the joint falls back to `LINE_JOINT_BEVEL` to prevent very long miters.
- [LineJointMode] `LINE_JOINT_BEVEL = 1` — Makes the polyline's joints bevelled/chamfered, connecting the sides of the two segments with a simple line.
- [LineJointMode] `LINE_JOINT_ROUND = 2` — Makes the polyline's joints rounded, connecting the sides of the two segments with an arc. The detail of this arc depends on `round_precision`.
- [LineCapMode] `LINE_CAP_NONE = 0` — Draws no line cap.
- [LineCapMode] `LINE_CAP_BOX = 1` — Draws the line cap as a box, slightly extending the first/last segment.
- [LineCapMode] `LINE_CAP_ROUND = 2` — Draws the line cap as a semicircle attached to the first/last segment.
- [LineTextureMode] `LINE_TEXTURE_NONE = 0` — Takes the left pixels of the texture and renders them over the whole polyline.
- [LineTextureMode] `LINE_TEXTURE_TILE = 1` — Tiles the texture over the polyline. `CanvasItem.texture_repeat` of the [Line2D](class_line2d.md) node must be `CanvasItem.TEXTURE_REPEAT_ENABLED` or `CanvasItem.TEXTURE_REPEAT_MIRROR` for it to work properly.
- [LineTextureMode] `LINE_TEXTURE_STRETCH = 2` — Stretches the texture across the polyline. `CanvasItem.texture_repeat` of the [Line2D](class_line2d.md) node must be `CanvasItem.TEXTURE_REPEAT_DISABLED` for best results.

## Property Descriptions

### `antialiased` (`bool`)

If `true`, the polyline's border will be anti-aliased.
			**Note:** [Line2D](class_line2d.md) is not accelerated by batching when being anti-aliased.

### `begin_cap_mode` (`int`)

The style of the beginning of the polyline, if `closed` is `false`.

### `closed` (`bool`)

If `true` and the polyline has more than 2 points, the last point and the first one will be connected by a segment.
			**Note:** The shape of the closing segment is not guaranteed to be seamless if a `width_curve` is provided.
			**Note:** The joint between the closing segment and the first segment is drawn first and it samples the `gradient` and the `width_curve` at the beginning. This is an implementation detail that might change in a future version.

### `default_color` (`Color`)

The color of the polyline. Will not be used if a gradient is set.

### `end_cap_mode` (`int`)

The style of the end of the polyline, if `closed` is `false`.

### `gradient` (`Gradient`)

The gradient is drawn through the whole line from start to finish. The `default_color` will not be used if this property is set.

### `joint_mode` (`int`)

The style of the connections between segments of the polyline.

### `points` (`PackedVector2Array`)

The points of the polyline, interpreted in local 2D coordinates. Segments are drawn between the adjacent points in this array.

### `round_precision` (`int`)

The smoothness used for rounded joints and caps. Higher values result in smoother corners, but are more demanding to render and update.

### `sharp_limit` (`float`)

Determines the miter limit of the polyline. Normally, when `joint_mode` is set to `LINE_JOINT_SHARP`, sharp angles fall back to using the logic of `LINE_JOINT_BEVEL` joints to prevent very long miters. Higher values of this property mean that the fallback to a bevel joint will happen at sharper angles.

### `texture` (`Texture2D`)

The texture used for the polyline. Uses `texture_mode` for drawing style.

### `texture_mode` (`int`)

The style to render the `texture` of the polyline.

### `width` (`float`)

The polyline's width.

### `width_curve` (`Curve`)

The polyline's width curve. The width of the polyline over its length will be equivalent to the value of the width curve over its domain. The width curve should be a unit [Curve](class_curve.md).

## Method Descriptions

### `add_point(position: Vector2, index: int = -1)`

Adds a point with the specified `position` relative to the polyline's own position. If no `index` is provided, the new point will be added to the end of the points array.
				If `index` is given, the new point is inserted before the existing point identified by index `index`. The indices of the points after the new point get increased by 1. The provided `index` must not exceed the number of existing points in the polyline. See `get_point_count`.

### `clear_points()`

Removes all points from the polyline, making it empty.

### `get_point_count() const`

Returns the number of points in the polyline.

### `get_point_position(index: int) const`

Returns the position of the point at index `index`.

### `remove_point(index: int)`

Removes the point at index `index` from the polyline.

### `set_point_position(index: int, position: Vector2)`

Overwrites the position of the point at the given `index` with the supplied `position`.

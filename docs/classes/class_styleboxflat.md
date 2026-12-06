# StyleBoxFlat

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [StyleBox](class_stylebox.md)

**A customizable [StyleBox](class_stylebox.md) that doesn't use a texture.**

## Description

By configuring various properties of this style box, you can achieve many common looks without the need of a texture. This includes optionally rounded borders, antialiasing, shadows, and skew.
		Setting corner radius to high values is allowed. As soon as corners overlap, the stylebox will switch to a relative system:
		
```gdscript
height = 30
		corner_radius_top_left = 50
		corner_radius_bottom_left = 100
```

		The relative system now would take the 1:2 ratio of the two left corners to calculate the actual corner width. Both corners added will **never** be more than the height. Result:
		
```gdscript
corner_radius_top_left: 10
		corner_radius_bottom_left: 20
```

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `anti_aliasing` | `true` |
| [float](class_float.md) | `anti_aliasing_size` | `1.0` |
| [Color](class_color.md) | `bg_color` | `Color(0.6, 0.6, 0.6, 1)` |
| [bool](class_bool.md) | `border_blend` | `false` |
| [Color](class_color.md) | `border_color` | `Color(0.8, 0.8, 0.8, 1)` |
| [int](class_int.md) | `border_width_bottom` | `0` |
| [int](class_int.md) | `border_width_left` | `0` |
| [int](class_int.md) | `border_width_right` | `0` |
| [int](class_int.md) | `border_width_top` | `0` |
| [int](class_int.md) | `corner_detail` | `8` |
| [int](class_int.md) | `corner_radius_bottom_left` | `0` |
| [int](class_int.md) | `corner_radius_bottom_right` | `0` |
| [int](class_int.md) | `corner_radius_top_left` | `0` |
| [int](class_int.md) | `corner_radius_top_right` | `0` |
| [bool](class_bool.md) | `draw_center` | `true` |
| [float](class_float.md) | `expand_margin_bottom` | `0.0` |
| [float](class_float.md) | `expand_margin_left` | `0.0` |
| [float](class_float.md) | `expand_margin_right` | `0.0` |
| [float](class_float.md) | `expand_margin_top` | `0.0` |
| [Color](class_color.md) | `shadow_color` | `Color(0, 0, 0, 0.6)` |
| [Vector2](class_vector2.md) | `shadow_offset` | `Vector2(0, 0)` |
| [int](class_int.md) | `shadow_size` | `0` |
| [Vector2](class_vector2.md) | `skew` | `Vector2(0, 0)` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_border_width(margin: int) const` |
| [int](class_int.md) | `get_border_width_min() const` |
| [int](class_int.md) | `get_corner_radius(corner: int) const` |
| [float](class_float.md) | `get_expand_margin(margin: int) const` |
| `void` | `set_border_width(margin: int, width: int)` |
| `void` | `set_border_width_all(width: int)` |
| `void` | `set_corner_radius(corner: int, radius: int)` |
| `void` | `set_corner_radius_all(radius: int)` |
| `void` | `set_expand_margin(margin: int, size: float)` |
| `void` | `set_expand_margin_all(size: float)` |

## Property Descriptions

### `anti_aliasing` (`bool`)

Antialiasing draws a small ring around the edges, which fades to transparency. As a result, edges look much smoother. This is only noticeable when using rounded corners or `skew`.
			**Note:** When using beveled corners with 45-degree angles (`corner_detail` = 1), it is recommended to set `anti_aliasing` to `false` to ensure crisp visuals and avoid possible visual glitches.

### `anti_aliasing_size` (`float`)

This changes the size of the antialiasing effect. `1.0` is recommended for an optimal result at 100% scale, identical to how rounded rectangles are rendered in web browsers and most vector drawing software.
			**Note:** Higher values may produce a blur effect but can also create undesired artifacts on small boxes with large-radius corners.

### `bg_color` (`Color`)

The background color of the stylebox.

### `border_blend` (`bool`)

If `true`, the border will fade into the background color.

### `border_color` (`Color`)

Sets the color of the border.

### `border_width_bottom` (`int`)

Border width for the bottom border.

### `border_width_left` (`int`)

Border width for the left border.

### `border_width_right` (`int`)

Border width for the right border.

### `border_width_top` (`int`)

Border width for the top border.

### `corner_detail` (`int`)

This sets the number of vertices used for each corner. Higher values result in rounder corners but take more processing power to compute. When choosing a value, you should take the corner radius (`set_corner_radius_all`) into account.
			For corner radii less than 10, `4` or `5` should be enough. For corner radii less than 30, values between `8` and `12` should be enough.
			A corner detail of `1` will result in chamfered corners instead of rounded corners, which is useful for some artistic effects.

### `corner_radius_bottom_left` (`int`)

The bottom-left corner's radius. If `0`, the corner is not rounded.

### `corner_radius_bottom_right` (`int`)

The bottom-right corner's radius. If `0`, the corner is not rounded.

### `corner_radius_top_left` (`int`)

The top-left corner's radius. If `0`, the corner is not rounded.

### `corner_radius_top_right` (`int`)

The top-right corner's radius. If `0`, the corner is not rounded.

### `draw_center` (`bool`)

Toggles drawing of the inner part of the stylebox.

### `expand_margin_bottom` (`float`)

Expands the stylebox outside of the control rect on the bottom edge. Useful in combination with `border_width_bottom` to draw a border outside the control rect.
			**Note:** Unlike `StyleBox.content_margin_bottom`, `expand_margin_bottom` does *not* affect the size of the clickable area for [Control](class_control.md)s. This can negatively impact usability if used wrong, as the user may try to click an area of the StyleBox that cannot actually receive clicks.

### `expand_margin_left` (`float`)

Expands the stylebox outside of the control rect on the left edge. Useful in combination with `border_width_left` to draw a border outside the control rect.
			**Note:** Unlike `StyleBox.content_margin_left`, `expand_margin_left` does *not* affect the size of the clickable area for [Control](class_control.md)s. This can negatively impact usability if used wrong, as the user may try to click an area of the StyleBox that cannot actually receive clicks.

### `expand_margin_right` (`float`)

Expands the stylebox outside of the control rect on the right edge. Useful in combination with `border_width_right` to draw a border outside the control rect.
			**Note:** Unlike `StyleBox.content_margin_right`, `expand_margin_right` does *not* affect the size of the clickable area for [Control](class_control.md)s. This can negatively impact usability if used wrong, as the user may try to click an area of the StyleBox that cannot actually receive clicks.

### `expand_margin_top` (`float`)

Expands the stylebox outside of the control rect on the top edge. Useful in combination with `border_width_top` to draw a border outside the control rect.
			**Note:** Unlike `StyleBox.content_margin_top`, `expand_margin_top` does *not* affect the size of the clickable area for [Control](class_control.md)s. This can negatively impact usability if used wrong, as the user may try to click an area of the StyleBox that cannot actually receive clicks.

### `shadow_color` (`Color`)

The color of the shadow. This has no effect if `shadow_size` is lower than 1.

### `shadow_offset` (`Vector2`)

The shadow offset in pixels. Adjusts the position of the shadow relatively to the stylebox.

### `shadow_size` (`int`)

The shadow size in pixels.

### `skew` (`Vector2`)

If set to a non-zero value on either axis, `skew` distorts the StyleBox horizontally and/or vertically. This can be used for "futuristic"-style UIs. Positive values skew the StyleBox towards the right (X axis) and upwards (Y axis), while negative values skew the StyleBox towards the left (X axis) and downwards (Y axis).
			**Note:** To ensure text does not touch the StyleBox's edges, consider increasing the [StyleBox](class_stylebox.md)'s content margin (see `StyleBox.content_margin_bottom`). It is preferable to increase the content margin instead of the expand margin (see `expand_margin_bottom`), as increasing the expand margin does not increase the size of the clickable area for [Control](class_control.md)s.

## Method Descriptions

### `get_border_width(margin: int) const`

Returns the specified `Side`'s border width.

### `get_border_width_min() const`

Returns the smallest border width out of all four borders.

### `get_corner_radius(corner: int) const`

Returns the given `corner`'s radius.

### `get_expand_margin(margin: int) const`

Returns the size of the specified `Side`'s expand margin.

### `set_border_width(margin: int, width: int)`

Sets the specified `Side`'s border width to `width` pixels.

### `set_border_width_all(width: int)`

Sets the border width to `width` pixels for all sides.

### `set_corner_radius(corner: int, radius: int)`

Sets the corner radius to `radius` pixels for the given `corner`.

### `set_corner_radius_all(radius: int)`

Sets the corner radius to `radius` pixels for all corners.

### `set_expand_margin(margin: int, size: float)`

Sets the expand margin to `size` pixels for the specified `Side`.

### `set_expand_margin_all(size: float)`

Sets the expand margin to `size` pixels for all sides.

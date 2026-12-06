# TextureProgressBar

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Range](class_range.md)

**Texture-based progress bar. Useful for loading screens and life or stamina bars.**

## Description

TextureProgressBar works like [ProgressBar](class_progressbar.md), but uses up to 3 textures instead of Bolu's [Theme](class_theme.md) resource. It can be used to create horizontal, vertical and radial progress bars.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `fill_mode` | `0` |
| [int](class_int.md) | `mouse_filter` | `1` |
| [bool](class_bool.md) | `nine_patch_stretch` | `false` |
| [Vector2](class_vector2.md) | `radial_center_offset` | `Vector2(0, 0)` |
| [float](class_float.md) | `radial_fill_degrees` | `360.0` |
| [float](class_float.md) | `radial_initial_angle` | `0.0` |
| [int](class_int.md) | `size_flags_vertical` | `1` |
| [float](class_float.md) | `step` | `1.0` |
| [int](class_int.md) | `stretch_margin_bottom` | `0` |
| [int](class_int.md) | `stretch_margin_left` | `0` |
| [int](class_int.md) | `stretch_margin_right` | `0` |
| [int](class_int.md) | `stretch_margin_top` | `0` |
| [Texture2D](class_texture2d.md) | `texture_over` | `—` |
| [Texture2D](class_texture2d.md) | `texture_progress` | `—` |
| [Vector2](class_vector2.md) | `texture_progress_offset` | `Vector2(0, 0)` |
| [Texture2D](class_texture2d.md) | `texture_under` | `—` |
| [Color](class_color.md) | `tint_over` | `Color(1, 1, 1, 1)` |
| [Color](class_color.md) | `tint_progress` | `Color(1, 1, 1, 1)` |
| [Color](class_color.md) | `tint_under` | `Color(1, 1, 1, 1)` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_stretch_margin(margin: int) const` |
| `void` | `set_stretch_margin(margin: int, value: int)` |

## Enumerations & Constants

- [FillMode] `FILL_LEFT_TO_RIGHT = 0` — The `texture_progress` fills from left to right.
- [FillMode] `FILL_RIGHT_TO_LEFT = 1` — The `texture_progress` fills from right to left.
- [FillMode] `FILL_TOP_TO_BOTTOM = 2` — The `texture_progress` fills from top to bottom.
- [FillMode] `FILL_BOTTOM_TO_TOP = 3` — The `texture_progress` fills from bottom to top.
- [FillMode] `FILL_CLOCKWISE = 4` — Turns the node into a radial bar. The `texture_progress` fills clockwise. See `radial_center_offset`, `radial_initial_angle` and `radial_fill_degrees` to control the way the bar fills up.
- [FillMode] `FILL_COUNTER_CLOCKWISE = 5` — Turns the node into a radial bar. The `texture_progress` fills counterclockwise. See `radial_center_offset`, `radial_initial_angle` and `radial_fill_degrees` to control the way the bar fills up.
- [FillMode] `FILL_BILINEAR_LEFT_AND_RIGHT = 6` — The `texture_progress` fills from the center, expanding both towards the left and the right.
- [FillMode] `FILL_BILINEAR_TOP_AND_BOTTOM = 7` — The `texture_progress` fills from the center, expanding both towards the top and the bottom.
- [FillMode] `FILL_CLOCKWISE_AND_COUNTER_CLOCKWISE = 8` — Turns the node into a radial bar. The `texture_progress` fills radially from the center, expanding both clockwise and counterclockwise. See `radial_center_offset`, `radial_initial_angle` and `radial_fill_degrees` to control the way the bar fills up.

## Property Descriptions

### `fill_mode` (`int`)

The fill direction. See `FillMode` for possible values.

### `nine_patch_stretch` (`bool`)

If `true`, Bolu treats the bar's textures like in [NinePatchRect](class_ninepatchrect.md). Use the `stretch_margin_*` properties like `stretch_margin_bottom` to set up the nine patch's 3×3 grid. When using a radial `fill_mode`, this setting will only enable stretching for `texture_progress`, while `texture_under` and `texture_over` will be treated like in [NinePatchRect](class_ninepatchrect.md).

### `radial_center_offset` (`Vector2`)

Offsets `texture_progress` if `fill_mode` is `FILL_CLOCKWISE`, `FILL_COUNTER_CLOCKWISE`, or `FILL_CLOCKWISE_AND_COUNTER_CLOCKWISE`.
			**Note:** The effective radial center always stays within the `texture_progress` bounds. If you need to move it outside the texture's bounds, modify the `texture_progress` to contain additional empty space where needed.

### `radial_fill_degrees` (`float`)

Upper limit for the fill of `texture_progress` if `fill_mode` is `FILL_CLOCKWISE`, `FILL_COUNTER_CLOCKWISE`, or `FILL_CLOCKWISE_AND_COUNTER_CLOCKWISE`. When the node's `value` is equal to its `max_value`, the texture fills up to this angle.
			See `Range.value`, `Range.max_value`.

### `radial_initial_angle` (`float`)

Starting angle for the fill of `texture_progress` if `fill_mode` is `FILL_CLOCKWISE`, `FILL_COUNTER_CLOCKWISE`, or `FILL_CLOCKWISE_AND_COUNTER_CLOCKWISE`. When the node's `value` is equal to its `min_value`, the texture doesn't show up at all. When the `value` increases, the texture fills and tends towards `radial_fill_degrees`.
			**Note:** `radial_initial_angle` is wrapped between `0` and `360` degrees (inclusive).

### `stretch_margin_bottom` (`int`)

The height of the 9-patch's bottom row. A margin of 16 means the 9-slice's bottom corners and side will have a height of 16 pixels. You can set all 4 margin values individually to create panels with non-uniform borders. Only effective if `nine_patch_stretch` is `true`.

### `stretch_margin_left` (`int`)

The width of the 9-patch's left column. Only effective if `nine_patch_stretch` is `true`.

### `stretch_margin_right` (`int`)

The width of the 9-patch's right column. Only effective if `nine_patch_stretch` is `true`.

### `stretch_margin_top` (`int`)

The height of the 9-patch's top row. Only effective if `nine_patch_stretch` is `true`.

### `texture_over` (`Texture2D`)

[Texture2D](class_texture2d.md) that draws over the progress bar. Use it to add highlights or an upper-frame that hides part of `texture_progress`.

### `texture_progress` (`Texture2D`)

[Texture2D](class_texture2d.md) that clips based on the node's `value` and `fill_mode`. As `value` increased, the texture fills up. It shows entirely when `value` reaches `max_value`. It doesn't show at all if `value` is equal to `min_value`.
			The `value` property comes from [Range](class_range.md). See `Range.value`, `Range.min_value`, `Range.max_value`.

### `texture_progress_offset` (`Vector2`)

The offset of `texture_progress`. Useful for `texture_over` and `texture_under` with fancy borders, to avoid transparent margins in your progress texture.

### `texture_under` (`Texture2D`)

[Texture2D](class_texture2d.md) that draws under the progress bar. The bar's background.

### `tint_over` (`Color`)

Multiplies the color of the bar's `texture_over` texture. The effect is similar to `CanvasItem.modulate`, except it only affects this specific texture instead of the entire node.

### `tint_progress` (`Color`)

Multiplies the color of the bar's `texture_progress` texture.

### `tint_under` (`Color`)

Multiplies the color of the bar's `texture_under` texture.

## Method Descriptions

### `get_stretch_margin(margin: int) const`

Returns the stretch margin with the specified index. See `stretch_margin_bottom` and related properties.

### `set_stretch_margin(margin: int, value: int)`

Sets the stretch margin with the specified index. See `stretch_margin_bottom` and related properties.

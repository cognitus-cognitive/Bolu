# StyleBoxTexture

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [StyleBox](class_stylebox.md)

**A texture-based nine-patch [StyleBox](class_stylebox.md).**

## Description

A texture-based nine-patch [StyleBox](class_stylebox.md), in a way similar to [NinePatchRect](class_ninepatchrect.md). This stylebox performs a 3×3 scaling of a texture, where only the center cell is fully stretched. This makes it possible to design bordered styles regardless of the stylebox's size.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `axis_stretch_horizontal` | `0` |
| [int](class_int.md) | `axis_stretch_vertical` | `0` |
| [bool](class_bool.md) | `draw_center` | `true` |
| [float](class_float.md) | `expand_margin_bottom` | `0.0` |
| [float](class_float.md) | `expand_margin_left` | `0.0` |
| [float](class_float.md) | `expand_margin_right` | `0.0` |
| [float](class_float.md) | `expand_margin_top` | `0.0` |
| [Color](class_color.md) | `modulate_color` | `Color(1, 1, 1, 1)` |
| [Rect2](class_rect2.md) | `region_rect` | `Rect2(0, 0, 0, 0)` |
| [Texture2D](class_texture2d.md) | `texture` | `—` |
| [float](class_float.md) | `texture_margin_bottom` | `0.0` |
| [float](class_float.md) | `texture_margin_left` | `0.0` |
| [float](class_float.md) | `texture_margin_right` | `0.0` |
| [float](class_float.md) | `texture_margin_top` | `0.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [float](class_float.md) | `get_expand_margin(margin: int) const` |
| [float](class_float.md) | `get_texture_margin(margin: int) const` |
| `void` | `set_expand_margin(margin: int, size: float)` |
| `void` | `set_expand_margin_all(size: float)` |
| `void` | `set_texture_margin(margin: int, size: float)` |
| `void` | `set_texture_margin_all(size: float)` |

## Enumerations & Constants

- [AxisStretchMode] `AXIS_STRETCH_MODE_STRETCH = 0` — Stretch the stylebox's texture. This results in visible distortion unless the texture size matches the stylebox's size perfectly.
- [AxisStretchMode] `AXIS_STRETCH_MODE_TILE = 1` — Repeats the stylebox's texture to match the stylebox's size according to the nine-patch system.
- [AxisStretchMode] `AXIS_STRETCH_MODE_TILE_FIT = 2` — Repeats the stylebox's texture to match the stylebox's size according to the nine-patch system. Unlike `AXIS_STRETCH_MODE_TILE`, the texture may be slightly stretched to make the nine-patch texture tile seamlessly.

## Property Descriptions

### `axis_stretch_horizontal` (`int`)

Controls how the stylebox's texture will be stretched or tiled horizontally.

### `axis_stretch_vertical` (`int`)

Controls how the stylebox's texture will be stretched or tiled vertically.

### `draw_center` (`bool`)

If `true`, the nine-patch texture's center tile will be drawn.

### `expand_margin_bottom` (`float`)

Expands the bottom margin of this style box when drawing, causing it to be drawn larger than requested.

### `expand_margin_left` (`float`)

Expands the left margin of this style box when drawing, causing it to be drawn larger than requested.

### `expand_margin_right` (`float`)

Expands the right margin of this style box when drawing, causing it to be drawn larger than requested.

### `expand_margin_top` (`float`)

Expands the top margin of this style box when drawing, causing it to be drawn larger than requested.

### `modulate_color` (`Color`)

Modulates the color of the texture when this style box is drawn.

### `region_rect` (`Rect2`)

The region to use from the `texture`.
			This is equivalent to first wrapping the `texture` in an [AtlasTexture](class_atlastexture.md) with the same region.
			If empty (`Rect2(0, 0, 0, 0)`), the whole `texture` is used.

### `texture` (`Texture2D`)

The texture to use when drawing this style box.

### `texture_margin_bottom` (`float`)

Increases the bottom margin of the 3×3 texture box.
			A higher value means more of the source texture is considered to be part of the bottom border of the 3×3 box.
			This is also the value used as fallback for `StyleBox.content_margin_bottom` if it is negative.

### `texture_margin_left` (`float`)

Increases the left margin of the 3×3 texture box.
			A higher value means more of the source texture is considered to be part of the left border of the 3×3 box.
			This is also the value used as fallback for `StyleBox.content_margin_left` if it is negative.

### `texture_margin_right` (`float`)

Increases the right margin of the 3×3 texture box.
			A higher value means more of the source texture is considered to be part of the right border of the 3×3 box.
			This is also the value used as fallback for `StyleBox.content_margin_right` if it is negative.

### `texture_margin_top` (`float`)

Increases the top margin of the 3×3 texture box.
			A higher value means more of the source texture is considered to be part of the top border of the 3×3 box.
			This is also the value used as fallback for `StyleBox.content_margin_top` if it is negative.

## Method Descriptions

### `get_expand_margin(margin: int) const`

Returns the expand margin size of the specified `Side`.

### `get_texture_margin(margin: int) const`

Returns the margin size of the specified `Side`.

### `set_expand_margin(margin: int, size: float)`

Sets the expand margin to `size` pixels for the specified `Side`.

### `set_expand_margin_all(size: float)`

Sets the expand margin to `size` pixels for all sides.

### `set_texture_margin(margin: int, size: float)`

Sets the margin to `size` pixels for the specified `Side`.

### `set_texture_margin_all(size: float)`

Sets the margin to `size` pixels for all sides.

# NinePatchRect

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Control](class_control.md)

**A control that displays a texture by keeping its corners intact, but tiling its edges and center.**

## Description

Also known as 9-slice panels, [NinePatchRect](class_ninepatchrect.md) produces clean panels of any size based on a small texture. To do so, it splits the texture in a 3×3 grid. When you scale the node, it tiles the texture's edges horizontally or vertically, tiles the center on both axes, and leaves the corners unchanged.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `axis_stretch_horizontal` | `0` |
| [int](class_int.md) | `axis_stretch_vertical` | `0` |
| [bool](class_bool.md) | `draw_center` | `true` |
| [int](class_int.md) | `mouse_filter` | `2` |
| [int](class_int.md) | `patch_margin_bottom` | `0` |
| [int](class_int.md) | `patch_margin_left` | `0` |
| [int](class_int.md) | `patch_margin_right` | `0` |
| [int](class_int.md) | `patch_margin_top` | `0` |
| [Rect2](class_rect2.md) | `region_rect` | `Rect2(0, 0, 0, 0)` |
| [Texture2D](class_texture2d.md) | `texture` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_patch_margin(margin: int) const` |
| `void` | `set_patch_margin(margin: int, value: int)` |

## Signals

- **`texture_changed()`** — Emitted when the node's texture changes.

## Enumerations & Constants

- [AxisStretchMode] `AXIS_STRETCH_MODE_STRETCH = 0` — Stretches the center texture across the NinePatchRect. This may cause the texture to be distorted.
- [AxisStretchMode] `AXIS_STRETCH_MODE_TILE = 1` — Repeats the center texture across the NinePatchRect. This won't cause any visible distortion. The texture must be seamless for this to work without displaying artifacts between edges.
- [AxisStretchMode] `AXIS_STRETCH_MODE_TILE_FIT = 2` — Repeats the center texture across the NinePatchRect, but will also stretch the texture to make sure each tile is visible in full. This may cause the texture to be distorted, but less than `AXIS_STRETCH_MODE_STRETCH`. The texture must be seamless for this to work without displaying artifacts between edges.

## Property Descriptions

### `axis_stretch_horizontal` (`int`)

The stretch mode to use for horizontal stretching/tiling.

### `axis_stretch_vertical` (`int`)

The stretch mode to use for vertical stretching/tiling.

### `draw_center` (`bool`)

If `true`, draw the panel's center. Else, only draw the 9-slice's borders.

### `patch_margin_bottom` (`int`)

The height of the 9-slice's bottom row. A margin of 16 means the 9-slice's bottom corners and side will have a height of 16 pixels. You can set all 4 margin values individually to create panels with non-uniform borders.

### `patch_margin_left` (`int`)

The width of the 9-slice's left column. A margin of 16 means the 9-slice's left corners and side will have a width of 16 pixels. You can set all 4 margin values individually to create panels with non-uniform borders.

### `patch_margin_right` (`int`)

The width of the 9-slice's right column. A margin of 16 means the 9-slice's right corners and side will have a width of 16 pixels. You can set all 4 margin values individually to create panels with non-uniform borders.

### `patch_margin_top` (`int`)

The height of the 9-slice's top row. A margin of 16 means the 9-slice's top corners and side will have a height of 16 pixels. You can set all 4 margin values individually to create panels with non-uniform borders.

### `region_rect` (`Rect2`)

Rectangular region of the texture to sample from. If you're working with an atlas, use this property to define the area the 9-slice should use. All other properties are relative to this one. If the rect is empty, NinePatchRect will use the whole texture.

### `texture` (`Texture2D`)

The node's texture resource.

## Method Descriptions

### `get_patch_margin(margin: int) const`

Returns the size of the margin on the specified `Side`.

### `set_patch_margin(margin: int, value: int)`

Sets the size of the margin on the specified `Side` to `value` pixels.

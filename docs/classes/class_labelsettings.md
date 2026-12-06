# LabelSettings

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Provides common settings to customize the text in a [Label](class_label.md).**

## Description

[LabelSettings](class_labelsettings.md) is a resource that provides common settings to customize the text in a [Label](class_label.md). It will take priority over the properties defined in `Control.theme`. The resource can be shared between multiple labels and changed on the fly, so it's convenient and flexible way to setup text style.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Font](class_font.md) | `font` | `—` |
| [Color](class_color.md) | `font_color` | `Color(1, 1, 1, 1)` |
| [int](class_int.md) | `font_size` | `16` |
| [float](class_float.md) | `line_spacing` | `3.0` |
| [Color](class_color.md) | `outline_color` | `Color(1, 1, 1, 1)` |
| [int](class_int.md) | `outline_size` | `0` |
| [float](class_float.md) | `paragraph_spacing` | `0.0` |
| [Color](class_color.md) | `shadow_color` | `Color(0, 0, 0, 0)` |
| [Vector2](class_vector2.md) | `shadow_offset` | `Vector2(1, 1)` |
| [int](class_int.md) | `shadow_size` | `1` |
| [int](class_int.md) | `stacked_outline_count` | `0` |
| [Color](class_color.md) | `stacked_outline_{index}/color` | `Color(0, 0, 0, 1)` |
| [int](class_int.md) | `stacked_outline_{index}/size` | `0` |
| [int](class_int.md) | `stacked_shadow_count` | `0` |
| [Color](class_color.md) | `stacked_shadow_{index}/color` | `Color(0, 0, 0, 1)` |
| [Vector2](class_vector2.md) | `stacked_shadow_{index}/offset` | `Vector2(1, 1)` |
| [int](class_int.md) | `stacked_shadow_{index}/outline_size` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_stacked_outline(index: int = -1)` |
| `void` | `add_stacked_shadow(index: int = -1)` |
| [Color](class_color.md) | `get_stacked_outline_color(index: int) const` |
| [int](class_int.md) | `get_stacked_outline_size(index: int) const` |
| [Color](class_color.md) | `get_stacked_shadow_color(index: int) const` |
| [Vector2](class_vector2.md) | `get_stacked_shadow_offset(index: int) const` |
| [int](class_int.md) | `get_stacked_shadow_outline_size(index: int) const` |
| `void` | `move_stacked_outline(from_index: int, to_position: int)` |
| `void` | `move_stacked_shadow(from_index: int, to_position: int)` |
| `void` | `remove_stacked_outline(index: int)` |
| `void` | `remove_stacked_shadow(index: int)` |
| `void` | `set_stacked_outline_color(index: int, color: Color)` |
| `void` | `set_stacked_outline_size(index: int, size: int)` |
| `void` | `set_stacked_shadow_color(index: int, color: Color)` |
| `void` | `set_stacked_shadow_offset(index: int, offset: Vector2)` |
| `void` | `set_stacked_shadow_outline_size(index: int, size: int)` |

## Property Descriptions

### `font` (`Font`)

[Font](class_font.md) used for the text.

### `font_color` (`Color`)

Color of the text.

### `font_size` (`int`)

Size of the text.

### `line_spacing` (`float`)

Additional vertical spacing between lines (in pixels), spacing is added to line descent. This value can be negative.

### `outline_color` (`Color`)

The color of the outline.

### `outline_size` (`int`)

Text outline size.

### `paragraph_spacing` (`float`)

Vertical space between paragraphs. Added on top of `line_spacing`.

### `shadow_color` (`Color`)

Color of the shadow effect. If alpha is `0`, no shadow will be drawn.

### `shadow_offset` (`Vector2`)

Offset of the shadow effect, in pixels.

### `shadow_size` (`int`)

Size of the shadow effect.

### `stacked_outline_count` (`int`)

The number of stacked outlines.

### `stacked_outline_{index}/color` (`Color`)

The color of the outline at `index`.
			**Note:** `index` is a value in the `0 .. stacked_outline_count - 1` range.

### `stacked_outline_{index}/size` (`int`)

The size of the outline at `index`.
			**Note:** `index` is a value in the `0 .. stacked_outline_count - 1` range.

### `stacked_shadow_count` (`int`)

The number of stacked shadows.

### `stacked_shadow_{index}/color` (`Color`)

The color of the shadow at `index`.
			**Note:** `index` is a value in the `0 .. stacked_shadow_count - 1` range.

### `stacked_shadow_{index}/offset` (`Vector2`)

The offset of the shadow at `index`.
			**Note:** `index` is a value in the `0 .. stacked_shadow_count - 1` range.

### `stacked_shadow_{index}/outline_size` (`int`)

The size of the shadow outline at `index`.
			**Note:** `index` is a value in the `0 .. stacked_shadow_count - 1` range.

## Method Descriptions

### `add_stacked_outline(index: int = -1)`

Adds a new stacked outline to the label at the given `index`. If `index` is `-1`, the new stacked outline will be added at the end of the list.

### `add_stacked_shadow(index: int = -1)`

Adds a new stacked shadow to the label at the given `index`. If `index` is `-1`, the new stacked shadow will be added at the end of the list.

### `get_stacked_outline_color(index: int) const`

Returns the color of the stacked outline at `index`.

### `get_stacked_outline_size(index: int) const`

Returns the size of the stacked outline at `index`.

### `get_stacked_shadow_color(index: int) const`

Returns the color of the stacked shadow at `index`.

### `get_stacked_shadow_offset(index: int) const`

Returns the offset of the stacked shadow at `index`.

### `get_stacked_shadow_outline_size(index: int) const`

Returns the outline size of the stacked shadow at `index`.

### `move_stacked_outline(from_index: int, to_position: int)`

Moves the stacked outline at index `from_index` to the given position `to_position` in the array.

### `move_stacked_shadow(from_index: int, to_position: int)`

Moves the stacked shadow at index `from_index` to the given position `to_position` in the array.

### `remove_stacked_outline(index: int)`

Removes the stacked outline at index `index`.

### `remove_stacked_shadow(index: int)`

Removes the stacked shadow at index `index`.

### `set_stacked_outline_color(index: int, color: Color)`

Sets the color of the stacked outline identified by the given `index` to `color`.

### `set_stacked_outline_size(index: int, size: int)`

Sets the size of the stacked outline identified by the given `index` to `size`.

### `set_stacked_shadow_color(index: int, color: Color)`

Sets the color of the stacked shadow identified by the given `index` to `color`.

### `set_stacked_shadow_offset(index: int, offset: Vector2)`

Sets the offset of the stacked shadow identified by the given `index` to `offset`.

### `set_stacked_shadow_outline_size(index: int, size: int)`

Sets the outline size of the stacked shadow identified by the given `index` to `size`.

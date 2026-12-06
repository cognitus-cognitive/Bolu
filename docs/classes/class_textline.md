# TextLine

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Holds a line of text.**

## Description

Abstraction over [TextServer](class_textserver.md) for handling a single line of text.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `alignment` | `0` |
| [int](class_int.md) | `direction` | `0` |
| [String](class_string.md) | `ellipsis_char` | `"…"` |
| [int](class_int.md) | `flags` | `3` |
| [int](class_int.md) | `orientation` | `0` |
| [bool](class_bool.md) | `preserve_control` | `false` |
| [bool](class_bool.md) | `preserve_invalid` | `true` |
| [int](class_int.md) | `text_overrun_behavior` | `3` |
| [float](class_float.md) | `width` | `-1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `add_object(key: Variant, size: Vector2, inline_align: int = 5, length: int = 1, baseline: float = 0.0)` |
| [bool](class_bool.md) | `add_string(text: String, font: Font, font_size: int, language: String = "", meta: Variant = null)` |
| `void` | `clear()` |
| `void` | `draw(canvas: RID, pos: Vector2, color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const` |
| `void` | `draw_outline(canvas: RID, pos: Vector2, outline_size: int = 1, color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const` |
| [TextLine](class_textline.md) | `duplicate() const` |
| [int](class_int.md) | `get_inferred_direction() const` |
| [float](class_float.md) | `get_line_ascent() const` |
| [float](class_float.md) | `get_line_descent() const` |
| [float](class_float.md) | `get_line_underline_position() const` |
| [float](class_float.md) | `get_line_underline_thickness() const` |
| [float](class_float.md) | `get_line_width() const` |
| [Rect2](class_rect2.md) | `get_object_rect(key: Variant) const` |
| [Array](class_array.md) | `get_objects() const` |
| [RID](class_rid.md) | `get_rid() const` |
| [Vector2](class_vector2.md) | `get_size() const` |
| [bool](class_bool.md) | `has_object(key: Variant) const` |
| [int](class_int.md) | `hit_test(coords: float) const` |
| [bool](class_bool.md) | `resize_object(key: Variant, size: Vector2, inline_align: int = 5, baseline: float = 0.0)` |
| `void` | `set_bidi_override(override: Array)` |
| `void` | `tab_align(tab_stops: PackedFloat32Array)` |

## Property Descriptions

### `alignment` (`int`)

Sets text alignment within the line as if the line was horizontal.

### `direction` (`int`)

Text writing direction.

### `ellipsis_char` (`String`)

Ellipsis character used for text clipping.

### `flags` (`int`)

Line alignment rules. For more info see [TextServer](class_textserver.md).

### `orientation` (`int`)

Text orientation.

### `preserve_control` (`bool`)

If set to `true` text will display control characters.

### `preserve_invalid` (`bool`)

If set to `true` text will display invalid characters.

### `text_overrun_behavior` (`int`)

The clipping behavior when the text exceeds the text line's set width.

### `width` (`float`)

Text line width.

## Method Descriptions

### `add_object(key: Variant, size: Vector2, inline_align: int = 5, length: int = 1, baseline: float = 0.0)`

Adds inline object to the text buffer, `key` must be unique. In the text, object is represented as `length` object replacement characters.

### `add_string(text: String, font: Font, font_size: int, language: String = "", meta: Variant = null)`

Adds text span and font to draw it.

### `clear()`

Clears text line (removes text and inline objects).

### `draw(canvas: RID, pos: Vector2, color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const`

Draw text into a canvas item at a given position, with `color`. `pos` specifies the top left corner of the bounding box. If `oversampling` is greater than zero, it is used as font oversampling factor, otherwise viewport oversampling settings are used.

### `draw_outline(canvas: RID, pos: Vector2, outline_size: int = 1, color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const`

Draw text into a canvas item at a given position, with `color`. `pos` specifies the top left corner of the bounding box. If `oversampling` is greater than zero, it is used as font oversampling factor, otherwise viewport oversampling settings are used.

### `duplicate() const`

Duplicates this [TextLine](class_textline.md).

### `get_inferred_direction() const`

Returns the text writing direction inferred by the BiDi algorithm.

### `get_line_ascent() const`

Returns the text ascent (number of pixels above the baseline for horizontal layout or to the left of baseline for vertical).

### `get_line_descent() const`

Returns the text descent (number of pixels below the baseline for horizontal layout or to the right of baseline for vertical).

### `get_line_underline_position() const`

Returns pixel offset of the underline below the baseline.

### `get_line_underline_thickness() const`

Returns thickness of the underline.

### `get_line_width() const`

Returns width (for horizontal layout) or height (for vertical) of the text.

### `get_object_rect(key: Variant) const`

Returns bounding rectangle of the inline object.

### `get_objects() const`

Returns array of inline objects.

### `get_rid() const`

Returns TextServer buffer RID.

### `get_size() const`

Returns size of the bounding box of the text.

### `has_object(key: Variant) const`

Returns `true` if an object with `key` is embedded in this line.

### `hit_test(coords: float) const`

Returns caret character offset at the specified pixel offset at the baseline. This function always returns a valid position.

### `resize_object(key: Variant, size: Vector2, inline_align: int = 5, baseline: float = 0.0)`

Sets new size and alignment of embedded object.

### `set_bidi_override(override: Array)`

Overrides BiDi for the structured text.
				Override ranges should cover full source text without overlaps. BiDi algorithm will be used on each range separately.

### `tab_align(tab_stops: PackedFloat32Array)`

Aligns text to the given tab-stops.

# TextParagraph

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Holds a paragraph of text.**

## Description

Abstraction over [TextServer](class_textserver.md) for handling a single paragraph of text.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `alignment` | `0` |
| [int](class_int.md) | `break_flags` | `3` |
| [String](class_string.md) | `custom_punctuation` | `""` |
| [int](class_int.md) | `direction` | `0` |
| [String](class_string.md) | `ellipsis_char` | `"…"` |
| [int](class_int.md) | `justification_flags` | `163` |
| [float](class_float.md) | `line_spacing` | `0.0` |
| [int](class_int.md) | `max_lines_visible` | `-1` |
| [int](class_int.md) | `orientation` | `0` |
| [bool](class_bool.md) | `preserve_control` | `false` |
| [bool](class_bool.md) | `preserve_invalid` | `true` |
| [int](class_int.md) | `text_overrun_behavior` | `0` |
| [float](class_float.md) | `width` | `-1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `add_object(key: Variant, size: Vector2, inline_align: int = 5, length: int = 1, baseline: float = 0.0)` |
| [bool](class_bool.md) | `add_string(text: String, font: Font, font_size: int, language: String = "", meta: Variant = null)` |
| `void` | `clear()` |
| `void` | `clear_dropcap()` |
| `void` | `draw(canvas: RID, pos: Vector2, color: Color = Color(1, 1, 1, 1), dc_color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const` |
| `void` | `draw_dropcap(canvas: RID, pos: Vector2, color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const` |
| `void` | `draw_dropcap_outline(canvas: RID, pos: Vector2, outline_size: int = 1, color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const` |
| `void` | `draw_line(canvas: RID, pos: Vector2, line: int, color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const` |
| `void` | `draw_line_outline(canvas: RID, pos: Vector2, line: int, outline_size: int = 1, color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const` |
| `void` | `draw_outline(canvas: RID, pos: Vector2, outline_size: int = 1, color: Color = Color(1, 1, 1, 1), dc_color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const` |
| [TextParagraph](class_textparagraph.md) | `duplicate() const` |
| [int](class_int.md) | `get_dropcap_lines() const` |
| [RID](class_rid.md) | `get_dropcap_rid() const` |
| [Vector2](class_vector2.md) | `get_dropcap_size() const` |
| [int](class_int.md) | `get_inferred_direction() const` |
| [float](class_float.md) | `get_line_ascent(line: int) const` |
| [int](class_int.md) | `get_line_count() const` |
| [float](class_float.md) | `get_line_descent(line: int) const` |
| [Rect2](class_rect2.md) | `get_line_object_rect(line: int, key: Variant) const` |
| [Array](class_array.md) | `get_line_objects(line: int) const` |
| [Vector2i](class_vector2i.md) | `get_line_range(line: int) const` |
| [RID](class_rid.md) | `get_line_rid(line: int) const` |
| [Vector2](class_vector2.md) | `get_line_size(line: int) const` |
| [float](class_float.md) | `get_line_underline_position(line: int) const` |
| [float](class_float.md) | `get_line_underline_thickness(line: int) const` |
| [float](class_float.md) | `get_line_width(line: int) const` |
| [Vector2](class_vector2.md) | `get_non_wrapped_size() const` |
| [Vector2i](class_vector2i.md) | `get_range() const` |
| [RID](class_rid.md) | `get_rid() const` |
| [Vector2](class_vector2.md) | `get_size() const` |
| [bool](class_bool.md) | `has_object(key: Variant) const` |
| [int](class_int.md) | `hit_test(coords: Vector2) const` |
| [bool](class_bool.md) | `resize_object(key: Variant, size: Vector2, inline_align: int = 5, baseline: float = 0.0)` |
| `void` | `set_bidi_override(override: Array)` |
| [bool](class_bool.md) | `set_dropcap(text: String, font: Font, font_size: int, dropcap_margins: Rect2 = Rect2(0, 0, 0, 0), language: String = "")` |
| `void` | `tab_align(tab_stops: PackedFloat32Array)` |

## Property Descriptions

### `alignment` (`int`)

Paragraph horizontal alignment.

### `break_flags` (`int`)

Line breaking rules. For more info see [TextServer](class_textserver.md).

### `custom_punctuation` (`String`)

Custom punctuation character list, used for word breaking. If set to empty string, server defaults are used.

### `direction` (`int`)

Text writing direction.

### `ellipsis_char` (`String`)

Ellipsis character used for text clipping.

### `justification_flags` (`int`)

Line fill alignment rules.

### `line_spacing` (`float`)

Additional vertical spacing between lines (in pixels), spacing is added to line descent. This value can be negative.

### `max_lines_visible` (`int`)

Limits the lines of text shown.

### `orientation` (`int`)

Text orientation.

### `preserve_control` (`bool`)

If set to `true` text will display control characters.

### `preserve_invalid` (`bool`)

If set to `true` text will display invalid characters.

### `text_overrun_behavior` (`int`)

The clipping behavior when the text exceeds the paragraph's set width.

### `width` (`float`)

Paragraph width.

## Method Descriptions

### `add_object(key: Variant, size: Vector2, inline_align: int = 5, length: int = 1, baseline: float = 0.0)`

Adds inline object to the text buffer, `key` must be unique. In the text, object is represented as `length` object replacement characters.

### `add_string(text: String, font: Font, font_size: int, language: String = "", meta: Variant = null)`

Adds text span and font to draw it.

### `clear()`

Clears text paragraph (removes text and inline objects).

### `clear_dropcap()`

Removes dropcap.

### `draw(canvas: RID, pos: Vector2, color: Color = Color(1, 1, 1, 1), dc_color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const`

Draw all lines of the text and drop cap into a canvas item at a given position, with `color`. `pos` specifies the top left corner of the bounding box. If `oversampling` is greater than zero, it is used as font oversampling factor, otherwise viewport oversampling settings are used.

### `draw_dropcap(canvas: RID, pos: Vector2, color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const`

Draw drop cap into a canvas item at a given position, with `color`. `pos` specifies the top left corner of the bounding box. If `oversampling` is greater than zero, it is used as font oversampling factor, otherwise viewport oversampling settings are used.

### `draw_dropcap_outline(canvas: RID, pos: Vector2, outline_size: int = 1, color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const`

Draw drop cap outline into a canvas item at a given position, with `color`. `pos` specifies the top left corner of the bounding box. If `oversampling` is greater than zero, it is used as font oversampling factor, otherwise viewport oversampling settings are used.

### `draw_line(canvas: RID, pos: Vector2, line: int, color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const`

Draw single line of text into a canvas item at a given position, with `color`. `pos` specifies the top left corner of the bounding box. If `oversampling` is greater than zero, it is used as font oversampling factor, otherwise viewport oversampling settings are used.

### `draw_line_outline(canvas: RID, pos: Vector2, line: int, outline_size: int = 1, color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const`

Draw outline of the single line of text into a canvas item at a given position, with `color`. `pos` specifies the top left corner of the bounding box. If `oversampling` is greater than zero, it is used as font oversampling factor, otherwise viewport oversampling settings are used.

### `draw_outline(canvas: RID, pos: Vector2, outline_size: int = 1, color: Color = Color(1, 1, 1, 1), dc_color: Color = Color(1, 1, 1, 1), oversampling: float = 0.0) const`

Draw outlines of all lines of the text and drop cap into a canvas item at a given position, with `color`. `pos` specifies the top left corner of the bounding box. If `oversampling` is greater than zero, it is used as font oversampling factor, otherwise viewport oversampling settings are used.

### `duplicate() const`

Duplicates this [TextParagraph](class_textparagraph.md).

### `get_dropcap_lines() const`

Returns number of lines used by dropcap.

### `get_dropcap_rid() const`

Returns drop cap text buffer RID.

### `get_dropcap_size() const`

Returns drop cap bounding box size.

### `get_inferred_direction() const`

Returns the text writing direction inferred by the BiDi algorithm.

### `get_line_ascent(line: int) const`

Returns the text line ascent (number of pixels above the baseline for horizontal layout or to the left of baseline for vertical).

### `get_line_count() const`

Returns number of lines in the paragraph.

### `get_line_descent(line: int) const`

Returns the text line descent (number of pixels below the baseline for horizontal layout or to the right of baseline for vertical).

### `get_line_object_rect(line: int, key: Variant) const`

Returns bounding rectangle of the inline object.

### `get_line_objects(line: int) const`

Returns array of inline objects in the line.

### `get_line_range(line: int) const`

Returns character range of the line.

### `get_line_rid(line: int) const`

Returns TextServer line buffer RID.

### `get_line_size(line: int) const`

Returns size of the bounding box of the line of text. Returned size is rounded up.

### `get_line_underline_position(line: int) const`

Returns pixel offset of the underline below the baseline.

### `get_line_underline_thickness(line: int) const`

Returns thickness of the underline.

### `get_line_width(line: int) const`

Returns width (for horizontal layout) or height (for vertical) of the line of text.

### `get_non_wrapped_size() const`

Returns the size of the bounding box of the paragraph, without line breaks.

### `get_range() const`

Returns the character range of the paragraph.

### `get_rid() const`

Returns TextServer full string buffer RID.

### `get_size() const`

Returns the size of the bounding box of the paragraph.

### `has_object(key: Variant) const`

Returns `true` if an object with `key` is embedded in this shaped text buffer.

### `hit_test(coords: Vector2) const`

Returns caret character offset at the specified coordinates. This function always returns a valid position.

### `resize_object(key: Variant, size: Vector2, inline_align: int = 5, baseline: float = 0.0)`

Sets new size and alignment of embedded object.

### `set_bidi_override(override: Array)`

Overrides BiDi for the structured text.
				Override ranges should cover full source text without overlaps. BiDi algorithm will be used on each range separately.

### `set_dropcap(text: String, font: Font, font_size: int, dropcap_margins: Rect2 = Rect2(0, 0, 0, 0), language: String = "")`

Sets drop cap, overrides previously set drop cap. Drop cap (dropped capital) is a decorative element at the beginning of a paragraph that is larger than the rest of the text.

### `tab_align(tab_stops: PackedFloat32Array)`

Aligns paragraph to the given tab-stops.

# Label

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Control](class_control.md)

**A control for displaying plain text.**

## Description

A control for displaying plain text. It gives you control over the horizontal and vertical alignment and can wrap the text inside the node's bounding rectangle. It doesn't support bold, italics, or other rich text formatting. For that, use [RichTextLabel](class_richtextlabel.md) instead.
		**Note:** A single Label node is not designed to display huge amounts of text. To display large amounts of text in a single node, consider using [RichTextLabel](class_richtextlabel.md) instead as it supports features like an integrated scroll bar and threading. [RichTextLabel](class_richtextlabel.md) generally performs better when displaying large amounts of text (several pages or more).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `autowrap_mode` | `0` |
| [int](class_int.md) | `autowrap_trim_flags` | `192` |
| [bool](class_bool.md) | `clip_text` | `false` |
| [String](class_string.md) | `ellipsis_char` | `"…"` |
| [int](class_int.md) | `horizontal_alignment` | `0` |
| [int](class_int.md) | `justification_flags` | `163` |
| [LabelSettings](class_labelsettings.md) | `label_settings` | `—` |
| [String](class_string.md) | `language` | `""` |
| [int](class_int.md) | `lines_skipped` | `0` |
| [int](class_int.md) | `max_lines_visible` | `-1` |
| [int](class_int.md) | `mouse_filter` | `2` |
| [String](class_string.md) | `paragraph_separator` | `"\\n"` |
| [int](class_int.md) | `size_flags_vertical` | `4` |
| [int](class_int.md) | `structured_text_bidi_override` | `0` |
| [Array](class_array.md) | `structured_text_bidi_override_options` | `[]` |
| [PackedFloat32Array](class_packedfloat32array.md) | `tab_stops` | `PackedFloat32Array()` |
| [String](class_string.md) | `text` | `""` |
| [int](class_int.md) | `text_direction` | `0` |
| [int](class_int.md) | `text_overrun_behavior` | `0` |
| [bool](class_bool.md) | `uppercase` | `false` |
| [int](class_int.md) | `vertical_alignment` | `0` |
| [int](class_int.md) | `visible_characters` | `-1` |
| [int](class_int.md) | `visible_characters_behavior` | `0` |
| [float](class_float.md) | `visible_ratio` | `1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Rect2](class_rect2.md) | `get_character_bounds(pos: int) const` |
| [int](class_int.md) | `get_line_count() const` |
| [int](class_int.md) | `get_line_height(line: int = -1) const` |
| [int](class_int.md) | `get_total_character_count() const` |
| [int](class_int.md) | `get_visible_line_count() const` |

## Property Descriptions

### `autowrap_mode` (`int`)

If set to something other than `TextServer.AUTOWRAP_OFF`, the text gets wrapped inside the node's bounding rectangle. If you resize the node, it will change its height automatically to show all the text.
			**Note:** Labels with autowrapping enabled must have a custom maximum width configured to work correctly, either through the Label's own `Control.custom_maximum_size` or as a result of a propagated maximum size from a parent Control with `Control.propagate_maximum_size` enabled.

### `autowrap_trim_flags` (`int`)

Autowrap space trimming flags. See `TextServer.BREAK_TRIM_START_EDGE_SPACES` and `TextServer.BREAK_TRIM_END_EDGE_SPACES` for more info.

### `clip_text` (`bool`)

If `true`, the Label only shows the text that fits inside its bounding rectangle and will clip text horizontally.

### `ellipsis_char` (`String`)

Ellipsis character used for text clipping.

### `horizontal_alignment` (`int`)

Controls the text's horizontal alignment. Supports left, center, right, and fill (also known as justify).

### `justification_flags` (`int`)

Line fill alignment rules.

### `label_settings` (`LabelSettings`)

A [LabelSettings](class_labelsettings.md) resource that can be shared between multiple [Label](class_label.md) nodes. Takes priority over theme properties.

### `language` (`String`)

Language code used for line-breaking and text shaping algorithms. If left empty, the current locale is used instead.

### `lines_skipped` (`int`)

The number of the lines ignored and not displayed from the start of the `text` value.

### `max_lines_visible` (`int`)

Limits the lines of text the node shows on screen.

### `paragraph_separator` (`String`)

String used as a paragraph separator. Each paragraph is processed independently, in its own BiDi context.

### `structured_text_bidi_override` (`int`)

Set BiDi algorithm override for the structured text.

### `structured_text_bidi_override_options` (`Array`)

Set additional options for BiDi override.

### `tab_stops` (`PackedFloat32Array`)

Aligns text to the given tab-stops.

### `text` (`String`)

The text to display on screen.

### `text_direction` (`int`)

Base text writing direction.

### `text_overrun_behavior` (`int`)

The clipping behavior when the text exceeds the node's bounding rectangle.

### `uppercase` (`bool`)

If `true`, all the text displays as UPPERCASE.

### `vertical_alignment` (`int`)

Controls the text's vertical alignment. Supports top, center, bottom, and fill.

### `visible_characters` (`int`)

The number of characters to display. If set to `-1`, all characters are displayed. This can be useful when animating the text appearing in a dialog box.
			**Note:** Setting this property updates `visible_ratio` accordingly.
			**Note:** Characters are counted as Unicode codepoints. A single visible grapheme may contain multiple codepoints (e.g. certain emoji use three codepoints). A single codepoint may contain two UTF-16 characters, which are used in C# strings.

### `visible_characters_behavior` (`int`)

The clipping behavior when `visible_characters` or `visible_ratio` is set.

### `visible_ratio` (`float`)

The fraction of characters to display, relative to the total number of characters (see `get_total_character_count`). If set to `1.0`, all characters are displayed. If set to `0.5`, only half of the characters will be displayed. This can be useful when animating the text appearing in a dialog box.
			**Note:** Setting this property updates `visible_characters` accordingly.

## Method Descriptions

### `get_character_bounds(pos: int) const`

Returns the bounding rectangle of the character at position `pos` in the label's local coordinate system. If the character is a non-visual character or `pos` is outside the valid range, an empty [Rect2](class_rect2.md) is returned. If the character is a part of a composite grapheme, the bounding rectangle of the whole grapheme is returned.

### `get_line_count() const`

Returns the number of lines of text the Label has.

### `get_line_height(line: int = -1) const`

Returns the height of the line `line`.
				If `line` is set to `-1`, returns the biggest line height.
				If there are no lines, returns font size in pixels.

### `get_total_character_count() const`

Returns the total number of printable characters in the text (excluding spaces and newlines).

### `get_visible_line_count() const`

Returns the number of lines shown. Useful if the [Label](class_label.md)'s height cannot currently display all lines.

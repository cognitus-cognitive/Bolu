# TextMesh

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PrimitiveMesh](class_primitivemesh.md)

**Generate a [PrimitiveMesh](class_primitivemesh.md) from the text.**

## Description

Generate a [PrimitiveMesh](class_primitivemesh.md) from the text.
		TextMesh can be generated only when using dynamic fonts with vector glyph contours. Bitmap fonts (including bitmap data in the TrueType/OpenType containers, like color emoji fonts) are not supported.
		The UV layout is arranged in 4 horizontal strips, top to bottom: 40% of the height for the front face, 40% for the back face, 10% for the outer edges and 10% for the inner edges.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `autowrap_mode` | `0` |
| [float](class_float.md) | `curve_step` | `0.5` |
| [float](class_float.md) | `depth` | `0.05` |
| [Font](class_font.md) | `font` | `—` |
| [int](class_int.md) | `font_size` | `16` |
| [int](class_int.md) | `horizontal_alignment` | `1` |
| [int](class_int.md) | `justification_flags` | `163` |
| [String](class_string.md) | `language` | `""` |
| [float](class_float.md) | `line_spacing` | `0.0` |
| [Vector2](class_vector2.md) | `offset` | `Vector2(0, 0)` |
| [float](class_float.md) | `pixel_size` | `0.01` |
| [int](class_int.md) | `structured_text_bidi_override` | `0` |
| [Array](class_array.md) | `structured_text_bidi_override_options` | `[]` |
| [String](class_string.md) | `text` | `""` |
| [int](class_int.md) | `text_direction` | `0` |
| [bool](class_bool.md) | `uppercase` | `false` |
| [int](class_int.md) | `vertical_alignment` | `1` |
| [float](class_float.md) | `width` | `500.0` |

## Property Descriptions

### `autowrap_mode` (`int`)

If set to something other than `TextServer.AUTOWRAP_OFF`, the text gets wrapped inside the node's bounding rectangle. If you resize the node, it will change its height automatically to show all the text.

### `curve_step` (`float`)

Step (in pixels) used to approximate Bézier curves. Lower values result in smoother curves, but is slower to generate and render. Consider adjusting this according to the font size and the typical viewing distance.
			**Note:** Changing this property will regenerate the mesh, which is a slow operation, especially with large font sizes and long texts.

### `depth` (`float`)

Depths of the mesh, if set to `0.0` only front surface, is generated, and UV layout is changed to use full texture for the front face only.

### `font` (`Font`)

Font configuration used to display text.

### `font_size` (`int`)

Font size of the [TextMesh](class_textmesh.md)'s text. This property works in tandem with `pixel_size`. Higher values will result in a more detailed font, regardless of `curve_step` and `pixel_size`. Consider keeping this value below 63 (inclusive) for good performance, and adjust `pixel_size` as needed to enlarge text.
			**Note:** Changing this property will regenerate the mesh, which is a slow operation, especially with large font sizes and long texts. To change the text's size in real-time efficiently, change the node's `Node3D.scale` instead.

### `horizontal_alignment` (`int`)

Controls the text's horizontal alignment. Supports left, center, right, and fill (also known as justify).

### `justification_flags` (`int`)

Line fill alignment rules.

### `language` (`String`)

Language code used for line-breaking and text shaping algorithms. If left empty, the current locale is used instead.

### `line_spacing` (`float`)

Additional vertical spacing between lines (in pixels), spacing is added to line descent. This value can be negative.

### `offset` (`Vector2`)

The text drawing offset (in pixels).
			**Note:** Changing this property will regenerate the mesh, which is a slow operation. To change the text's position in real-time efficiently, change the node's `Node3D.position` instead.

### `pixel_size` (`float`)

The size of one pixel's width on the text to scale it in 3D. This property works in tandem with `font_size`.
			**Note:** Changing this property will regenerate the mesh, which is a slow operation, especially with large font sizes and long texts. To change the text's size in real-time efficiently, change the node's `Node3D.scale` instead.

### `structured_text_bidi_override` (`int`)

Set BiDi algorithm override for the structured text.

### `structured_text_bidi_override_options` (`Array`)

Set additional options for BiDi override.

### `text` (`String`)

The text to generate mesh from.
			**Note:** Due to being a [Resource](class_resource.md), it doesn't follow the rules of `Node.auto_translate_mode`. If disabling translation is desired, it should be done manually with `Object.set_message_translation`.

### `text_direction` (`int`)

Base text writing direction.

### `uppercase` (`bool`)

If `true`, all the text displays as UPPERCASE.

### `vertical_alignment` (`int`)

Controls the text's vertical alignment. Supports top, center, and bottom.

### `width` (`float`)

Text width (in pixels), used for fill alignment.

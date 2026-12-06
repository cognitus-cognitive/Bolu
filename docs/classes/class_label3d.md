# Label3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [GeometryInstance3D](class_geometryinstance3d.md)

**A node for displaying plain text in 3D space.**

## Description

A node for displaying plain text in 3D space. By adjusting various properties of this node, you can configure things such as the text's appearance and whether it always faces the camera.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `alpha_antialiasing_edge` | `0.0` |
| [int](class_int.md) | `alpha_antialiasing_mode` | `0` |
| [int](class_int.md) | `alpha_cut` | `0` |
| [float](class_float.md) | `alpha_hash_scale` | `1.0` |
| [float](class_float.md) | `alpha_scissor_threshold` | `0.5` |
| [int](class_int.md) | `autowrap_mode` | `0` |
| [int](class_int.md) | `autowrap_trim_flags` | `192` |
| [int](class_int.md) | `billboard` | `0` |
| [int](class_int.md) | `cast_shadow` | `0` |
| [bool](class_bool.md) | `double_sided` | `true` |
| [bool](class_bool.md) | `fixed_size` | `false` |
| [Font](class_font.md) | `font` | `—` |
| [int](class_int.md) | `font_size` | `32` |
| [int](class_int.md) | `gi_mode` | `0` |
| [int](class_int.md) | `horizontal_alignment` | `1` |
| [int](class_int.md) | `justification_flags` | `163` |
| [String](class_string.md) | `language` | `""` |
| [float](class_float.md) | `line_spacing` | `0.0` |
| [Color](class_color.md) | `modulate` | `Color(1, 1, 1, 1)` |
| [bool](class_bool.md) | `no_depth_test` | `false` |
| [Vector2](class_vector2.md) | `offset` | `Vector2(0, 0)` |
| [Color](class_color.md) | `outline_modulate` | `Color(0, 0, 0, 1)` |
| [int](class_int.md) | `outline_render_priority` | `-1` |
| [int](class_int.md) | `outline_size` | `12` |
| [float](class_float.md) | `pixel_size` | `0.005` |
| [int](class_int.md) | `render_priority` | `0` |
| [bool](class_bool.md) | `shaded` | `false` |
| [int](class_int.md) | `structured_text_bidi_override` | `0` |
| [Array](class_array.md) | `structured_text_bidi_override_options` | `[]` |
| [String](class_string.md) | `text` | `""` |
| [int](class_int.md) | `text_direction` | `0` |
| [int](class_int.md) | `texture_filter` | `3` |
| [bool](class_bool.md) | `uppercase` | `false` |
| [int](class_int.md) | `vertical_alignment` | `1` |
| [float](class_float.md) | `width` | `500.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [TriangleMesh](class_trianglemesh.md) | `generate_triangle_mesh() const` |
| [bool](class_bool.md) | `get_draw_flag(flag: int) const` |
| `void` | `set_draw_flag(flag: int, enabled: bool)` |

## Enumerations & Constants

- [DrawFlags] `FLAG_SHADED = 0` — If set, lights in the environment affect the label.
- [DrawFlags] `FLAG_DOUBLE_SIDED = 1` — If set, text can be seen from the back as well. If not, the text is invisible when looking at it from behind.
- [DrawFlags] `FLAG_DISABLE_DEPTH_TEST = 2` — Disables the depth test, so this object is drawn on top of all others. However, objects drawn after it in the draw order may cover it.
- [DrawFlags] `FLAG_FIXED_SIZE = 3` — Label is scaled by depth so that it always appears the same size on screen.
- [DrawFlags] `FLAG_MAX = 4` — Represents the size of the `DrawFlags` enum.
- [AlphaCutMode] `ALPHA_CUT_DISABLED = 0` — This mode performs standard alpha blending. It can display translucent areas, but transparency sorting issues may be visible when multiple transparent materials are overlapping. `GeometryInstance3D.cast_shadow` has no effect when this transparency mode is used; the [Label3D](class_label3d.md) will never cast shadows.
- [AlphaCutMode] `ALPHA_CUT_DISCARD = 1` — This mode only allows fully transparent or fully opaque pixels. Harsh edges will be visible unless some form of screen-space antialiasing is enabled (see `ProjectSettings.rendering/anti_aliasing/quality/screen_space_aa`). This mode is also known as *alpha testing* or *1-bit transparency*.
			**Note:** This mode might have issues with anti-aliased fonts and outlines, try adjusting `alpha_scissor_threshold` or using MSDF font.
			**Note:** When using text with overlapping glyphs (e.g., cursive scripts), this mode might have transparency sorting issues between the main text and the outline.
- [AlphaCutMode] `ALPHA_CUT_OPAQUE_PREPASS = 2` — This mode draws fully opaque pixels in the depth prepass. This is slower than `ALPHA_CUT_DISABLED` or `ALPHA_CUT_DISCARD`, but it allows displaying translucent areas and smooth edges while using proper sorting.
			**Note:** When using text with overlapping glyphs (e.g., cursive scripts), this mode might have transparency sorting issues between the main text and the outline.
- [AlphaCutMode] `ALPHA_CUT_HASH = 3` — This mode draws cuts off all values below a spatially-deterministic threshold, the rest will remain opaque.

## Property Descriptions

### `alpha_antialiasing_edge` (`float`)

Threshold at which antialiasing will be applied on the alpha channel.

### `alpha_antialiasing_mode` (`int`)

The type of alpha antialiasing to apply.

### `alpha_cut` (`int`)

The alpha cutting mode to use for the sprite.

### `alpha_hash_scale` (`float`)

The hashing scale for Alpha Hash. Recommended values between `0` and `2`.

### `alpha_scissor_threshold` (`float`)

Threshold at which the alpha scissor will discard values.

### `autowrap_mode` (`int`)

If set to something other than `TextServer.AUTOWRAP_OFF`, the text gets wrapped inside the node's bounding rectangle. If you resize the node, it will change its height automatically to show all the text.

### `autowrap_trim_flags` (`int`)

Autowrap space trimming flags. See `TextServer.BREAK_TRIM_START_EDGE_SPACES` and `TextServer.BREAK_TRIM_END_EDGE_SPACES` for more info.

### `billboard` (`int`)

The billboard mode to use for the label.

### `double_sided` (`bool`)

If `true`, text can be seen from the back as well, if `false`, it is invisible when looking at it from behind.

### `fixed_size` (`bool`)

If `true`, the label is rendered at the same size regardless of distance. The label's size on screen is the same as if the camera was `1.0` units away from the label's origin, regardless of the actual distance from the camera. The [Camera3D](class_camera3d.md)'s field of view (or `Camera3D.size` when in orthogonal/frustum mode) still affects the size the label is drawn at.

### `font` (`Font`)

Font configuration used to display text.

### `font_size` (`int`)

Font size of the [Label3D](class_label3d.md)'s text. To make the font look more detailed when up close, increase `font_size` while decreasing `pixel_size` at the same time.
			Higher font sizes require more time to render new characters, which can cause stuttering during gameplay.

### `horizontal_alignment` (`int`)

Controls the text's horizontal alignment. Supports left, center, right, and fill (also known as justify).

### `justification_flags` (`int`)

Line fill alignment rules.

### `language` (`String`)

Language code used for line-breaking and text shaping algorithms. If left empty, the current locale is used instead.

### `line_spacing` (`float`)

Additional vertical spacing between lines (in pixels), spacing is added to line descent. This value can be negative.

### `modulate` (`Color`)

Text [Color](class_color.md) of the [Label3D](class_label3d.md).

### `no_depth_test` (`bool`)

If `true`, depth testing is disabled and the object will be drawn in render order.

### `offset` (`Vector2`)

The text drawing offset (in pixels).

### `outline_modulate` (`Color`)

The tint of text outline.

### `outline_render_priority` (`int`)

Sets the render priority for the text outline. Higher priority objects will be sorted in front of lower priority objects.
			**Note:** This only applies if `alpha_cut` is set to `ALPHA_CUT_DISABLED` (default value).
			**Note:** This only applies to sorting of transparent objects. This will not impact how transparent objects are sorted relative to opaque objects. This is because opaque objects are not sorted, while transparent objects are sorted from back to front (subject to priority).

### `outline_size` (`int`)

Text outline size.

### `pixel_size` (`float`)

The size of one pixel's width on the label to scale it in 3D. To make the font look more detailed when up close, increase `font_size` while decreasing `pixel_size` at the same time.

### `render_priority` (`int`)

Sets the render priority for the text. Higher priority objects will be sorted in front of lower priority objects.
			**Note:** This only applies if `alpha_cut` is set to `ALPHA_CUT_DISABLED` (default value).
			**Note:** This only applies to sorting of transparent objects. This will not impact how transparent objects are sorted relative to opaque objects. This is because opaque objects are not sorted, while transparent objects are sorted from back to front (subject to priority).

### `shaded` (`bool`)

If `true`, the [Light3D](class_light3d.md) in the [Environment](class_environment.md) has effects on the label.

### `structured_text_bidi_override` (`int`)

Set BiDi algorithm override for the structured text.

### `structured_text_bidi_override_options` (`Array`)

Set additional options for BiDi override.

### `text` (`String`)

The text to display on screen.

### `text_direction` (`int`)

Base text writing direction.

### `texture_filter` (`int`)

Filter flags for the texture.

### `uppercase` (`bool`)

If `true`, all the text displays as UPPERCASE.

### `vertical_alignment` (`int`)

Controls the text's vertical alignment. Supports top, center, and bottom.

### `width` (`float`)

Text width (in pixels), used for autowrap and fill alignment.

## Method Descriptions

### `generate_triangle_mesh() const`

Returns a [TriangleMesh](class_trianglemesh.md) with the label's vertices following its current configuration (such as its `pixel_size`).

### `get_draw_flag(flag: int) const`

Returns the value of the specified flag.

### `set_draw_flag(flag: int, enabled: bool)`

If `true`, the specified `flag` will be enabled.

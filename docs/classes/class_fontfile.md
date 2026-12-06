# FontFile

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Font](class_font.md)

**Holds font source data and prerendered glyph cache, imported from a dynamic or a bitmap font.**

## Description

[FontFile](class_fontfile.md) contains a set of glyphs to represent Unicode characters imported from a font file, as well as a cache of rasterized glyphs, and a set of fallback [Font](class_font.md)s to use.
		Use [FontVariation](class_fontvariation.md) to access specific OpenType variation of the font, create simulated bold / slanted version, and draw lines of text.
		For more complex text processing, use [FontVariation](class_fontvariation.md) in conjunction with [TextLine](class_textline.md) or [TextParagraph](class_textparagraph.md).
		Supported font formats:
		- Dynamic font importer: TrueType (.ttf), TrueType collection (.ttc), OpenType (.otf), OpenType collection (.otc), WOFF (.woff), WOFF2 (.woff2), Type 1 (.pfb, .pfm).
		- Bitmap font importer: AngelCode BMFont (.fnt, .font), text and binary (version 3) format variants.
		- Monospace image font importer: All supported image formats.
		**Note:** A character is a symbol that represents an item (letter, digit etc.) in an abstract way.
		**Note:** A glyph is a bitmap or a shape used to draw one or more characters in a context-dependent manner. Glyph indices are bound to the specific font data source.
		**Note:** If none of the font data sources contain glyphs for a character used in a string, the character in question will be replaced with a box displaying its hexadecimal code.
		

```gdscript
var f = load("res://BarlowCondensed-Bold.ttf")
		$Label.add_theme_font_override("font", f)
		$Label.add_theme_font_size_override("font_size", 64)
```

		
```csharp
var f = ResourceLoader.Load<FontFile>("res://BarlowCondensed-Bold.ttf");
		GetNode("Label").AddThemeFontOverride("font", f);
		GetNode("Label").AddThemeFontSizeOverride("font_size", 64);
```

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `allow_system_fallback` | `true` |
| [int](class_int.md) | `antialiasing` | `1` |
| [PackedByteArray](class_packedbytearray.md) | `data` | `PackedByteArray()` |
| [bool](class_bool.md) | `disable_embedded_bitmaps` | `true` |
| [int](class_int.md) | `fixed_size` | `0` |
| [int](class_int.md) | `fixed_size_scale_mode` | `0` |
| [String](class_string.md) | `font_name` | `""` |
| [int](class_int.md) | `font_stretch` | `100` |
| [int](class_int.md) | `font_style` | `0` |
| [int](class_int.md) | `font_weight` | `400` |
| [bool](class_bool.md) | `force_autohinter` | `false` |
| [bool](class_bool.md) | `generate_mipmaps` | `false` |
| [int](class_int.md) | `hinting` | `1` |
| [bool](class_bool.md) | `keep_rounding_remainders` | `true` |
| [bool](class_bool.md) | `modulate_color_glyphs` | `false` |
| [int](class_int.md) | `msdf_pixel_range` | `16` |
| [int](class_int.md) | `msdf_size` | `48` |
| [bool](class_bool.md) | `multichannel_signed_distance_field` | `false` |
| [Dictionary](class_dictionary.md) | `opentype_feature_overrides` | `{}` |
| [float](class_float.md) | `oversampling` | `0.0` |
| [String](class_string.md) | `style_name` | `""` |
| [int](class_int.md) | `subpixel_positioning` | `1` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `clear_cache()` |
| `void` | `clear_glyphs(cache_index: int, size: Vector2i)` |
| `void` | `clear_kerning_map(cache_index: int, size: int)` |
| `void` | `clear_size_cache(cache_index: int)` |
| `void` | `clear_textures(cache_index: int, size: Vector2i)` |
| [float](class_float.md) | `get_cache_ascent(cache_index: int, size: int) const` |
| [int](class_int.md) | `get_cache_count() const` |
| [float](class_float.md) | `get_cache_descent(cache_index: int, size: int) const` |
| [float](class_float.md) | `get_cache_scale(cache_index: int, size: int) const` |
| [float](class_float.md) | `get_cache_underline_position(cache_index: int, size: int) const` |
| [float](class_float.md) | `get_cache_underline_thickness(cache_index: int, size: int) const` |
| [int](class_int.md) | `get_char_from_glyph_index(size: int, glyph_index: int) const` |
| [float](class_float.md) | `get_embolden(cache_index: int) const` |
| [float](class_float.md) | `get_extra_baseline_offset(cache_index: int) const` |
| [int](class_int.md) | `get_extra_spacing(cache_index: int, spacing: int) const` |
| [int](class_int.md) | `get_face_index(cache_index: int) const` |
| [Vector2](class_vector2.md) | `get_glyph_advance(cache_index: int, size: int, glyph: int) const` |
| [int](class_int.md) | `get_glyph_index(size: int, char: int, variation_selector: int) const` |
| [PackedInt32Array](class_packedint32array.md) | `get_glyph_list(cache_index: int, size: Vector2i) const` |
| [Vector2](class_vector2.md) | `get_glyph_offset(cache_index: int, size: Vector2i, glyph: int) const` |
| [Vector2](class_vector2.md) | `get_glyph_size(cache_index: int, size: Vector2i, glyph: int) const` |
| [int](class_int.md) | `get_glyph_texture_idx(cache_index: int, size: Vector2i, glyph: int) const` |
| [Rect2](class_rect2.md) | `get_glyph_uv_rect(cache_index: int, size: Vector2i, glyph: int) const` |
| [Vector2](class_vector2.md) | `get_kerning(cache_index: int, size: int, glyph_pair: Vector2i) const` |
| `Vector2i[]` | `get_kerning_list(cache_index: int, size: int) const` |
| [bool](class_bool.md) | `get_language_support_override(language: String) const` |
| [PackedStringArray](class_packedstringarray.md) | `get_language_support_overrides() const` |
| [bool](class_bool.md) | `get_script_support_override(script: String) const` |
| [PackedStringArray](class_packedstringarray.md) | `get_script_support_overrides() const` |
| `Vector2i[]` | `get_size_cache_list(cache_index: int) const` |
| [int](class_int.md) | `get_texture_count(cache_index: int, size: Vector2i) const` |
| [Image](class_image.md) | `get_texture_image(cache_index: int, size: Vector2i, texture_index: int) const` |
| [PackedInt32Array](class_packedint32array.md) | `get_texture_offsets(cache_index: int, size: Vector2i, texture_index: int) const` |
| [Transform2D](class_transform2d.md) | `get_transform(cache_index: int) const` |
| [Dictionary](class_dictionary.md) | `get_variation_coordinates(cache_index: int) const` |
| [int](class_int.md) | `load_bitmap_font(path: String)` |
| [int](class_int.md) | `load_dynamic_font(path: String)` |
| `void` | `remove_cache(cache_index: int)` |
| `void` | `remove_glyph(cache_index: int, size: Vector2i, glyph: int)` |
| `void` | `remove_kerning(cache_index: int, size: int, glyph_pair: Vector2i)` |
| `void` | `remove_language_support_override(language: String)` |
| `void` | `remove_script_support_override(script: String)` |
| `void` | `remove_size_cache(cache_index: int, size: Vector2i)` |
| `void` | `remove_texture(cache_index: int, size: Vector2i, texture_index: int)` |
| `void` | `render_glyph(cache_index: int, size: Vector2i, index: int)` |
| `void` | `render_range(cache_index: int, size: Vector2i, start: int, end: int)` |
| `void` | `set_cache_ascent(cache_index: int, size: int, ascent: float)` |
| `void` | `set_cache_descent(cache_index: int, size: int, descent: float)` |
| `void` | `set_cache_scale(cache_index: int, size: int, scale: float)` |
| `void` | `set_cache_underline_position(cache_index: int, size: int, underline_position: float)` |
| `void` | `set_cache_underline_thickness(cache_index: int, size: int, underline_thickness: float)` |
| `void` | `set_embolden(cache_index: int, strength: float)` |
| `void` | `set_extra_baseline_offset(cache_index: int, baseline_offset: float)` |
| `void` | `set_extra_spacing(cache_index: int, spacing: int, value: int)` |
| `void` | `set_face_index(cache_index: int, face_index: int)` |
| `void` | `set_glyph_advance(cache_index: int, size: int, glyph: int, advance: Vector2)` |
| `void` | `set_glyph_offset(cache_index: int, size: Vector2i, glyph: int, offset: Vector2)` |
| `void` | `set_glyph_size(cache_index: int, size: Vector2i, glyph: int, gl_size: Vector2)` |
| `void` | `set_glyph_texture_idx(cache_index: int, size: Vector2i, glyph: int, texture_idx: int)` |
| `void` | `set_glyph_uv_rect(cache_index: int, size: Vector2i, glyph: int, uv_rect: Rect2)` |
| `void` | `set_kerning(cache_index: int, size: int, glyph_pair: Vector2i, kerning: Vector2)` |
| `void` | `set_language_support_override(language: String, supported: bool)` |
| `void` | `set_script_support_override(script: String, supported: bool)` |
| `void` | `set_texture_image(cache_index: int, size: Vector2i, texture_index: int, image: Image)` |
| `void` | `set_texture_offsets(cache_index: int, size: Vector2i, texture_index: int, offset: PackedInt32Array)` |
| `void` | `set_transform(cache_index: int, transform: Transform2D)` |
| `void` | `set_variation_coordinates(cache_index: int, variation_coordinates: Dictionary)` |

## Property Descriptions

### `allow_system_fallback` (`bool`)

If set to `true`, system fonts can be automatically used as fallbacks.

### `antialiasing` (`int`)

Font anti-aliasing mode.

### `data` (`PackedByteArray`)

Contents of the dynamic font source file.

### `disable_embedded_bitmaps` (`bool`)

If set to `true`, embedded font bitmap loading is disabled (bitmap-only and color fonts ignore this property).

### `fixed_size` (`int`)

Font size, used only for the bitmap fonts.

### `fixed_size_scale_mode` (`int`)

Scaling mode, used only for the bitmap fonts with `fixed_size` greater than zero.

### `font_name` (`String`)

Font family name.

### `font_stretch` (`int`)

Font stretch amount, compared to a normal width. A percentage value between `50%` and `200%`.

### `font_style` (`int`)

Font style flags.

### `font_weight` (`int`)

Weight (boldness) of the font. A value in the `100...999` range, normal font weight is `400`, bold font weight is `700`.

### `force_autohinter` (`bool`)

If set to `true`, auto-hinting is supported and preferred over font built-in hinting. Used by dynamic fonts only (MSDF fonts don't support hinting).

### `generate_mipmaps` (`bool`)

If set to `true`, generate mipmaps for the font textures.

### `hinting` (`int`)

Font hinting mode. Used by dynamic fonts only.

### `keep_rounding_remainders` (`bool`)

If set to `true`, when aligning glyphs to the pixel boundaries rounding remainders are accumulated to ensure more uniform glyph distribution. This setting has no effect if subpixel positioning is enabled.

### `modulate_color_glyphs` (`bool`)

If set to `true`, color modulation is applied when drawing colored glyphs, otherwise it's applied to the monochrome glyphs only.

### `msdf_pixel_range` (`int`)

The width of the range around the shape between the minimum and maximum representable signed distance. If using font outlines, `msdf_pixel_range` must be set to at least *twice* the size of the largest font outline. The default `msdf_pixel_range` value of `16` allows outline sizes up to `8` to look correct.

### `msdf_size` (`int`)

Source font size used to generate MSDF textures. Higher values allow for more precision, but are slower to render and require more memory. Only increase this value if you notice a visible lack of precision in glyph rendering.

### `multichannel_signed_distance_field` (`bool`)

If set to `true`, glyphs of all sizes are rendered using single multichannel signed distance field (MSDF) generated from the dynamic font vector data. Since this approach does not rely on rasterizing the font every time its size changes, this allows for resizing the font in real-time without any performance penalty. Text will also not look grainy for [Control](class_control.md)s that are scaled down (or for [Label3D](class_label3d.md)s viewed from a long distance). As a downside, font hinting is not available with MSDF. The lack of font hinting may result in less crisp and less readable fonts at small sizes.
			**Note:** If using font outlines, `msdf_pixel_range` must be set to at least *twice* the size of the largest font outline.
			**Note:** MSDF font rendering does not render glyphs with overlapping shapes correctly. Overlapping shapes are not valid per the OpenType standard, but are still commonly found in many font files, especially those converted by Google Fonts. To avoid issues with overlapping glyphs, consider downloading the font file directly from the type foundry instead of relying on Google Fonts.

### `opentype_feature_overrides` (`Dictionary`)

Font OpenType feature set override.

### `oversampling` (`float`)

If set to a positive value, overrides the oversampling factor of the viewport this font is used in. See `Viewport.oversampling`. This value doesn't override the [code skip-lint]oversampling[/code] parameter of [code skip-lint]draw_*[/code] methods.

### `style_name` (`String`)

Font style name.

### `subpixel_positioning` (`int`)

Font glyph subpixel positioning mode. Subpixel positioning provides shaper text and better kerning for smaller font sizes, at the cost of higher memory usage and lower font rasterization speed. Use `TextServer.SUBPIXEL_POSITIONING_AUTO` to automatically enable it based on the font size.

## Method Descriptions

### `clear_cache()`

Removes all font cache entries.

### `clear_glyphs(cache_index: int, size: Vector2i)`

Removes all rendered glyph information from the cache entry.
				**Note:** This function will not remove textures associated with the glyphs, use `remove_texture` to remove them manually.

### `clear_kerning_map(cache_index: int, size: int)`

Removes all kerning overrides.

### `clear_size_cache(cache_index: int)`

Removes all font sizes from the cache entry.

### `clear_textures(cache_index: int, size: Vector2i)`

Removes all textures from font cache entry.
				**Note:** This function will not remove glyphs associated with the texture, use `remove_glyph` to remove them manually.

### `get_cache_ascent(cache_index: int, size: int) const`

Returns the font ascent (number of pixels above the baseline).

### `get_cache_count() const`

Returns number of the font cache entries.

### `get_cache_descent(cache_index: int, size: int) const`

Returns the font descent (number of pixels below the baseline).

### `get_cache_scale(cache_index: int, size: int) const`

Returns scaling factor of the color bitmap font.

### `get_cache_underline_position(cache_index: int, size: int) const`

Returns pixel offset of the underline below the baseline.

### `get_cache_underline_thickness(cache_index: int, size: int) const`

Returns thickness of the underline in pixels.

### `get_char_from_glyph_index(size: int, glyph_index: int) const`

Returns character code associated with `glyph_index`, or `0` if `glyph_index` is invalid. See `get_glyph_index`.

### `get_embolden(cache_index: int) const`

Returns embolden strength, if is not equal to zero, emboldens the font outlines. Negative values reduce the outline thickness.

### `get_extra_baseline_offset(cache_index: int) const`

Returns extra baseline offset (as a fraction of font height).

### `get_extra_spacing(cache_index: int, spacing: int) const`

Returns spacing for `spacing` in pixels (not relative to the font size).

### `get_face_index(cache_index: int) const`

Returns an active face index in the TrueType / OpenType collection.

### `get_glyph_advance(cache_index: int, size: int, glyph: int) const`

Returns glyph advance (offset of the next glyph).
				**Note:** Advance for glyphs outlines is the same as the base glyph advance and is not saved.

### `get_glyph_index(size: int, char: int, variation_selector: int) const`

Returns the glyph index of a `char`, optionally modified by the `variation_selector`.

### `get_glyph_list(cache_index: int, size: Vector2i) const`

Returns list of rendered glyphs in the cache entry.

### `get_glyph_offset(cache_index: int, size: Vector2i, glyph: int) const`

Returns glyph offset from the baseline.

### `get_glyph_size(cache_index: int, size: Vector2i, glyph: int) const`

Returns glyph size.

### `get_glyph_texture_idx(cache_index: int, size: Vector2i, glyph: int) const`

Returns index of the cache texture containing the glyph.

### `get_glyph_uv_rect(cache_index: int, size: Vector2i, glyph: int) const`

Returns rectangle in the cache texture containing the glyph.

### `get_kerning(cache_index: int, size: int, glyph_pair: Vector2i) const`

Returns kerning for the pair of glyphs.

### `get_kerning_list(cache_index: int, size: int) const`

Returns list of the kerning overrides.

### `get_language_support_override(language: String) const`

Returns `true` if support override is enabled for the `language`.

### `get_language_support_overrides() const`

Returns list of language support overrides.

### `get_script_support_override(script: String) const`

Returns `true` if support override is enabled for the `script`.

### `get_script_support_overrides() const`

Returns list of script support overrides.

### `get_size_cache_list(cache_index: int) const`

Returns list of the font sizes in the cache. Each size is [Vector2i](class_vector2i.md) with font size and outline size.

### `get_texture_count(cache_index: int, size: Vector2i) const`

Returns number of textures used by font cache entry.

### `get_texture_image(cache_index: int, size: Vector2i, texture_index: int) const`

Returns a copy of the font cache texture image.

### `get_texture_offsets(cache_index: int, size: Vector2i, texture_index: int) const`

Returns a copy of the array containing glyph packing data.

### `get_transform(cache_index: int) const`

Returns 2D transform, applied to the font outlines, can be used for slanting, flipping and rotating glyphs.

### `get_variation_coordinates(cache_index: int) const`

Returns variation coordinates for the specified font cache entry. See `Font.get_supported_variation_list` for more info.

### `load_bitmap_font(path: String)`

Loads an AngelCode BMFont (.fnt, .font) bitmap font from file `path`.
				**Warning:** This method should only be used in the editor or in cases when you need to load external fonts at run-time, such as fonts located at the `user://` directory.

### `load_dynamic_font(path: String)`

Loads a TrueType (.ttf), OpenType (.otf), WOFF (.woff), WOFF2 (.woff2) or Type 1 (.pfb, .pfm) dynamic font from file `path`.
				**Warning:** This method should only be used in the editor or in cases when you need to load external fonts at run-time, such as fonts located at the `user://` directory.

### `remove_cache(cache_index: int)`

Removes specified font cache entry.

### `remove_glyph(cache_index: int, size: Vector2i, glyph: int)`

Removes specified rendered glyph information from the cache entry.
				**Note:** This function will not remove textures associated with the glyphs, use `remove_texture` to remove them manually.

### `remove_kerning(cache_index: int, size: int, glyph_pair: Vector2i)`

Removes kerning override for the pair of glyphs.

### `remove_language_support_override(language: String)`

Remove language support override.

### `remove_script_support_override(script: String)`

Removes script support override.

### `remove_size_cache(cache_index: int, size: Vector2i)`

Removes specified font size from the cache entry.

### `remove_texture(cache_index: int, size: Vector2i, texture_index: int)`

Removes specified texture from the cache entry.
				**Note:** This function will not remove glyphs associated with the texture. Remove them manually using `remove_glyph`.

### `render_glyph(cache_index: int, size: Vector2i, index: int)`

Renders specified glyph to the font cache texture.

### `render_range(cache_index: int, size: Vector2i, start: int, end: int)`

Renders the range of characters to the font cache texture.

### `set_cache_ascent(cache_index: int, size: int, ascent: float)`

Sets the font ascent (number of pixels above the baseline).

### `set_cache_descent(cache_index: int, size: int, descent: float)`

Sets the font descent (number of pixels below the baseline).

### `set_cache_scale(cache_index: int, size: int, scale: float)`

Sets scaling factor of the color bitmap font.

### `set_cache_underline_position(cache_index: int, size: int, underline_position: float)`

Sets pixel offset of the underline below the baseline.

### `set_cache_underline_thickness(cache_index: int, size: int, underline_thickness: float)`

Sets thickness of the underline in pixels.

### `set_embolden(cache_index: int, strength: float)`

Sets embolden strength, if is not equal to zero, emboldens the font outlines. Negative values reduce the outline thickness.

### `set_extra_baseline_offset(cache_index: int, baseline_offset: float)`

Sets extra baseline offset (as a fraction of font height).

### `set_extra_spacing(cache_index: int, spacing: int, value: int)`

Sets the spacing for `spacing` to `value` in pixels (not relative to the font size).

### `set_face_index(cache_index: int, face_index: int)`

Sets an active face index in the TrueType / OpenType collection.

### `set_glyph_advance(cache_index: int, size: int, glyph: int, advance: Vector2)`

Sets glyph advance (offset of the next glyph).
				**Note:** Advance for glyphs outlines is the same as the base glyph advance and is not saved.

### `set_glyph_offset(cache_index: int, size: Vector2i, glyph: int, offset: Vector2)`

Sets glyph offset from the baseline.

### `set_glyph_size(cache_index: int, size: Vector2i, glyph: int, gl_size: Vector2)`

Sets glyph size.

### `set_glyph_texture_idx(cache_index: int, size: Vector2i, glyph: int, texture_idx: int)`

Sets index of the cache texture containing the glyph.

### `set_glyph_uv_rect(cache_index: int, size: Vector2i, glyph: int, uv_rect: Rect2)`

Sets rectangle in the cache texture containing the glyph.

### `set_kerning(cache_index: int, size: int, glyph_pair: Vector2i, kerning: Vector2)`

Sets kerning for the pair of glyphs.

### `set_language_support_override(language: String, supported: bool)`

Adds override for `Font.is_language_supported`.

### `set_script_support_override(script: String, supported: bool)`

Adds override for `Font.is_script_supported`.

### `set_texture_image(cache_index: int, size: Vector2i, texture_index: int, image: Image)`

Sets font cache texture image.

### `set_texture_offsets(cache_index: int, size: Vector2i, texture_index: int, offset: PackedInt32Array)`

Sets array containing glyph packing data.

### `set_transform(cache_index: int, transform: Transform2D)`

Sets 2D transform, applied to the font outlines, can be used for slanting, flipping, and rotating glyphs.

### `set_variation_coordinates(cache_index: int, variation_coordinates: Dictionary)`

Sets variation coordinates for the specified font cache entry. See `Font.get_supported_variation_list` for more info.

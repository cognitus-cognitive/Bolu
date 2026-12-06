# FontVariation

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Font](class_font.md)

**A variation of a font with additional settings.**

## Description

Provides OpenType variations, simulated bold / slant, and additional font settings like OpenType features and extra spacing.
		To use simulated bold font variant:
		

```gdscript
var fv = FontVariation.new()
		fv.base_font = load("res://BarlowCondensed-Regular.ttf")
		fv.variation_embolden = 1.2
		$Label.add_theme_font_override("font", fv)
		$Label.add_theme_font_size_override("font_size", 64)
```

		
```csharp
var fv = new FontVariation();
		fv.SetBaseFont(ResourceLoader.Load<FontFile>("res://BarlowCondensed-Regular.ttf"));
		fv.SetVariationEmbolden(1.2);
		GetNode("Label").AddThemeFontOverride("font", fv);
		GetNode("Label").AddThemeFontSizeOverride("font_size", 64);
```

		To set the coordinate of multiple variation axes:
		
var fv = FontVariation.new();
		var ts = TextServerManager.get_primary_interface()
		fv.base_font = load("res://BarlowCondensed-Regular.ttf")
		fv.variation_opentype = { ts.name_to_tag("wght"): 900, ts.name_to_tag("custom_hght"): 900 }

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Font](class_font.md) | `base_font` | `—` |
| [float](class_float.md) | `baseline_offset` | `0.0` |
| [Dictionary](class_dictionary.md) | `opentype_features` | `{}` |
| [PackedColorArray](class_packedcolorarray.md) | `palette_custom_colors` | `PackedColorArray()` |
| [int](class_int.md) | `palette_index` | `0` |
| [int](class_int.md) | `spacing_bottom` | `0` |
| [int](class_int.md) | `spacing_glyph` | `0` |
| [int](class_int.md) | `spacing_space` | `0` |
| [int](class_int.md) | `spacing_top` | `0` |
| [float](class_float.md) | `variation_embolden` | `0.0` |
| [int](class_int.md) | `variation_face_index` | `0` |
| [Dictionary](class_dictionary.md) | `variation_opentype` | `{}` |
| [Transform2D](class_transform2d.md) | `variation_transform` | `Transform2D(1, 0, 0, 1, 0, 0)` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `set_spacing(spacing: int, value: int)` |

## Property Descriptions

### `base_font` (`Font`)

Base font used to create a variation. If not set, default [Theme](class_theme.md) font is used.

### `baseline_offset` (`float`)

Extra baseline offset (as a fraction of font height).

### `opentype_features` (`Dictionary`)

A set of OpenType feature tags. More info: [OpenType feature tags](https://docs.microsoft.com/en-us/typography/opentype/spec/featuretags).

### `palette_custom_colors` (`PackedColorArray`)

An array of colors to override predefined palette. Use `Color(0, 0, 0, 0)`, to keep predefined palette color at specific position.

### `palette_index` (`int`)

A palette index.

### `spacing_bottom` (`int`)

Extra spacing at the bottom of the line in pixels.

### `spacing_glyph` (`int`)

Extra spacing between graphical glyphs.

### `spacing_space` (`int`)

Extra width of the space glyphs.

### `spacing_top` (`int`)

Extra spacing at the top of the line in pixels.

### `variation_embolden` (`float`)

If is not equal to zero, emboldens the font outlines. Negative values reduce the outline thickness.
			**Note:** Emboldened fonts might have self-intersecting outlines, which will prevent MSDF fonts and [TextMesh](class_textmesh.md) from working correctly.

### `variation_face_index` (`int`)

Active face index in the TrueType / OpenType collection file.

### `variation_opentype` (`Dictionary`)

Font OpenType variation coordinates. More info: [OpenType variation tags](https://docs.microsoft.com/en-us/typography/opentype/spec/dvaraxisreg).
			**Note:** This [Dictionary](class_dictionary.md) uses OpenType tags as keys. Variation axes can be identified both by tags ([int](class_int.md), e.g. `0x77678674`) and names ([String](class_string.md), e.g. `wght`). Some axes might be accessible by multiple names. For example, `wght` refers to the same axis as `weight`. Tags on the other hand are unique. To convert between names and tags, use `TextServer.name_to_tag` and `TextServer.tag_to_name`.
			**Note:** To get available variation axes of a font, use `Font.get_supported_variation_list`.

### `variation_transform` (`Transform2D`)

2D transform, applied to the font outlines, can be used for slanting, flipping and rotating glyphs.
			For example, to simulate italic typeface by slanting, apply the following transform `Transform2D(1.0, slant, 0.0, 1.0, 0.0, 0.0)`.

## Method Descriptions

### `set_spacing(spacing: int, value: int)`

Sets the spacing for `spacing` to `value` in pixels (not relative to the font size).

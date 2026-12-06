# ResourceImporterImageFont

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [ResourceImporter](class_resourceimporter.md)

**Imports a bitmap font where all glyphs have the same width and height.**

## Description

This image-based workflow can be easier to use than [ResourceImporterBMFont](class_resourceimporterbmfont.md), but it requires all glyphs to have the same width and height, glyph advances and drawing offsets can be customized. This makes [ResourceImporterImageFont](class_resourceimporterimagefont.md) most suited to fixed-width fonts.
		See also [ResourceImporterDynamicFont](class_resourceimporterdynamicfont.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `ascent` | `0` |
| [Rect2i](class_rect2i.md) | `character_margin` | `Rect2i(0, 0, 0, 0)` |
| [PackedStringArray](class_packedstringarray.md) | `character_ranges` | `PackedStringArray()` |
| [int](class_int.md) | `columns` | `1` |
| [bool](class_bool.md) | `compress` | `true` |
| [int](class_int.md) | `descent` | `0` |
| [Array](class_array.md) | `fallbacks` | `[]` |
| [Rect2i](class_rect2i.md) | `image_margin` | `Rect2i(0, 0, 0, 0)` |
| [PackedStringArray](class_packedstringarray.md) | `kerning_pairs` | `PackedStringArray()` |
| [int](class_int.md) | `rows` | `1` |
| [int](class_int.md) | `scaling_mode` | `2` |

## Property Descriptions

### `ascent` (`int`)

Font ascent (number of pixels above the baseline). If set to `0`, half of the character height is used.

### `character_margin` (`Rect2i`)

Margin applied around every imported glyph. If your font image contains guides (in the form of lines between glyphs) or if spacing between characters appears incorrect, try adjusting `character_margin`.

### `character_ranges` (`PackedStringArray`)

The character ranges to import from the font image. This is an array that maps each position on the image (in tile coordinates, not pixels). The font atlas is traversed from left to right and top to bottom. Characters can be specified with decimal numbers (126), hexadecimal numbers (`0x007e` or `U+007e`), or between single quotes (`'~'`). Ranges can be specified with a hyphen between characters.
			For example, `0-127` represents the full ASCII range. It can also be written as `0x0000-0x007f` (or `U+0000-U+007f`). As another example, `' '-'~'` is equivalent to `32-126` and represents the range of printable (visible) ASCII characters.
			For any range, the character advance and offset can be customized by appending three space-separated integer values (additional advance, x offset, y offset) to the end. For example `'a'-'b' 4 5 2` sets the advance to `char_width + 4` and offset to `Vector2(5, 2)` for both `a` and `b` characters.
			**Note:** The overall number of characters must not exceed the number of `columns` multiplied by `rows`. Otherwise, the font will fail to import.

### `columns` (`int`)

Number of columns in the font image. See also `rows`.

### `compress` (`bool`)

If `true`, uses lossless compression for the resulting font.

### `descent` (`int`)

Font descent (number of pixels below the baseline). If set to `0`, half of the character height is used.

### `fallbacks` (`Array`)

List of font fallbacks to use if a glyph isn't found in this bitmap font. Fonts at the beginning of the array are attempted first.

### `image_margin` (`Rect2i`)

Margin to cut on the sides of the entire image. This can be used to cut parts of the image that contain attribution information or similar.

### `kerning_pairs` (`PackedStringArray`)

Kerning pairs for the font. Kerning pair adjust the spacing between two characters.
			Each string consist of three space separated values: "from" string, "to" string and integer offset. Each combination form the two string for a kerning pair, e.g, `ab cd -3` will create kerning pairs `ac`, `ad`, `bc`, and `bd` with offset `-3`. `\uXXXX` escape sequences can be used to add Unicode characters.

### `rows` (`int`)

Number of rows in the font image. See also `columns`.

### `scaling_mode` (`int`)

Font scaling mode.

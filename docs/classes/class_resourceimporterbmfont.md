# ResourceImporterBMFont

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [ResourceImporter](class_resourceimporter.md)

**Imports a bitmap font in the BMFont (`.fnt`) format.**

## Description

The BMFont format is a format created by the `BMFont`(https://www.angelcode.com/products/bmfont/) program. Many BMFont-compatible programs also exist, like `BMGlyph`(https://www.bmglyph.com/).
		Compared to [ResourceImporterImageFont](class_resourceimporterimagefont.md), [ResourceImporterBMFont](class_resourceimporterbmfont.md) supports bitmap fonts with varying glyph widths/heights.
		See also [ResourceImporterDynamicFont](class_resourceimporterdynamicfont.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `compress` | `true` |
| [Array](class_array.md) | `fallbacks` | `[]` |
| [int](class_int.md) | `scaling_mode` | `2` |

## Property Descriptions

### `compress` (`bool`)

If `true`, uses lossless compression for the resulting font.

### `fallbacks` (`Array`)

List of font fallbacks to use if a glyph isn't found in this bitmap font. Fonts at the beginning of the array are attempted first.

### `scaling_mode` (`int`)

Font scaling mode.

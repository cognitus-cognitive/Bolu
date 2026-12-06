# ResourceImporterBitMap

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [ResourceImporter](class_resourceimporter.md)

**Imports a [BitMap](class_bitmap.md) resource (2D array of boolean values).**

## Description

[BitMap](class_bitmap.md) resources are typically used as click masks in [TextureButton](class_texturebutton.md) and [TouchScreenButton](class_touchscreenbutton.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `create_from` | `0` |
| [float](class_float.md) | `threshold` | `0.5` |

## Property Descriptions

### `create_from` (`int`)

The data source to use for generating the bitmap.
			**Black & White:** Pixels whose HSV value is greater than the `threshold` will be considered as "enabled" (bit is `true`). If the pixel is lower than or equal to the threshold, it will be considered as "disabled" (bit is `false`).
			**Alpha:** Pixels whose alpha value is greater than the `threshold` will be considered as "enabled" (bit is `true`). If the pixel is lower than or equal to the threshold, it will be considered as "disabled" (bit is `false`).

### `threshold` (`float`)

The threshold to use to determine which bits should be considered enabled or disabled. See also `create_from`.

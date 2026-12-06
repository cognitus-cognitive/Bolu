# ResourceImporterSVG

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [ResourceImporter](class_resourceimporter.md)

**Imports an SVG file as an automatically scalable texture for use in UI elements and 2D rendering.**

## Description

This importer imports [DPITexture](class_dpitexture.md) resources. See also [ResourceImporterTexture](class_resourceimportertexture.md) and [ResourceImporterImage](class_resourceimporterimage.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `base_scale` | `1.0` |
| [Dictionary](class_dictionary.md) | `color_map` | `{}` |
| [bool](class_bool.md) | `compress` | `true` |
| [bool](class_bool.md) | `fix_alpha_border` | `false` |
| [bool](class_bool.md) | `premult_alpha` | `false` |
| [float](class_float.md) | `saturation` | `1.0` |

## Property Descriptions

### `base_scale` (`float`)

Texture scale. `1.0` is the original SVG size. Higher values result in a larger image.

### `color_map` (`Dictionary`)

If set, remaps texture colors according to [Color](class_color.md)-[Color](class_color.md) map.

### `compress` (`bool`)

If `true`, uses lossless compression for the SVG source.

### `fix_alpha_border` (`bool`)

If `true`, puts pixels of the same surrounding color in transition from transparent to opaque areas. For textures displayed with bilinear filtering, this helps to reduce the outline effect when exporting images from an image editor.

### `premult_alpha` (`bool`)

An alternative to fixing darkened borders with `fix_alpha_border` is to use premultiplied alpha. By enabling this option, the texture will be converted to this format. A premultiplied alpha texture requires specific materials to be displayed correctly:
			- In 2D, a [CanvasItemMaterial](class_canvasitemmaterial.md) will need to be created and configured to use the `CanvasItemMaterial.BLEND_MODE_PREMULT_ALPHA` blend mode on [CanvasItem](class_canvasitem.md)s that use this texture. In custom `canvas_item` shaders, `render_mode blend_premul_alpha;` should be used.
			- In 3D, a [BaseMaterial3D](class_basematerial3d.md) will need to be created and configured to use the `BaseMaterial3D.BLEND_MODE_PREMULT_ALPHA` blend mode on materials that use this texture. In custom `spatial` shaders, `render_mode blend_premul_alpha;` should be used.

### `saturation` (`float`)

Overrides texture saturation.

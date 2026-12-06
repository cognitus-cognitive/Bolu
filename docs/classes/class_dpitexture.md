# DPITexture

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture2D](class_texture2d.md)

**An automatically scalable [Texture2D](class_texture2d.md) based on an SVG image.**

## Description

An automatically scalable [Texture2D](class_texture2d.md) based on an SVG image. [DPITexture](class_dpitexture.md)s are used to automatically re-rasterize icons and other texture based UI theme elements to match viewport scale and font oversampling. See also `ProjectSettings.display/window/stretch/mode` ("canvas_items" mode) and `Viewport.oversampling_override`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `base_scale` | `1.0` |
| [Dictionary](class_dictionary.md) | `color_map` | `{}` |
| [bool](class_bool.md) | `fix_alpha_border` | `false` |
| [bool](class_bool.md) | `premult_alpha` | `false` |
| [bool](class_bool.md) | `resource_local_to_scene` | `false` |
| [float](class_float.md) | `saturation` | `1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [DPITexture](class_dpitexture.md) | `create_from_string(source: String, scale: float = 1.0, saturation: float = 1.0, color_map: Dictionary = {}) static` |
| [RID](class_rid.md) | `get_scaled_rid() const` |
| [String](class_string.md) | `get_source() const` |
| `void` | `set_size_override(size: Vector2i)` |
| `void` | `set_source(source: String)` |

## Property Descriptions

### `base_scale` (`float`)

Texture scale. `1.0` is the original SVG size. Higher values result in a larger image.

### `color_map` (`Dictionary`)

If set, remaps texture colors according to [Color](class_color.md)-[Color](class_color.md) map.

### `fix_alpha_border` (`bool`)

If `true`, puts pixels of the same surrounding color in transition from transparent to opaque areas. For textures displayed with bilinear filtering, this helps to reduce the outline effect when exporting images from an image editor.

### `premult_alpha` (`bool`)

An alternative to fixing darkened borders with `fix_alpha_border` is to use premultiplied alpha. By enabling this option, the texture will be converted to this format. A premultiplied alpha texture requires specific materials to be displayed correctly:
			- In 2D, a [CanvasItemMaterial](class_canvasitemmaterial.md) will need to be created and configured to use the `CanvasItemMaterial.BLEND_MODE_PREMULT_ALPHA` blend mode on [CanvasItem](class_canvasitem.md)s that use this texture. In custom `canvas_item` shaders, `render_mode blend_premul_alpha;` should be used.
			- In 3D, a [BaseMaterial3D](class_basematerial3d.md) will need to be created and configured to use the `BaseMaterial3D.BLEND_MODE_PREMULT_ALPHA` blend mode on materials that use this texture. In custom `spatial` shaders, `render_mode blend_premul_alpha;` should be used.

### `saturation` (`float`)

Overrides texture saturation.

## Method Descriptions

### `create_from_string(source: String, scale: float = 1.0, saturation: float = 1.0, color_map: Dictionary = {}) static`

Creates a new [DPITexture](class_dpitexture.md) and initializes it by allocating and setting the SVG data to `source`.

### `get_scaled_rid() const`

Returns the [RID](class_rid.md) of the texture rasterized to match the oversampling of the currently drawn canvas item.

### `get_source() const`

Returns this SVG texture's source code.

### `set_size_override(size: Vector2i)`

Resizes the texture to the specified dimensions.

### `set_source(source: String)`

Sets this SVG texture's source code.

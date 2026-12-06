# CanvasTexture

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture2D](class_texture2d.md)

**Texture with optional normal and specular maps for use in 2D rendering.**

## Description

[CanvasTexture](class_canvastexture.md) is an alternative to [ImageTexture](class_imagetexture.md) for 2D rendering. It allows using normal maps and specular maps in any node that inherits from [CanvasItem](class_canvasitem.md). [CanvasTexture](class_canvastexture.md) also allows overriding the texture's filter and repeat mode independently of the node's properties (or the project settings).
		**Note:** [CanvasTexture](class_canvastexture.md) cannot be used in 3D. It will not display correctly when applied to any [VisualInstance3D](class_visualinstance3d.md), such as [Sprite3D](class_sprite3d.md) or [Decal](class_decal.md). For physically-based materials in 3D, use [BaseMaterial3D](class_basematerial3d.md) instead.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Texture2D](class_texture2d.md) | `diffuse_texture` | `—` |
| [Texture2D](class_texture2d.md) | `normal_texture` | `—` |
| [bool](class_bool.md) | `resource_local_to_scene` | `false` |
| [Color](class_color.md) | `specular_color` | `Color(1, 1, 1, 1)` |
| [float](class_float.md) | `specular_shininess` | `1.0` |
| [Texture2D](class_texture2d.md) | `specular_texture` | `—` |
| [int](class_int.md) | `texture_filter` | `0` |
| [int](class_int.md) | `texture_repeat` | `0` |

## Property Descriptions

### `diffuse_texture` (`Texture2D`)

The diffuse (color) texture to use. This is the main texture you want to set in most cases.

### `normal_texture` (`Texture2D`)

The normal map texture to use. Only has a visible effect if [Light2D](class_light2d.md)s are affecting this [CanvasTexture](class_canvastexture.md).
			**Note:** Bolu expects the normal map to use X+, Y+, and Z+ coordinates. See [this page](http://wiki.polycount.com/wiki/Normal_Map_Technical_Details#Common_Swizzle_Coordinates) for a comparison of normal map coordinates expected by popular engines.

### `specular_color` (`Color`)

The multiplier for specular reflection colors. The [Light2D](class_light2d.md)'s color is also taken into account when determining the reflection color. Only has a visible effect if [Light2D](class_light2d.md)s are affecting this [CanvasTexture](class_canvastexture.md).

### `specular_shininess` (`float`)

The specular exponent for [Light2D](class_light2d.md) specular reflections. Higher values result in a more glossy/"wet" look, with reflections becoming more localized and less visible overall. The default value of `1.0` disables specular reflections entirely. Only has a visible effect if [Light2D](class_light2d.md)s are affecting this [CanvasTexture](class_canvastexture.md).

### `specular_texture` (`Texture2D`)

The specular map to use for [Light2D](class_light2d.md) specular reflections. This should be a grayscale or colored texture, with brighter areas resulting in a higher `specular_shininess` value. Using a colored `specular_texture` allows controlling specular shininess on a per-channel basis. Only has a visible effect if [Light2D](class_light2d.md)s are affecting this [CanvasTexture](class_canvastexture.md).

### `texture_filter` (`int`)

The texture filtering mode to use when drawing this [CanvasTexture](class_canvastexture.md).

### `texture_repeat` (`int`)

The texture repeat mode to use when drawing this [CanvasTexture](class_canvastexture.md).

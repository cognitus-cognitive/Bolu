# CurveTexture

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture2D](class_texture2d.md)

**A 1D texture where pixel brightness corresponds to points on a curve.**

## Description

A 1D texture where pixel brightness corresponds to points on a unit [Curve](class_curve.md) resource, either in grayscale or in red. This visual representation simplifies the task of saving curves as image files.
		If you need to store up to 3 curves within a single texture, use [CurveXYZTexture](class_curvexyztexture.md) instead. See also [GradientTexture1D](class_gradienttexture1d.md) and [GradientTexture2D](class_gradienttexture2d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Curve](class_curve.md) | `curve` | `—` |
| [bool](class_bool.md) | `resource_local_to_scene` | `false` |
| [int](class_int.md) | `texture_mode` | `0` |
| [int](class_int.md) | `width` | `256` |

## Enumerations & Constants

- [TextureMode] `TEXTURE_MODE_RGB = 0` — Store the curve equally across the red, green and blue channels. This uses more video memory, but is more compatible with shaders that only read the green and blue values.
- [TextureMode] `TEXTURE_MODE_RED = 1` — Store the curve only in the red channel. This saves video memory, but some custom shaders may not be able to work with this.

## Property Descriptions

### `curve` (`Curve`)

The [Curve](class_curve.md) that is rendered onto the texture. Should be a unit [Curve](class_curve.md).

### `texture_mode` (`int`)

The format the texture should be generated with. When passing a CurveTexture as an input to a [Shader](class_shader.md), this may need to be adjusted.

### `width` (`int`)

The width of the texture (in pixels). Higher values make it possible to represent high-frequency data better (such as sudden direction changes), at the cost of increased generation time and memory usage.

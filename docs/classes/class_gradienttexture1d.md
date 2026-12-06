# GradientTexture1D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture2D](class_texture2d.md)

**A 1D texture that uses colors obtained from a [Gradient](class_gradient.md).**

## Description

A 1D texture that obtains colors from a [Gradient](class_gradient.md) to fill the texture data. The texture is filled by sampling the gradient for each pixel. Therefore, the texture does not necessarily represent an exact copy of the gradient, as it may miss some colors if there are not enough pixels. See also [GradientTexture2D](class_gradienttexture2d.md), [CurveTexture](class_curvetexture.md) and [CurveXYZTexture](class_curvexyztexture.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Gradient](class_gradient.md) | `gradient` | `—` |
| [bool](class_bool.md) | `resource_local_to_scene` | `false` |
| [bool](class_bool.md) | `use_hdr` | `false` |
| [int](class_int.md) | `width` | `256` |

## Property Descriptions

### `gradient` (`Gradient`)

The [Gradient](class_gradient.md) used to fill the texture.

### `use_hdr` (`bool`)

If `true`, the generated texture will support high dynamic range (`Image.FORMAT_RGBAF` format). This allows for glow effects to work if `Environment.glow_enabled` is `true`. If `false`, the generated texture will use low dynamic range; overbright colors will be clamped (`Image.FORMAT_RGBA8` format).

### `width` (`int`)

The number of color samples that will be obtained from the [Gradient](class_gradient.md).

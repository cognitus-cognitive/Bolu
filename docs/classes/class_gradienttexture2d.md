# GradientTexture2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture2D](class_texture2d.md)

**A 2D texture that creates a pattern with colors obtained from a [Gradient](class_gradient.md).**

## Description

A 2D texture that obtains colors from a [Gradient](class_gradient.md) to fill the texture data. This texture is able to transform a color transition into different patterns such as a linear or a radial gradient. The texture is filled by interpolating colors starting from `fill_from` to `fill_to` offsets by default, but the gradient fill can be repeated to cover the entire texture.
		The gradient is sampled individually for each pixel so it does not necessarily represent an exact copy of the gradient (see `width` and `height`). See also [GradientTexture1D](class_gradienttexture1d.md), [CurveTexture](class_curvetexture.md) and [CurveXYZTexture](class_curvexyztexture.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `fill` | `0` |
| [Vector2](class_vector2.md) | `fill_from` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `fill_to` | `Vector2(1, 0)` |
| [Gradient](class_gradient.md) | `gradient` | `—` |
| [int](class_int.md) | `height` | `64` |
| [int](class_int.md) | `repeat` | `0` |
| [bool](class_bool.md) | `resource_local_to_scene` | `false` |
| [bool](class_bool.md) | `use_hdr` | `false` |
| [int](class_int.md) | `width` | `64` |

## Enumerations & Constants

- [Fill] `FILL_LINEAR = 0` — The colors are linearly interpolated in a straight line.
- [Fill] `FILL_RADIAL = 1` — The colors are linearly interpolated in a circular pattern.
- [Fill] `FILL_SQUARE = 2` — The colors are linearly interpolated in a square pattern.
- [Fill] `FILL_CONIC = 3` — The colors are linearly interpolated in a cone pattern.
- [Repeat] `REPEAT_NONE = 0` — The gradient fill is restricted to the range defined by `fill_from` to `fill_to` offsets.
- [Repeat] `REPEAT = 1` — The texture is filled starting from `fill_from` to `fill_to` offsets, repeating the same pattern in both directions.
- [Repeat] `REPEAT_MIRROR = 2` — The texture is filled starting from `fill_from` to `fill_to` offsets, mirroring the pattern in both directions.

## Property Descriptions

### `fill` (`int`)

The gradient's fill type.

### `fill_from` (`Vector2`)

The initial offset used to fill the texture specified in UV coordinates.

### `fill_to` (`Vector2`)

The final offset used to fill the texture specified in UV coordinates.

### `gradient` (`Gradient`)

The [Gradient](class_gradient.md) used to fill the texture.

### `height` (`int`)

The number of vertical color samples that will be obtained from the [Gradient](class_gradient.md), which also represents the texture's height.

### `repeat` (`int`)

The gradient's repeat type.

### `use_hdr` (`bool`)

If `true`, the generated texture will support high dynamic range (`Image.FORMAT_RGBAF` format). This allows for glow effects to work if `Environment.glow_enabled` is `true`. If `false`, the generated texture will use low dynamic range; overbright colors will be clamped (`Image.FORMAT_RGBA8` format).

### `width` (`int`)

The number of horizontal color samples that will be obtained from the [Gradient](class_gradient.md), which also represents the texture's width.

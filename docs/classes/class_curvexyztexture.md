# CurveXYZTexture

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture2D](class_texture2d.md)

**A 1D texture where the red, green, and blue color channels correspond to points on 3 curves.**

## Description

A 1D texture where the red, green, and blue color channels correspond to points on 3 unit [Curve](class_curve.md) resources. Compared to using separate [CurveTexture](class_curvetexture.md)s, this further simplifies the task of saving curves as image files.
		If you only need to store one curve within a single texture, use [CurveTexture](class_curvetexture.md) instead. See also [GradientTexture1D](class_gradienttexture1d.md) and [GradientTexture2D](class_gradienttexture2d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Curve](class_curve.md) | `curve_x` | `—` |
| [Curve](class_curve.md) | `curve_y` | `—` |
| [Curve](class_curve.md) | `curve_z` | `—` |
| [bool](class_bool.md) | `resource_local_to_scene` | `false` |
| [int](class_int.md) | `width` | `256` |

## Property Descriptions

### `curve_x` (`Curve`)

The [Curve](class_curve.md) that is rendered onto the texture's red channel. Should be a unit [Curve](class_curve.md).

### `curve_y` (`Curve`)

The [Curve](class_curve.md) that is rendered onto the texture's green channel. Should be a unit [Curve](class_curve.md).

### `curve_z` (`Curve`)

The [Curve](class_curve.md) that is rendered onto the texture's blue channel. Should be a unit [Curve](class_curve.md).

### `width` (`int`)

The width of the texture (in pixels). Higher values make it possible to represent high-frequency data better (such as sudden direction changes), at the cost of increased generation time and memory usage.

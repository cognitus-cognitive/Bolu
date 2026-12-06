# PointLight2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Light2D](class_light2d.md)

**Positional 2D light source.**

## Description

Casts light in a 2D environment. This light's shape is defined by a (usually grayscale) texture.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `height` | `0.0` |
| [Vector2](class_vector2.md) | `offset` | `Vector2(0, 0)` |
| [Texture2D](class_texture2d.md) | `texture` | `—` |
| [float](class_float.md) | `texture_scale` | `1.0` |

## Property Descriptions

### `height` (`float`)

The height of the light. Used with 2D normal mapping. The units are in pixels, e.g. if the height is 100, then it will illuminate an object 100 pixels away at a 45° angle to the plane.

### `offset` (`Vector2`)

The offset of the light's `texture`.

### `texture` (`Texture2D`)

[Texture2D](class_texture2d.md) used for the light's appearance.

### `texture_scale` (`float`)

The `texture`'s scale factor.

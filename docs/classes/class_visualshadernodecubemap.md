# VisualShaderNodeCubemap

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNode](class_visualshadernode.md)

**A [Cubemap](class_cubemap.md) sampling node to be used within the visual shader graph.**

## Description

Translated to `texture(cubemap, vec3)` in the shader language. Returns a color vector and alpha channel as scalar.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [TextureLayered](class_texturelayered.md) | `cube_map` | `—` |
| [int](class_int.md) | `source` | `0` |
| [int](class_int.md) | `texture_type` | `0` |

## Enumerations & Constants

- [Source] `SOURCE_TEXTURE = 0` — Use the [Cubemap](class_cubemap.md) set via `cube_map`. If this is set to `source`, the `samplerCube` port is ignored.
- [Source] `SOURCE_PORT = 1` — Use the [Cubemap](class_cubemap.md) sampler reference passed via the `samplerCube` port. If this is set to `source`, the `cube_map` texture is ignored.
- [Source] `SOURCE_MAX = 2` — Represents the size of the `Source` enum.
- [TextureType] `TYPE_DATA = 0` — No hints are added to the uniform declaration.
- [TextureType] `TYPE_COLOR = 1` — Adds `source_color` as hint to the uniform declaration for proper conversion from nonlinear sRGB encoding to linear encoding.
- [TextureType] `TYPE_NORMAL_MAP = 2` — Adds `hint_normal` as hint to the uniform declaration, which internally converts the texture for proper usage as normal map.
- [TextureType] `TYPE_MAX = 3` — Represents the size of the `TextureType` enum.

## Property Descriptions

### `cube_map` (`TextureLayered`)

The [Cubemap](class_cubemap.md) texture to sample when using `SOURCE_TEXTURE` as `source`.

### `source` (`int`)

Defines which source should be used for the sampling.

### `texture_type` (`int`)

Defines the type of data provided by the source texture.

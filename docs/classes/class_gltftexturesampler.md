# GLTFTextureSampler

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Represents a glTF texture sampler**

## Description

Represents a texture sampler as defined by the base glTF spec. Texture samplers in glTF specify how to sample data from the texture's base image, when rendering the texture on an object.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `mag_filter` | `9729` |
| [int](class_int.md) | `min_filter` | `9987` |
| [int](class_int.md) | `wrap_s` | `10497` |
| [int](class_int.md) | `wrap_t` | `10497` |

## Property Descriptions

### `mag_filter` (`int`)

Texture's magnification filter, used when texture appears larger on screen than the source image.

### `min_filter` (`int`)

Texture's minification filter, used when the texture appears smaller on screen than the source image.

### `wrap_s` (`int`)

Wrapping mode to use for S-axis (horizontal) texture coordinates.

### `wrap_t` (`int`)

Wrapping mode to use for T-axis (vertical) texture coordinates.

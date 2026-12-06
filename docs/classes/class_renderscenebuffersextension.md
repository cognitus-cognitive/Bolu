# RenderSceneBuffersExtension

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RenderSceneBuffers](class_renderscenebuffers.md)

**This class allows for a RenderSceneBuffer implementation to be made in GDExtension.**

## Description

This class allows for a RenderSceneBuffer implementation to be made in GDExtension.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_configure(config: RenderSceneBuffersConfiguration) virtual` |
| `void` | `_set_anisotropic_filtering_level(anisotropic_filtering_level: int) virtual` |
| `void` | `_set_fsr_sharpness(fsr_sharpness: float) virtual` |
| `void` | `_set_texture_mipmap_bias(texture_mipmap_bias: float) virtual` |
| `void` | `_set_use_debanding(use_debanding: bool) virtual` |

## Method Descriptions

### `_configure(config: RenderSceneBuffersConfiguration) virtual`

Implement this in GDExtension to handle the (re)sizing of a viewport.

### `_set_anisotropic_filtering_level(anisotropic_filtering_level: int) virtual`

Implement this in GDExtension to change the anisotropic filtering level.

### `_set_fsr_sharpness(fsr_sharpness: float) virtual`

Implement this in GDExtension to record a new FSR sharpness value.

### `_set_texture_mipmap_bias(texture_mipmap_bias: float) virtual`

Implement this in GDExtension to change the texture mipmap bias.

### `_set_use_debanding(use_debanding: bool) virtual`

Implement this in GDExtension to react to the debanding flag changing.

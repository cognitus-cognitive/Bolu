# RenderSceneBuffersConfiguration

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Configuration object used to setup a [RenderSceneBuffers](class_renderscenebuffers.md) object.**

## Description

This configuration object is created and populated by the render engine on a viewport change and used to (re)configure a [RenderSceneBuffers](class_renderscenebuffers.md) object.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `anisotropic_filtering_level` | `2` |
| [float](class_float.md) | `fsr_sharpness` | `0.0` |
| [Vector2i](class_vector2i.md) | `internal_size` | `Vector2i(0, 0)` |
| [int](class_int.md) | `msaa_3d` | `0` |
| [RID](class_rid.md) | `render_target` | `RID()` |
| [int](class_int.md) | `scaling_3d_mode` | `255` |
| [int](class_int.md) | `screen_space_aa` | `0` |
| [Vector2i](class_vector2i.md) | `target_size` | `Vector2i(0, 0)` |
| [float](class_float.md) | `texture_mipmap_bias` | `0.0` |
| [int](class_int.md) | `view_count` | `1` |

## Property Descriptions

### `anisotropic_filtering_level` (`int`)

Level of the anisotropic filter.

### `fsr_sharpness` (`float`)

FSR Sharpness applicable if FSR upscaling is used.

### `internal_size` (`Vector2i`)

The size of the 3D render buffer used for rendering.

### `msaa_3d` (`int`)

The MSAA mode we're using for 3D rendering.

### `render_target` (`RID`)

The render target associated with these buffer.

### `scaling_3d_mode` (`int`)

The requested scaling mode with which we upscale/downscale if `internal_size` and `target_size` are not equal.

### `screen_space_aa` (`int`)

The requested screen space AA applied in post processing.

### `target_size` (`Vector2i`)

The target (upscale) size if scaling is used.

### `texture_mipmap_bias` (`float`)

Bias applied to mipmaps.
			**Note:** This property is only supported in the Forward+ and Mobile renderers, not Compatibility. In Compatibility, this property is always treated as if it was set to `0.0`.

### `view_count` (`int`)

The number of views we're rendering.

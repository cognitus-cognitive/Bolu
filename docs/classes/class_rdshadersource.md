# RDShaderSource

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Shader source code (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

Shader source code in text form.
		See also [RDShaderFile](class_rdshaderfile.md). [RDShaderSource](class_rdshadersource.md) is only meant to be used with the [RenderingDevice](class_renderingdevice.md) API. It should not be confused with Bolu's own [Shader](class_shader.md) resource, which is what Bolu's various nodes use for high-level shader programming.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `language` | `0` |
| [String](class_string.md) | `source_any_hit` | `""` |
| [String](class_string.md) | `source_closest_hit` | `""` |
| [String](class_string.md) | `source_compute` | `""` |
| [String](class_string.md) | `source_fragment` | `""` |
| [String](class_string.md) | `source_intersection` | `""` |
| [String](class_string.md) | `source_miss` | `""` |
| [String](class_string.md) | `source_raygen` | `""` |
| [String](class_string.md) | `source_tesselation_control` | `""` |
| [String](class_string.md) | `source_tesselation_evaluation` | `""` |
| [String](class_string.md) | `source_vertex` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [String](class_string.md) | `get_stage_source(stage: int) const` |
| `void` | `set_stage_source(stage: int, source: String)` |

## Property Descriptions

### `language` (`int`)

The language the shader is written in.

### `source_any_hit` (`String`)

Source code for the shader's any hit stage.

### `source_closest_hit` (`String`)

Source code for the shader's closest hit stage.

### `source_compute` (`String`)

Source code for the shader's compute stage.

### `source_fragment` (`String`)

Source code for the shader's fragment stage.

### `source_intersection` (`String`)

Source code for the shader's intersection stage.

### `source_miss` (`String`)

Source code for the shader's miss stage.

### `source_raygen` (`String`)

Source code for the shader's ray generation stage.

### `source_tesselation_control` (`String`)

Source code for the shader's tessellation control stage.

### `source_tesselation_evaluation` (`String`)

Source code for the shader's tessellation evaluation stage.

### `source_vertex` (`String`)

Source code for the shader's vertex stage.

## Method Descriptions

### `get_stage_source(stage: int) const`

Returns source code for the specified shader `stage`. Equivalent to getting one of `source_compute`, `source_fragment`, `source_tesselation_control`, `source_tesselation_evaluation` or `source_vertex`.

### `set_stage_source(stage: int, source: String)`

Sets `source` code for the specified shader `stage`. Equivalent to setting one of `source_compute`, `source_fragment`, `source_tesselation_control`, `source_tesselation_evaluation` or `source_vertex`.
				**Note:** If you set the compute shader source code using this method directly, remember to remove the Bolu-specific hint `#`compute``.

# RDPipelineMultisampleState

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Pipeline multisample state (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

[RDPipelineMultisampleState](class_rdpipelinemultisamplestate.md) is used to control how multisample or supersample antialiasing is being performed when rendering using [RenderingDevice](class_renderingdevice.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `enable_alpha_to_coverage` | `false` |
| [bool](class_bool.md) | `enable_alpha_to_one` | `false` |
| [bool](class_bool.md) | `enable_sample_shading` | `false` |
| [float](class_float.md) | `min_sample_shading` | `0.0` |
| [int](class_int.md) | `sample_count` | `0` |
| `int[]` | `sample_masks` | `[]` |

## Property Descriptions

### `enable_alpha_to_coverage` (`bool`)

If `true`, alpha to coverage is enabled. This generates a temporary coverage value based on the alpha component of the fragment's first color output. This allows alpha transparency to make use of multisample antialiasing.

### `enable_alpha_to_one` (`bool`)

If `true`, alpha is forced to either `0.0` or `1.0`. This allows hardening the edges of antialiased alpha transparencies. Only relevant if `enable_alpha_to_coverage` is `true`.

### `enable_sample_shading` (`bool`)

If `true`, enables per-sample shading which replaces MSAA by SSAA. This provides higher quality antialiasing that works with transparent (alpha scissor) edges. This has a very high performance cost. See also `min_sample_shading`. See the [per-sample shading Vulkan documentation](https://registry.khronos.org/vulkan/specs/1.3-extensions/html/vkspec.html#primsrast-sampleshading) for more details.

### `min_sample_shading` (`float`)

The multiplier of `sample_count` that determines how many samples are performed for each fragment. Must be between `0.0` and `1.0` (inclusive). Only effective if `enable_sample_shading` is `true`. If `min_sample_shading` is `1.0`, fragment invocation must only read from the coverage index sample. Tile image access must not be used if `enable_sample_shading` is *not* `1.0`.

### `sample_count` (`int`)

The number of MSAA samples (or SSAA samples if `enable_sample_shading` is `true`) to perform. Higher values result in better antialiasing, at the cost of performance.

### `sample_masks` (`int[]`)

The sample mask array. See the [sample mask Vulkan documentation](https://registry.khronos.org/vulkan/specs/1.3-extensions/html/vkspec.html#fragops-samplemask) for more details.

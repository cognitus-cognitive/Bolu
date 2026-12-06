# RDPipelineColorBlendStateAttachment

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Pipeline color blend state attachment (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

Controls how blending between source and destination fragments is performed when using [RenderingDevice](class_renderingdevice.md).
		For reference, this is how common user-facing blend modes are implemented in Bolu's 2D renderer:
		**Mix:**
		
var attachment = RDPipelineColorBlendStateAttachment.new()
		attachment.enable_blend = true
		attachment.color_blend_op = RenderingDevice.BLEND_OP_ADD
		attachment.src_color_blend_factor = RenderingDevice.BLEND_FACTOR_SRC_ALPHA
		attachment.dst_color_blend_factor = RenderingDevice.BLEND_FACTOR_ONE_MINUS_SRC_ALPHA
		attachment.alpha_blend_op = RenderingDevice.BLEND_OP_ADD
		attachment.src_alpha_blend_factor = RenderingDevice.BLEND_FACTOR_ONE
		attachment.dst_alpha_blend_factor = RenderingDevice.BLEND_FACTOR_ONE_MINUS_SRC_ALPHA

		**Add:**
		
var attachment = RDPipelineColorBlendStateAttachment.new()
		attachment.enable_blend = true
		attachment.alpha_blend_op = RenderingDevice.BLEND_OP_ADD
		attachment.color_blend_op = RenderingDevice.BLEND_OP_ADD
		attachment.src_color_blend_factor = RenderingDevice.BLEND_FACTOR_SRC_ALPHA
		attachment.dst_color_blend_factor = RenderingDevice.BLEND_FACTOR_ONE
		attachment.src_alpha_blend_factor = RenderingDevice.BLEND_FACTOR_SRC_ALPHA
		attachment.dst_alpha_blend_factor = RenderingDevice.BLEND_FACTOR_ONE

		**Subtract:**
		
var attachment = RDPipelineColorBlendStateAttachment.new()
		attachment.enable_blend = true
		attachment.alpha_blend_op = RenderingDevice.BLEND_OP_REVERSE_SUBTRACT
		attachment.color_blend_op = RenderingDevice.BLEND_OP_REVERSE_SUBTRACT
		attachment.src_color_blend_factor = RenderingDevice.BLEND_FACTOR_SRC_ALPHA
		attachment.dst_color_blend_factor = RenderingDevice.BLEND_FACTOR_ONE
		attachment.src_alpha_blend_factor = RenderingDevice.BLEND_FACTOR_SRC_ALPHA
		attachment.dst_alpha_blend_factor = RenderingDevice.BLEND_FACTOR_ONE

		**Multiply:**
		
var attachment = RDPipelineColorBlendStateAttachment.new()
		attachment.enable_blend = true
		attachment.alpha_blend_op = RenderingDevice.BLEND_OP_ADD
		attachment.color_blend_op = RenderingDevice.BLEND_OP_ADD
		attachment.src_color_blend_factor = RenderingDevice.BLEND_FACTOR_DST_COLOR
		attachment.dst_color_blend_factor = RenderingDevice.BLEND_FACTOR_ZERO
		attachment.src_alpha_blend_factor = RenderingDevice.BLEND_FACTOR_DST_ALPHA
		attachment.dst_alpha_blend_factor = RenderingDevice.BLEND_FACTOR_ZERO

		**Pre-multiplied alpha:**
		
var attachment = RDPipelineColorBlendStateAttachment.new()
		attachment.enable_blend = true
		attachment.alpha_blend_op = RenderingDevice.BLEND_OP_ADD
		attachment.color_blend_op = RenderingDevice.BLEND_OP_ADD
		attachment.src_color_blend_factor = RenderingDevice.BLEND_FACTOR_ONE
		attachment.dst_color_blend_factor = RenderingDevice.BLEND_FACTOR_ONE_MINUS_SRC_ALPHA
		attachment.src_alpha_blend_factor = RenderingDevice.BLEND_FACTOR_ONE
		attachment.dst_alpha_blend_factor = RenderingDevice.BLEND_FACTOR_ONE_MINUS_SRC_ALPHA

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `alpha_blend_op` | `0` |
| [int](class_int.md) | `color_blend_op` | `0` |
| [int](class_int.md) | `dst_alpha_blend_factor` | `0` |
| [int](class_int.md) | `dst_color_blend_factor` | `0` |
| [bool](class_bool.md) | `enable_blend` | `false` |
| [int](class_int.md) | `src_alpha_blend_factor` | `0` |
| [int](class_int.md) | `src_color_blend_factor` | `0` |
| [bool](class_bool.md) | `write_a` | `true` |
| [bool](class_bool.md) | `write_b` | `true` |
| [bool](class_bool.md) | `write_g` | `true` |
| [bool](class_bool.md) | `write_r` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `set_as_mix()` |

## Property Descriptions

### `alpha_blend_op` (`int`)

The blend mode to use for the alpha channel.

### `color_blend_op` (`int`)

The blend mode to use for the red/green/blue color channels.

### `dst_alpha_blend_factor` (`int`)

Controls how the blend factor for the alpha channel is determined based on the destination's fragments.

### `dst_color_blend_factor` (`int`)

Controls how the blend factor for the color channels is determined based on the destination's fragments.

### `enable_blend` (`bool`)

If `true`, performs blending between the source and destination according to the factors defined in `src_color_blend_factor`, `dst_color_blend_factor`, `src_alpha_blend_factor` and `dst_alpha_blend_factor`. The blend modes `color_blend_op` and `alpha_blend_op` are also taken into account, with `write_r`, `write_g`, `write_b` and `write_a` controlling the output.

### `src_alpha_blend_factor` (`int`)

Controls how the blend factor for the alpha channel is determined based on the source's fragments.

### `src_color_blend_factor` (`int`)

Controls how the blend factor for the color channels is determined based on the source's fragments.

### `write_a` (`bool`)

If `true`, writes the new alpha channel to the final result.

### `write_b` (`bool`)

If `true`, writes the new blue color channel to the final result.

### `write_g` (`bool`)

If `true`, writes the new green color channel to the final result.

### `write_r` (`bool`)

If `true`, writes the new red color channel to the final result.

## Method Descriptions

### `set_as_mix()`

Convenience method to perform standard mix blending with straight (non-premultiplied) alpha. This sets `enable_blend` to `true`, `src_color_blend_factor` to `RenderingDevice.BLEND_FACTOR_SRC_ALPHA`, `dst_color_blend_factor` to `RenderingDevice.BLEND_FACTOR_ONE_MINUS_SRC_ALPHA`, `src_alpha_blend_factor` to `RenderingDevice.BLEND_FACTOR_SRC_ALPHA` and `dst_alpha_blend_factor` to `RenderingDevice.BLEND_FACTOR_ONE_MINUS_SRC_ALPHA`.

# RDPipelineColorBlendState

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Pipeline color blend state (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

This object is used by [RenderingDevice](class_renderingdevice.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| `RDPipelineColorBlendStateAttachment[]` | `attachments` | `[]` |
| [Color](class_color.md) | `blend_constant` | `Color(0, 0, 0, 1)` |
| [bool](class_bool.md) | `enable_logic_op` | `false` |
| [int](class_int.md) | `logic_op` | `0` |

## Property Descriptions

### `attachments` (`RDPipelineColorBlendStateAttachment[]`)

The attachments that are blended together.

### `blend_constant` (`Color`)

The constant color to blend with. See also `RenderingDevice.draw_list_set_blend_constants`.

### `enable_logic_op` (`bool`)

If `true`, performs the logic operation defined in `logic_op`.

### `logic_op` (`int`)

The logic operation to perform for blending. Only effective if `enable_logic_op` is `true`.

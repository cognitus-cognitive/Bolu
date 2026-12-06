# RDPipelineShader

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Pipeline shader (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

Wraps a shader resource and allows specialization constants to be applied at pipeline creation time.
		Used by `RenderingDevice.raytracing_pipeline_create` for ray generation, miss, and hit shaders. The pipeline selects the required shader stage automatically.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [RID](class_rid.md) | `shader` | `RID()` |
| `RDPipelineSpecializationConstant[]` | `specialization_constants` | `[]` |

## Property Descriptions

### `shader` (`RID`)

Shader resource. The required stage is selected by the pipeline.

### `specialization_constants` (`RDPipelineSpecializationConstant[]`)

Specialization constants applied to the selected shader stage at pipeline creation time.

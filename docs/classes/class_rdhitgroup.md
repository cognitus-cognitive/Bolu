# RDHitGroup

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Hit group (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

Defines a hit group for use with `RenderingDevice.raytracing_pipeline_create`.
		A hit group combines shaders that are executed when a ray intersects geometry. It may include a closest-hit shader, any-hit shader, and intersection shader.
		Hit groups are referenced by index when populating hit shader binding tables using `RenderingDevice.hit_sbt_range_update`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [RDPipelineShader](class_rdpipelineshader.md) | `any_hit_shader` | `—` |
| [RDPipelineShader](class_rdpipelineshader.md) | `closest_hit_shader` | `—` |
| [RDPipelineShader](class_rdpipelineshader.md) | `intersection_shader` | `—` |

## Property Descriptions

### `any_hit_shader` (`RDPipelineShader`)

Any-hit shader for this hit group. Executed for each potential intersection. Can be `null`.

### `closest_hit_shader` (`RDPipelineShader`)

Closest-hit shader for this hit group. Executed for the closest intersection. Can be `null`.

### `intersection_shader` (`RDPipelineShader`)

Intersection shader for this hit group. Required for non-triangle geometry. Must be `null` when using for triangle geometry.

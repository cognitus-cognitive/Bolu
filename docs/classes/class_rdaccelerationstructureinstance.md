# RDAccelerationStructureInstance

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Acceleration structure instance (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

[RDAccelerationStructureInstance](class_rdaccelerationstructureinstance.md) describes an instance of a Bottom-Level Acceleration Structure (BLAS) used in the `RenderingDevice.tlas_build` method.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [RID](class_rid.md) | `blas` | `RID()` |
| [int](class_int.md) | `flags` | `0` |
| [int](class_int.md) | `hit_sbt_range` | `0` |
| [int](class_int.md) | `id` | `0` |
| [int](class_int.md) | `mask` | `255` |
| [Transform3D](class_transform3d.md) | `transform` | `Transform3D(1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0)` |

## Property Descriptions

### `blas` (`RID`)

The BLAS referenced by this instance. If `null`, the instance is treated as a placeholder but still contributes to `gl_InstanceIndex` in GLSL.

### `flags` (`int`)

Flags for the instance.

### `hit_sbt_range` (`int`)

Hit shader binding table range used for this instance, allocated using the `RenderingDevice.hit_sbt_range_alloc` method.

### `id` (`int`)

Custom instance ID that can be accessed in GLSL using `gl_InstanceCustomIndexEXT`.

### `mask` (`int`)

Visibility mask used to control which rays can intersect this instance.

### `transform` (`Transform3D`)

Transform applied to the referenced BLAS for this instance.

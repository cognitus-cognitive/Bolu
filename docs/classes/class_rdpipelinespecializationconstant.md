# RDPipelineSpecializationConstant

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Pipeline specialization constant (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

A *specialization constant* is a way to create additional variants of shaders without actually increasing the number of shader versions that are compiled. This allows improving performance by reducing the number of shader versions and reducing `if` branching, while still allowing shaders to be flexible for different use cases.
		This object is used by [RenderingDevice](class_renderingdevice.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `constant_id` | `0` |
| [Variant](class_variant.md) | `value` | `—` |

## Property Descriptions

### `constant_id` (`int`)

The identifier of the specialization constant. This is a value starting from `0` and that increments for every different specialization constant for a given shader.

### `value` (`Variant`)

The specialization constant's value. Only [bool](class_bool.md), [int](class_int.md) and [float](class_float.md) types are valid for specialization constants.

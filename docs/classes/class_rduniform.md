# RDUniform

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Shader uniform (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

This object is used by [RenderingDevice](class_renderingdevice.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `binding` | `0` |
| [int](class_int.md) | `uniform_type` | `3` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_id(id: RID)` |
| `void` | `clear_ids()` |
| `RID[]` | `get_ids() const` |

## Property Descriptions

### `binding` (`int`)

The uniform's binding.

### `uniform_type` (`int`)

The uniform's data type.

## Method Descriptions

### `add_id(id: RID)`

Binds the given id to the uniform. The data associated with the id is then used when the uniform is passed to a shader.

### `clear_ids()`

Unbinds all ids currently bound to the uniform.

### `get_ids() const`

Returns an array of all ids currently bound to the uniform.

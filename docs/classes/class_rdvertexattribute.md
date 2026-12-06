# RDVertexAttribute

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Vertex attribute (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

This object is used by [RenderingDevice](class_renderingdevice.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `binding` | `4294967295` |
| [int](class_int.md) | `format` | `232` |
| [int](class_int.md) | `frequency` | `0` |
| [int](class_int.md) | `location` | `0` |
| [int](class_int.md) | `offset` | `0` |
| [int](class_int.md) | `stride` | `0` |

## Property Descriptions

### `binding` (`int`)

The index of the buffer in the vertex buffer array to bind this vertex attribute. When set to `-1`, it defaults to the index of the attribute.
			**Note:** You cannot mix binding explicitly assigned attributes with implicitly assigned ones (i.e. `-1`). Either all attributes must have their binding set to `-1`, or all must have explicit bindings.

### `format` (`int`)

The way that this attribute's data is interpreted when sent to a shader.

### `frequency` (`int`)

The rate at which this attribute is pulled from its vertex buffer.

### `location` (`int`)

The location in the shader that this attribute is bound to.

### `offset` (`int`)

The number of bytes between the start of the vertex buffer and the first instance of this attribute.

### `stride` (`int`)

The number of bytes between the starts of consecutive instances of this attribute.

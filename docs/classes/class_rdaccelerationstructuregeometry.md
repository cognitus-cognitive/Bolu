# RDAccelerationStructureGeometry

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Acceleration structure geometry (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

[RDAccelerationStructureGeometry](class_rdaccelerationstructuregeometry.md) describes a set of triangles used as raytracing geometry in the `RenderingDevice.blas_create` method.
		The geometry is always in triangle list form, either indexed or non-indexed. Triangle strips are not supported.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `flags` | `0` |
| [RID](class_rid.md) | `index_buffer` | `RID()` |
| [int](class_int.md) | `index_count` | `0` |
| [int](class_int.md) | `index_offset` | `0` |
| [RID](class_rid.md) | `vertex_buffer` | `RID()` |
| [int](class_int.md) | `vertex_count` | `0` |
| [int](class_int.md) | `vertex_format` | `232` |
| [int](class_int.md) | `vertex_offset` | `0` |
| [int](class_int.md) | `vertex_stride` | `0` |

## Property Descriptions

### `flags` (`int`)

Flags for the geometry.

### `index_buffer` (`RID`)

Buffer containing vertex indices. If `null`, triangles are non-indexed.

### `index_count` (`int`)

Number of indices used by this geometry in `index_buffer`.

### `index_offset` (`int`)

Byte offset of the first index in `index_buffer`.

### `vertex_buffer` (`RID`)

Buffer containing vertices.

### `vertex_count` (`int`)

Number of vertices used by this geometry in `vertex_buffer`.

### `vertex_format` (`int`)

Format of the vertices in `vertex_buffer`.

### `vertex_offset` (`int`)

Byte offset of the first vertex in `vertex_buffer`.

### `vertex_stride` (`int`)

Number of bytes between each vertex in `vertex_buffer`.

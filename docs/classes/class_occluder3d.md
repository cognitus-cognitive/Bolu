# Occluder3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Occluder shape resource for use with occlusion culling in [OccluderInstance3D](class_occluderinstance3d.md).**

## Description

[Occluder3D](class_occluder3d.md) stores an occluder shape that can be used by the engine's occlusion culling system.
		See [OccluderInstance3D](class_occluderinstance3d.md)'s documentation for instructions on setting up occlusion culling.

## Methods

| Return | Signature |
| :--- | :--- |
| [PackedInt32Array](class_packedint32array.md) | `get_indices() const` |
| [PackedVector3Array](class_packedvector3array.md) | `get_vertices() const` |

## Method Descriptions

### `get_indices() const`

Returns the occluder shape's vertex indices.

### `get_vertices() const`

Returns the occluder shape's vertex positions.

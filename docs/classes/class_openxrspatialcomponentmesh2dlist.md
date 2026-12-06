# OpenXRSpatialComponentMesh2DList

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialComponentData](class_openxrspatialcomponentdata.md)

**Object for storing the queries mesh2d result data.**

## Description

Object for storing the queries 2D mesh result data when calling `OpenXRSpatialEntityExtension.query_snapshot`.

## Methods

| Return | Signature |
| :--- | :--- |
| [PackedInt32Array](class_packedint32array.md) | `get_indices(snapshot: RID, index: int) const` |
| [Transform3D](class_transform3d.md) | `get_transform(index: int) const` |
| [PackedVector2Array](class_packedvector2array.md) | `get_vertices(snapshot: RID, index: int) const` |

## Method Descriptions

### `get_indices(snapshot: RID, index: int) const`

Returns the mesh indices for the entity at this `index`.

### `get_transform(index: int) const`

Returns the transform for positioning our mesh for the entity at this `index`.

### `get_vertices(snapshot: RID, index: int) const`

Returns the mesh vertices for the entity at this `index`.

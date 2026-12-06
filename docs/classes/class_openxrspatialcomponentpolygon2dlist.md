# OpenXRSpatialComponentPolygon2DList

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialComponentData](class_openxrspatialcomponentdata.md)

**Object for storing the queries polygon2d result data.**

## Description

Object for storing the queries 2D polygon result data when calling `OpenXRSpatialEntityExtension.query_snapshot`.

## Methods

| Return | Signature |
| :--- | :--- |
| [Transform3D](class_transform3d.md) | `get_transform(index: int) const` |
| [PackedVector2Array](class_packedvector2array.md) | `get_vertices(snapshot: RID, index: int) const` |

## Method Descriptions

### `get_transform(index: int) const`

Returns the transform for positioning our polygon for the entity at this `index`.

### `get_vertices(snapshot: RID, index: int) const`

Returns the polygon vertices for the entity at this `index`.

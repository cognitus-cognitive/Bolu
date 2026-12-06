# OpenXRSpatialComponentMesh3DList

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialComponentData](class_openxrspatialcomponentdata.md)

**Object for storing the queries mesh3d result data.**

## Description

Object for storing the queries 3d mesh result data when calling `OpenXRSpatialEntityExtension.query_snapshot`.

## Methods

| Return | Signature |
| :--- | :--- |
| [Mesh](class_mesh.md) | `get_mesh(index: int) const` |
| [Transform3D](class_transform3d.md) | `get_transform(index: int) const` |

## Method Descriptions

### `get_mesh(index: int) const`

Returns the mesh for the entity at this `index`.

### `get_transform(index: int) const`

Returns the transform for positioning our mesh for the entity at this `index`.

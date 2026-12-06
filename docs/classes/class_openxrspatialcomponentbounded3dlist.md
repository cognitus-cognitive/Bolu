# OpenXRSpatialComponentBounded3DList

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialComponentData](class_openxrspatialcomponentdata.md)

**Object for storing the queries bounded3d result data.**

## Description

Object for storing the queries 3d bounding box result data when calling `OpenXRSpatialEntityExtension.query_snapshot`.

## Methods

| Return | Signature |
| :--- | :--- |
| [Transform3D](class_transform3d.md) | `get_center_pose(index: int) const` |
| [Vector3](class_vector3.md) | `get_size(index: int) const` |

## Method Descriptions

### `get_center_pose(index: int) const`

Returns the center of our bounding box for the entity at this `index`.

### `get_size(index: int) const`

Returns the size of our bounding box for the entity at this `index`.

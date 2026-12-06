# OpenXRSpatialComponentBounded2DList

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialComponentData](class_openxrspatialcomponentdata.md)

**Object for storing the queries bounded2d result data.**

## Description

Object for storing the queries 2D bounding rectangle result data when calling `OpenXRSpatialEntityExtension.query_snapshot`.

## Methods

| Return | Signature |
| :--- | :--- |
| [Transform3D](class_transform3d.md) | `get_center_pose(index: int) const` |
| [Vector2](class_vector2.md) | `get_size(index: int) const` |

## Method Descriptions

### `get_center_pose(index: int) const`

Returns the center of our bounding rectangle for the entity at this `index`.

### `get_size(index: int) const`

Returns the size of our bounding rectangle for the entity at this `index`.

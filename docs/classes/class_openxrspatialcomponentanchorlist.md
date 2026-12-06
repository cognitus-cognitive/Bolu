# OpenXRSpatialComponentAnchorList

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialComponentData](class_openxrspatialcomponentdata.md)

**Object for storing the queries anchor result data.**

## Description

Object for storing the queries anchor result data when calling `OpenXRSpatialEntityExtension.query_snapshot`.

## Methods

| Return | Signature |
| :--- | :--- |
| [Transform3D](class_transform3d.md) | `get_entity_pose(index: int) const` |

## Method Descriptions

### `get_entity_pose(index: int) const`

Returns the transform for the entity at this `index`.

# OpenXRSpatialComponentParentList

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialComponentData](class_openxrspatialcomponentdata.md)

**Object for storing the queries parent result data.**

## Description

Object for storing the queries parent result data when calling `OpenXRSpatialEntityExtension.query_snapshot`.

## Methods

| Return | Signature |
| :--- | :--- |
| [RID](class_rid.md) | `get_parent(index: int) const` |

## Method Descriptions

### `get_parent(index: int) const`

Returns the RID for the parent entity at this `index`.

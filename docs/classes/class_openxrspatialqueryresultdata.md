# OpenXRSpatialQueryResultData

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialComponentData](class_openxrspatialcomponentdata.md)

**Object for storing the main query result data.**

## Description

Object for storing the main query result data when calling `OpenXRSpatialEntityExtension.query_snapshot`. This must always be the first component requested.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_capacity() const` |
| [int](class_int.md) | `get_entity_id(index: int) const` |
| [int](class_int.md) | `get_entity_state(index: int) const` |

## Method Descriptions

### `get_capacity() const`

Returns the number of entities that were retrieved.

### `get_entity_id(index: int) const`

Returns the entity id (`XrSpatialEntityIdEXT`) for the entity at this `index`.

### `get_entity_state(index: int) const`

Returns the entity state for the entity at this `index`.

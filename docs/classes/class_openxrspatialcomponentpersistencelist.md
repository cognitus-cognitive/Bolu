# OpenXRSpatialComponentPersistenceList

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialComponentData](class_openxrspatialcomponentdata.md)

**Object for storing the query persistence result data.**

## Description

Object for storing the query persistence result data when calling `OpenXRSpatialEntityExtension.query_snapshot`.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_persistent_state(index: int) const` |
| [String](class_string.md) | `get_persistent_uuid(index: int) const` |

## Method Descriptions

### `get_persistent_state(index: int) const`

Returns the persistent state (`XrSpatialPersistenceStateEXT`) for the entity at this `index`.

### `get_persistent_uuid(index: int) const`

Returns the persistent uuid for the entity at this `index`.

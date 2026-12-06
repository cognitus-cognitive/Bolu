# OpenXRSpatialComponentData

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Object for storing OpenXR spatial entity component data.**

## Description

Object for storing OpenXR spatial entity component data.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `_get_component_type() virtual const` |
| [int](class_int.md) | `_get_structure_data(next: int) virtual` |
| `void` | `_set_capacity(capacity: int) virtual` |
| [int](class_int.md) | `get_component_type() const` |
| `void` | `set_capacity(capacity: int)` |

## Method Descriptions

### `_get_component_type() virtual const`

Return the component type for the component we store data for.

### `_get_structure_data(next: int) virtual`

Return a pointer to the structure data that will be submitted along with the snapshot query. This pointer must remain valid as long as this object is instantiated.

### `_set_capacity(capacity: int) virtual`

Sets the expected capacity as provided by the spatial entities query system. Buffers should be initialized with the correct storage.

### `get_component_type() const`

Gets this [OpenXRSpatialComponentData](class_openxrspatialcomponentdata.md)'s `XrSpatialComponentTypeEXT`.

### `set_capacity(capacity: int)`

Sets the expected capacity as provided by the spatial entities query system. Buffers should be initialized with the correct storage.

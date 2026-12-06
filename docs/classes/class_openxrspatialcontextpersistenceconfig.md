# OpenXRSpatialContextPersistenceConfig

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRStructureBase](class_openxrstructurebase.md)

**Configuration header for spatial persistence.**

## Description

Configuration header for spatial persistence. Pass this to `OpenXRSpatialEntityExtension.create_spatial_context` as the next parameter to create a spatial context with spatial persistence capabilities.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_persistence_context(persistence_context: RID)` |
| [Array](class_array.md) | `get_persistence_contexts() const` |
| `void` | `remove_persistence_context(persistence_context: RID)` |

## Method Descriptions

### `add_persistence_context(persistence_context: RID)`

Adds a persistence context to this configuration. You must add at least one persistence context to create a valid configuration. You can create a persistence context by calling `OpenXRSpatialAnchorCapability.create_persistence_context`.

### `get_persistence_contexts() const`

Gets the persistence context(s) (as [RID](class_rid.md)s) received by `add_persistence_context`.

### `remove_persistence_context(persistence_context: RID)`

Removes a persistence context.

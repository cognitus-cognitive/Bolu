# OpenXRSpatialCapabilityConfigurationBaseHeader

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Wrapper base class for OpenXR Spatial Capability Configuration headers.**

## Description

Wrapper base class for OpenXR Spatial Capability Configuration headers. This class needs to be implemented for each capability configuration structure usable within OpenXR's spatial entities system.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `_get_configuration() virtual` |
| [bool](class_bool.md) | `_has_valid_configuration() virtual const` |
| [int](class_int.md) | `get_configuration()` |
| [bool](class_bool.md) | `has_valid_configuration() const` |

## Method Descriptions

### `_get_configuration() virtual`

Return a pointer (encoded as an `int64_t`) to a struct holding the spatial capability configuration data. The memory for this struct should remain accessible as long as this object remains instantiated.

### `_has_valid_configuration() virtual const`

Return `true` if this object contains a valid configuration that can be retrieved when calling `_get_configuration`.

### `get_configuration()`

Gets a pointer to the `XrSpatialCapabilityConfigurationBaseHeaderEXT` struct.
				**Note:** This method is intended to be used from GDExtensions.

### `has_valid_configuration() const`

Returns `true` if this object contains a valid configuration that can be used when calling `OpenXRSpatialEntityExtension.create_spatial_context`.

# OpenXRSpatialCapabilityConfigurationQrCode

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialCapabilityConfigurationBaseHeader](class_openxrspatialcapabilityconfigurationbaseheader.md)

**Configuration header for micro QR code markers.**

## Description

Configuration header for micro QR code markers. Pass this to `OpenXRSpatialEntityExtension.create_spatial_context` to create a spatial context that can detect micro QR code markers.

## Methods

| Return | Signature |
| :--- | :--- |
| [PackedInt64Array](class_packedint64array.md) | `get_enabled_components() const` |

## Method Descriptions

### `get_enabled_components() const`

Returns the components enabled by this configuration.
				**Note:** Only valid after this configuration was used to create a spatial context.

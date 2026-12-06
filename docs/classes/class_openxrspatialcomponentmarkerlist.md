# OpenXRSpatialComponentMarkerList

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialComponentData](class_openxrspatialcomponentdata.md)

**Object for storing the queries marker result data.**

## Description

Object for storing the queries marker result data when calling `OpenXRSpatialEntityExtension.query_snapshot`.

## Methods

| Return | Signature |
| :--- | :--- |
| [Variant](class_variant.md) | `get_marker_data(snapshot: RID, index: int) const` |
| [int](class_int.md) | `get_marker_id(index: int) const` |
| [int](class_int.md) | `get_marker_type(index: int) const` |

## Enumerations & Constants

- [MarkerType] `MARKER_TYPE_UNKNOWN = 0` — Unknown or unset marker type.
- [MarkerType] `MARKER_TYPE_QRCODE = 1` — Marker based on a QR code.
- [MarkerType] `MARKER_TYPE_MICRO_QRCODE = 2` — Marker based on a micro QR code.
- [MarkerType] `MARKER_TYPE_ARUCO = 3` — Marker based on an Aruco code.
- [MarkerType] `MARKER_TYPE_APRIL_TAG = 4` — Marker based on an April Tag.
- [MarkerType] `MARKER_TYPE_MAX = 5` — Maximum value for this enum.

## Method Descriptions

### `get_marker_data(snapshot: RID, index: int) const`

Returns either a [String](class_string.md) or a [PackedByteArray](class_packedbytearray.md) buffer with data for the marker at this `index`. Only applicable for QR code markers.

### `get_marker_id(index: int) const`

Returns the marker ID for the marker at this `index`. Only applicable for Aruco or April Tag markers.

### `get_marker_type(index: int) const`

Returns the marker type for the marker at this `index`.

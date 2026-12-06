# OpenXRMarkerTracker

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialEntityTracker](class_openxrspatialentitytracker.md)

**Spatial entity tracker for our spatial entity marker tracking extension.**

## Description

Spatial entity tracker for our OpenXR spatial entity marker tracking extension. These trackers identify entities in our real space detected by a visual marker such as a QRCode or Aruco code, and map their location to our virtual space.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector2](class_vector2.md) | `bounds_size` | `Vector2(0, 0)` |
| [int](class_int.md) | `marker_id` | `0` |
| [int](class_int.md) | `marker_type` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Variant](class_variant.md) | `get_marker_data() const` |
| `void` | `set_marker_data(marker_data: Variant)` |

## Property Descriptions

### `bounds_size` (`Vector2`)

The bounds size for this marker.

### `marker_id` (`int`)

The marker ID for this marker, this is only returned for Aruco and April Tag markers. Call `get_marker_data` for QRCode markers.

### `marker_type` (`int`)

The type of marker.

## Method Descriptions

### `get_marker_data() const`

Returns the marker data for this marker. This can return a [String](class_string.md) or [PackedByteArray](class_packedbytearray.md). Only applicable to QR Code based markers.

### `set_marker_data(marker_data: Variant)`

Sets the marker data for this marker.
				**Note:** This should only be set by marker discovery logic.

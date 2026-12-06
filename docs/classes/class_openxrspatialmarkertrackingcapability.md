# OpenXRSpatialMarkerTrackingCapability

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRExtensionWrapper](class_openxrextensionwrapper.md)

**Implementation for handling spatial entity marker tracking logic.**

## Description

This class handles the OpenXR marker tracking spatial entity extension.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `do_entity_update(spatial_context: RID, component_data: OpenXRSpatialComponentData[], next_snapshot_create: OpenXRStructureBase = null, next_snapshot_query: OpenXRStructureBase = null)` |
| [bool](class_bool.md) | `is_april_tag_supported()` |
| [bool](class_bool.md) | `is_aruco_supported()` |
| [bool](class_bool.md) | `is_micro_qrcode_supported()` |
| [bool](class_bool.md) | `is_qrcode_supported()` |
| [OpenXRFutureResult](class_openxrfutureresult.md) | `start_entity_discovery(spatial_context: RID, component_data: OpenXRSpatialComponentData[], next_snapshot_create: OpenXRStructureBase = null, next_snapshot_query: OpenXRStructureBase = null, user_callback: Callable = Callable())` |

## Method Descriptions

### `do_entity_update(spatial_context: RID, component_data: OpenXRSpatialComponentData[], next_snapshot_create: OpenXRStructureBase = null, next_snapshot_query: OpenXRStructureBase = null)`

Calls `OpenXRSpatialEntityExtension.update_spatial_entities` and `OpenXRSpatialEntityExtension.query_snapshot` with the marker entities associated with `spatial_context`.
				`component_data` are the [OpenXRSpatialComponentData](class_openxrspatialcomponentdata.md)s to update for this marker capability.
				If `next_snapshot_create` is non-null, then pass this to the `next` parameter in `OpenXRSpatialEntityExtension.update_spatial_entities`.
				If `next_snapshot_query` is non-null, then pass this to the `next` parameter in `OpenXRSpatialEntityExtension.query_snapshot`.

### `is_april_tag_supported()`

Returns `true` if April tag marker tracking is supported by the current device.

### `is_aruco_supported()`

Returns `true` if Aruco marker tracking is supported by the current device.

### `is_micro_qrcode_supported()`

Returns `true` if micro QR code marker tracking is supported by the current device.

### `is_qrcode_supported()`

Returns `true` if QR code marker tracking is supported by the current device.

### `start_entity_discovery(spatial_context: RID, component_data: OpenXRSpatialComponentData[], next_snapshot_create: OpenXRStructureBase = null, next_snapshot_query: OpenXRStructureBase = null, user_callback: Callable = Callable())`

Calls `OpenXRSpatialEntityExtension.discover_spatial_entities` and `OpenXRSpatialEntityExtension.query_snapshot` with the marker entities associated with `spatial_context`.
				`component_data` are the [OpenXRSpatialComponentData](class_openxrspatialcomponentdata.md)s to discover for this marker capability.
				If `next_snapshot_create` is non-null, then pass this to the `next` parameter in `OpenXRSpatialEntityExtension.discover_spatial_entities`.
				If `next_snapshot_query` is non-null, then pass this to the `next` parameter in `OpenXRSpatialEntityExtension.query_snapshot`.
				`user_callback`, when non-null, is called with two parameters usually twice. The first parameter is the [RID](class_rid.md) of the discovery snapshot and the second parameter is a boolean where `false` indicates the discovery snapshot is about to be processed, and `true` indicates the discovery snapshot has been processed and `component_data` has valid data. The second call is skipped if an error was encountered.
				The returned [OpenXRFutureResult](class_openxrfutureresult.md) is identical to the return from `OpenXRSpatialEntityExtension.discover_spatial_entities`.

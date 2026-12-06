# OpenXRSpatialCapabilityConfigurationPlaneTracking

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialCapabilityConfigurationBaseHeader](class_openxrspatialcapabilityconfigurationbaseheader.md)

**Configuration header for plane tracking.**

## Description

Configuration header for plane tracking. Pass this to `OpenXRSpatialEntityExtension.create_spatial_context` to create a spatial context with plane tracking capabilities.

## Methods

| Return | Signature |
| :--- | :--- |
| [PackedInt64Array](class_packedint64array.md) | `get_enabled_components() const` |
| [bool](class_bool.md) | `supports_labels()` |
| [bool](class_bool.md) | `supports_mesh_2d()` |
| [bool](class_bool.md) | `supports_polygons()` |

## Method Descriptions

### `get_enabled_components() const`

Returns the components enabled by this configuration.
				**Note:** Only valid after this configuration was used to create a spatial context.

### `supports_labels()`

Returns `true` if we support the plane semantic label component (only valid after the OpenXR session has started). You can query these using the [OpenXRSpatialComponentPlaneSemanticLabelList](class_openxrspatialcomponentplanesemanticlabellist.md) data object.

### `supports_mesh_2d()`

Returns `true` if we support the mesh 2D component (only valid after the OpenXR session has started). You can query these using the [OpenXRSpatialComponentMesh2DList](class_openxrspatialcomponentmesh2dlist.md) data object.

### `supports_polygons()`

Returns `true` if we support the polygon 2D component (only valid after the OpenXR session has started). You can query these using the [OpenXRSpatialComponentPolygon2DList](class_openxrspatialcomponentpolygon2dlist.md) data object.

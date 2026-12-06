# OpenXRSpatialComponentPlaneAlignmentList

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialComponentData](class_openxrspatialcomponentdata.md)

**Object for storing the queries plane alignment result data.**

## Description

Object for storing the queries plane alignment result data when calling `OpenXRSpatialEntityExtension.query_snapshot`.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_plane_alignment(index: int) const` |

## Enumerations & Constants

- [PlaneAlignment] `PLANE_ALIGNMENT_HORIZONTAL_UPWARD = 0` — Plane is facing upward.
- [PlaneAlignment] `PLANE_ALIGNMENT_HORIZONTAL_DOWNWARD = 1` — Plane is facing downwards.
- [PlaneAlignment] `PLANE_ALIGNMENT_VERTICAL = 2` — Plane is vertically aligned.
- [PlaneAlignment] `PLANE_ALIGNMENT_ARBITRARY = 3` — Plane has an arbitrary alignment.

## Method Descriptions

### `get_plane_alignment(index: int) const`

Returns the plane alignment for the parent entity at this `index`.

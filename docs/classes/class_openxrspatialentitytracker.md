# OpenXRSpatialEntityTracker

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [XRPositionalTracker](class_xrpositionaltracker.md)

**Base class for Positional trackers managed by OpenXR's spatial entity extensions.**

## Description

These are trackers created and managed by OpenXR's spatial entity extensions that give access to specific data related to OpenXR's spatial entities. They will always be of type `TRACKER_ANCHOR`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [RID](class_rid.md) | `entity` | `RID()` |
| [int](class_int.md) | `spatial_tracking_state` | `2` |
| [int](class_int.md) | `type` | `8` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_next(next: OpenXRStructureBase)` |
| [OpenXRStructureBase](class_openxrstructurebase.md) | `get_next() const` |
| [RID](class_rid.md) | `get_spatial_context() const` |
| `void` | `remove_next(next: OpenXRStructureBase)` |
| `void` | `set_spatial_context(spatial_context: RID)` |

## Signals

- **`next_changed()`** — Emitted when the next-chain changes, from either `add_next` or `remove_next`.
- **`spatial_tracking_state_changed(spatial_tracking_state: int)`**

## Enumerations & Constants

- [EntityTrackingState] `ENTITY_TRACKING_STATE_STOPPED = 1` — This anchor has stopped tracking.
- [EntityTrackingState] `ENTITY_TRACKING_STATE_PAUSED = 2` — Tracking is currently paused.
- [EntityTrackingState] `ENTITY_TRACKING_STATE_TRACKING = 3` — This anchor is currently being tracked.

## Property Descriptions

### `entity` (`RID`)

The spatial entity associated with this tracker.

### `spatial_tracking_state` (`int`)

The spatial tracking state for this tracker.

## Method Descriptions

### `add_next(next: OpenXRStructureBase)`

Adds a new [OpenXRStructureBase](class_openxrstructurebase.md) to the next-chain.
				`get_next` will return this `next` until either `add_next` is called again or it's removed in `remove_next`.

### `get_next() const`

Gets the head [OpenXRStructureBase](class_openxrstructurebase.md) in the next-chain.
				See also `add_next` and `remove_next`.

### `get_spatial_context() const`

Gets the spatial context used to create this [OpenXRSpatialEntityTracker](class_openxrspatialentitytracker.md).

### `remove_next(next: OpenXRStructureBase)`

Removes a `next` object previously added in `add_next` from the next-chain.

### `set_spatial_context(spatial_context: RID)`

Sets the spatial context used to create this tracker.

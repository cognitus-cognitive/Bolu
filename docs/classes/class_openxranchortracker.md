# OpenXRAnchorTracker

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialEntityTracker](class_openxrspatialentitytracker.md)

**Positional tracker for our spatial entity anchor extension.**

## Description

Positional tracker for our OpenXR spatial entity anchor extension, it tracks a user defined location in real space and maps it to our virtual space.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `uuid` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `has_uuid() const` |

## Signals

- **`uuid_changed()`** — Emitted when the UUID for this anchor was changed.

## Property Descriptions

### `uuid` (`String`)

The UUID provided for persistent anchors.

## Method Descriptions

### `has_uuid() const`

Returns `true` if a non-zero UUID is set.

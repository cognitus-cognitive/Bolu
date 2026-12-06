# Path3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**Contains a [Curve3D](class_curve3d.md) path for [PathFollow3D](class_pathfollow3d.md) nodes to follow.**

## Description

Can have [PathFollow3D](class_pathfollow3d.md) child nodes moving along the [Curve3D](class_curve3d.md). See [PathFollow3D](class_pathfollow3d.md) for more information on the usage.
		Note that the path is considered as relative to the moved nodes (children of [PathFollow3D](class_pathfollow3d.md)). As such, the curve should usually start with a zero vector `(0, 0, 0)`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Curve3D](class_curve3d.md) | `curve` | `—` |
| [Color](class_color.md) | `debug_custom_color` | `Color(0, 0, 0, 1)` |

## Signals

- **`curve_changed()`** — Emitted when the `curve` changes.
- **`debug_color_changed()`** — Emitted when the `debug_custom_color` changes.

## Property Descriptions

### `curve` (`Curve3D`)

A [Curve3D](class_curve3d.md) describing the path.

### `debug_custom_color` (`Color`)

The custom color used to draw the path in the editor. If set to `Color.BLACK` (as by default), the color set in `ProjectSettings.debug/shapes/paths/geometry_color` is used.

# VisibleOnScreenNotifier3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualInstance3D](class_visualinstance3d.md)

**A box-shaped region of 3D space that detects whether it is visible on screen.**

## Description

[VisibleOnScreenNotifier3D](class_visibleonscreennotifier3d.md) represents a box-shaped region of 3D space. When any part of this region becomes visible on screen or in a [Camera3D](class_camera3d.md)'s view, it will emit a `screen_entered` signal, and likewise it will emit a `screen_exited` signal when no part of it remains visible.
		If you want a node to be enabled automatically when this region is visible on screen, use [VisibleOnScreenEnabler3D](class_visibleonscreenenabler3d.md).
		**Note:** [VisibleOnScreenNotifier3D](class_visibleonscreennotifier3d.md) uses an approximate heuristic that doesn't take walls and other occlusion into account, unless occlusion culling is used. It also won't function unless `Node3D.visible` is set to `true`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [AABB](class_aabb.md) | `aabb` | `AABB(-1, -1, -1, 2, 2, 2)` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `is_on_screen() const` |

## Signals

- **`screen_entered()`** — Emitted when the [VisibleOnScreenNotifier3D](class_visibleonscreennotifier3d.md) enters the screen.
- **`screen_exited()`** — Emitted when the [VisibleOnScreenNotifier3D](class_visibleonscreennotifier3d.md) exits the screen.

## Property Descriptions

### `aabb` (`AABB`)

The [VisibleOnScreenNotifier3D](class_visibleonscreennotifier3d.md)'s bounding box.

## Method Descriptions

### `is_on_screen() const`

Returns `true` if the bounding box is on the screen.
				**Note:** It takes one frame for the [VisibleOnScreenNotifier3D](class_visibleonscreennotifier3d.md)'s visibility to be assessed once added to the scene tree, so this method will always return `false` right after it is instantiated.

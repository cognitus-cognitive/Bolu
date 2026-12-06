# VisibleOnScreenNotifier2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**A rectangular region of 2D space that detects whether it is visible on screen.**

## Description

[VisibleOnScreenNotifier2D](class_visibleonscreennotifier2d.md) represents a rectangular region of 2D space. When any part of this region becomes visible on screen or in a viewport, it will emit a `screen_entered` signal, and likewise it will emit a `screen_exited` signal when no part of it remains visible.
		If you want a node to be enabled automatically when this region is visible on screen, use [VisibleOnScreenEnabler2D](class_visibleonscreenenabler2d.md).
		**Note:** [VisibleOnScreenNotifier2D](class_visibleonscreennotifier2d.md) uses the render culling code to determine whether it's visible on screen, so it won't function unless `CanvasItem.visible` is set to `true`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Rect2](class_rect2.md) | `rect` | `Rect2(-10, -10, 20, 20)` |
| [bool](class_bool.md) | `show_rect` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `is_on_screen() const` |

## Signals

- **`screen_entered()`** — Emitted when the VisibleOnScreenNotifier2D enters the screen.
- **`screen_exited()`** — Emitted when the VisibleOnScreenNotifier2D exits the screen.

## Property Descriptions

### `rect` (`Rect2`)

The VisibleOnScreenNotifier2D's bounding rectangle.

### `show_rect` (`bool`)

If `true`, shows the rectangle area of `rect` in the editor with a translucent magenta fill. Unlike changing the visibility of the VisibleOnScreenNotifier2D, this does not affect the screen culling detection.

## Method Descriptions

### `is_on_screen() const`

If `true`, the bounding rectangle is on the screen.
				**Note:** It takes one frame for the [VisibleOnScreenNotifier2D](class_visibleonscreennotifier2d.md)'s visibility to be determined once added to the scene tree, so this method will always return `false` right after it is instantiated, before the draw pass.

# ParallaxBackground

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [CanvasLayer](class_canvaslayer.md)

**A node used to create a parallax scrolling background.**

## Description

A ParallaxBackground uses one or more [ParallaxLayer](class_parallaxlayer.md) child nodes to create a parallax effect. Each [ParallaxLayer](class_parallaxlayer.md) can move at a different speed using `ParallaxLayer.motion_offset`. This creates an illusion of depth in a 2D game. If not used with a [Camera2D](class_camera2d.md), you must manually calculate the `scroll_offset`.
		**Note:** Each [ParallaxBackground](class_parallaxbackground.md) is drawn on one specific [Viewport](class_viewport.md) and cannot be shared between multiple [Viewport](class_viewport.md)s, see `CanvasLayer.custom_viewport`. When using multiple [Viewport](class_viewport.md)s, for example in a split-screen game, you need create an individual [ParallaxBackground](class_parallaxbackground.md) for each [Viewport](class_viewport.md) you want it to be drawn on.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `layer` | `-100` |
| [Vector2](class_vector2.md) | `scroll_base_offset` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `scroll_base_scale` | `Vector2(1, 1)` |
| [bool](class_bool.md) | `scroll_ignore_camera_zoom` | `false` |
| [Vector2](class_vector2.md) | `scroll_limit_begin` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `scroll_limit_end` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `scroll_offset` | `Vector2(0, 0)` |

## Property Descriptions

### `scroll_base_offset` (`Vector2`)

The base position offset for all [ParallaxLayer](class_parallaxlayer.md) children.

### `scroll_base_scale` (`Vector2`)

The base motion scale for all [ParallaxLayer](class_parallaxlayer.md) children.

### `scroll_ignore_camera_zoom` (`bool`)

If `true`, elements in [ParallaxLayer](class_parallaxlayer.md) child aren't affected by the zoom level of the camera.

### `scroll_limit_begin` (`Vector2`)

Top-left limits for scrolling to begin. If the camera is outside of this limit, the background will stop scrolling. Must be lower than `scroll_limit_end` to work.

### `scroll_limit_end` (`Vector2`)

Bottom-right limits for scrolling to end. If the camera is outside of this limit, the background will stop scrolling. Must be higher than `scroll_limit_begin` to work.

### `scroll_offset` (`Vector2`)

The ParallaxBackground's scroll value. Calculated automatically when using a [Camera2D](class_camera2d.md), but can be used to manually manage scrolling when no camera is present.

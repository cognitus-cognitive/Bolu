# Parallax2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**A node used to create a parallax scrolling background.**

## Description

A [Parallax2D](class_parallax2d.md) is used to create a parallax effect. It can move at a different speed relative to the camera movement using `scroll_scale`. This creates an illusion of depth in a 2D game. If manual scrolling is desired, the [Camera2D](class_camera2d.md) position can be ignored with `ignore_camera_scroll`.
		**Note:** Any changes to this node's position made after it enters the scene tree will be overridden if `ignore_camera_scroll` is `false` or `screen_offset` is modified.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector2](class_vector2.md) | `autoscroll` | `Vector2(0, 0)` |
| [bool](class_bool.md) | `follow_viewport` | `true` |
| [bool](class_bool.md) | `ignore_camera_scroll` | `false` |
| [Vector2](class_vector2.md) | `limit_begin` | `Vector2(-10000000, -10000000)` |
| [Vector2](class_vector2.md) | `limit_end` | `Vector2(10000000, 10000000)` |
| [int](class_int.md) | `physics_interpolation_mode` | `2` |
| [Vector2](class_vector2.md) | `repeat_size` | `Vector2(0, 0)` |
| [int](class_int.md) | `repeat_times` | `1` |
| [Vector2](class_vector2.md) | `screen_offset` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `scroll_offset` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `scroll_scale` | `Vector2(1, 1)` |

## Property Descriptions

### `autoscroll` (`Vector2`)

Velocity at which the offset scrolls automatically, in pixels per second.

### `follow_viewport` (`bool`)

If `true`, this [Parallax2D](class_parallax2d.md) is offset by the current camera's position. If the [Parallax2D](class_parallax2d.md) is in a [CanvasLayer](class_canvaslayer.md) separate from the current camera, it may be desired to match the value with `CanvasLayer.follow_viewport_enabled`.

### `ignore_camera_scroll` (`bool`)

If `true`, [Parallax2D](class_parallax2d.md)'s position is not affected by the position of the camera.

### `limit_begin` (`Vector2`)

Top-left limits for scrolling to begin. If the camera is outside of this limit, the [Parallax2D](class_parallax2d.md) stops scrolling. Must be lower than `limit_end` minus the viewport size to work.

### `limit_end` (`Vector2`)

Bottom-right limits for scrolling to end. If the camera is outside of this limit, the [Parallax2D](class_parallax2d.md) will stop scrolling. Must be higher than `limit_begin` and the viewport size combined to work.

### `repeat_size` (`Vector2`)

Repeats the [Texture2D](class_texture2d.md) of each of this node's children and offsets them by this value. When scrolling, the node's position loops, giving the illusion of an infinite scrolling background if the values are larger than the screen size. If an axis is set to `0`, the [Texture2D](class_texture2d.md) will not be repeated.

### `repeat_times` (`int`)

Overrides the amount of times the texture repeats. Each texture copy spreads evenly from the original by `repeat_size`. Useful for when zooming out with a camera.

### `screen_offset` (`Vector2`)

Offset used to scroll this [Parallax2D](class_parallax2d.md). This value is updated automatically unless `ignore_camera_scroll` is `true`.

### `scroll_offset` (`Vector2`)

The [Parallax2D](class_parallax2d.md)'s offset. Similar to `screen_offset` and `Node2D.position`, but will not be overridden.
			**Note:** Values will loop if `repeat_size` is set higher than `0`.

### `scroll_scale` (`Vector2`)

Multiplier to the final [Parallax2D](class_parallax2d.md)'s offset. Can be used to simulate distance from the camera.
			For example, a value of `1` scrolls at the same speed as the camera. A value greater than `1` scrolls faster, making objects appear closer. Less than `1` scrolls slower, making objects appear further, and a value of `0` stops the objects completely.

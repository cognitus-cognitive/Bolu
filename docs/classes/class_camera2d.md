# Camera2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**Camera node for 2D scenes.**

## Description

Camera node for 2D scenes. It forces the screen (current layer) to scroll following this node. This makes it easier (and faster) to program scrollable scenes than manually changing the position of [CanvasItem](class_canvasitem.md)-based nodes.
		Cameras register themselves in the nearest [Viewport](class_viewport.md) node (when ascending the tree). Only one camera can be active per viewport. If no viewport is available ascending the tree, the camera will register in the global viewport.
		This node is intended to be a simple helper to get things going quickly, but more functionality may be desired to change how the camera works. To make your own custom camera node, inherit it from [Node2D](class_node2d.md) and change the transform of the canvas by setting `Viewport.canvas_transform` in [Viewport](class_viewport.md) (you can obtain the current [Viewport](class_viewport.md) by using `Node.get_viewport`).
		Note that the [Camera2D](class_camera2d.md) node's `Node2D.global_position` doesn't represent the actual position of the screen, which may differ due to applied smoothing or limits. You can use `get_screen_center_position` to get the real position. Same for the node's `Node2D.global_rotation` which may be different due to applied rotation smoothing. You can use `get_screen_rotation` to get the current rotation of the screen.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `anchor_mode` | `1` |
| [Node](class_node.md) | `custom_viewport` | `—` |
| [float](class_float.md) | `drag_bottom_margin` | `0.2` |
| [bool](class_bool.md) | `drag_horizontal_enabled` | `false` |
| [float](class_float.md) | `drag_horizontal_offset` | `0.0` |
| [float](class_float.md) | `drag_left_margin` | `0.2` |
| [float](class_float.md) | `drag_right_margin` | `0.2` |
| [float](class_float.md) | `drag_top_margin` | `0.2` |
| [bool](class_bool.md) | `drag_vertical_enabled` | `false` |
| [float](class_float.md) | `drag_vertical_offset` | `0.0` |
| [bool](class_bool.md) | `editor_draw_drag_margin` | `false` |
| [bool](class_bool.md) | `editor_draw_limits` | `false` |
| [bool](class_bool.md) | `editor_draw_screen` | `true` |
| [bool](class_bool.md) | `enabled` | `true` |
| [bool](class_bool.md) | `ignore_rotation` | `true` |
| [int](class_int.md) | `limit_bottom` | `10000000` |
| [bool](class_bool.md) | `limit_enabled` | `true` |
| [int](class_int.md) | `limit_left` | `-10000000` |
| [int](class_int.md) | `limit_right` | `10000000` |
| [bool](class_bool.md) | `limit_smoothed` | `false` |
| [int](class_int.md) | `limit_top` | `-10000000` |
| [Vector2](class_vector2.md) | `offset` | `Vector2(0, 0)` |
| [bool](class_bool.md) | `position_smoothing_enabled` | `false` |
| [float](class_float.md) | `position_smoothing_speed` | `5.0` |
| [int](class_int.md) | `process_callback` | `1` |
| [bool](class_bool.md) | `rotation_smoothing_enabled` | `false` |
| [float](class_float.md) | `rotation_smoothing_speed` | `5.0` |
| [Vector2](class_vector2.md) | `zoom` | `Vector2(1, 1)` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `align()` |
| `void` | `force_update_scroll()` |
| [float](class_float.md) | `get_drag_margin(margin: int) const` |
| [int](class_int.md) | `get_limit(margin: int) const` |
| [Vector2](class_vector2.md) | `get_screen_center_position() const` |
| [float](class_float.md) | `get_screen_rotation() const` |
| [Vector2](class_vector2.md) | `get_target_position() const` |
| [bool](class_bool.md) | `is_current() const` |
| `void` | `make_current()` |
| `void` | `reset_smoothing()` |
| `void` | `set_drag_margin(margin: int, drag_margin: float)` |
| `void` | `set_limit(margin: int, limit: int)` |

## Enumerations & Constants

- [AnchorMode] `ANCHOR_MODE_FIXED_TOP_LEFT = 0` — The camera's position is fixed so that the top-left corner is always at the origin.
- [AnchorMode] `ANCHOR_MODE_DRAG_CENTER = 1` — The camera's position takes into account vertical/horizontal offsets and the screen size.
- [Camera2DProcessCallback] `CAMERA2D_PROCESS_PHYSICS = 0` — The camera updates during physics frames (see `Node.NOTIFICATION_INTERNAL_PHYSICS_PROCESS`).
- [Camera2DProcessCallback] `CAMERA2D_PROCESS_IDLE = 1` — The camera updates during process frames (see `Node.NOTIFICATION_INTERNAL_PROCESS`).

## Property Descriptions

### `anchor_mode` (`int`)

The Camera2D's anchor point.

### `custom_viewport` (`Node`)

The custom [Viewport](class_viewport.md) node attached to the [Camera2D](class_camera2d.md). If `null` or not a [Viewport](class_viewport.md), uses the default viewport instead.

### `drag_bottom_margin` (`float`)

Bottom margin needed to drag the camera. A value of `1` makes the camera move only when reaching the bottom edge of the screen.

### `drag_horizontal_enabled` (`bool`)

If `true`, the camera only moves when reaching the horizontal (left and right) drag margins. If `false`, the camera moves horizontally regardless of margins.

### `drag_horizontal_offset` (`float`)

The relative horizontal drag offset of the camera between the right (`-1`) and left (`1`) drag margins.
			**Note:** Used to set the initial horizontal drag offset; determine the current offset; or force the current offset. It's not automatically updated when `drag_horizontal_enabled` is `true` or the drag margins are changed.

### `drag_left_margin` (`float`)

Left margin needed to drag the camera. A value of `1` makes the camera move only when reaching the left edge of the screen.

### `drag_right_margin` (`float`)

Right margin needed to drag the camera. A value of `1` makes the camera move only when reaching the right edge of the screen.

### `drag_top_margin` (`float`)

Top margin needed to drag the camera. A value of `1` makes the camera move only when reaching the top edge of the screen.

### `drag_vertical_enabled` (`bool`)

If `true`, the camera only moves when reaching the vertical (top and bottom) drag margins. If `false`, the camera moves vertically regardless of the drag margins.

### `drag_vertical_offset` (`float`)

The relative vertical drag offset of the camera between the bottom (`-1`) and top (`1`) drag margins.
			**Note:** Used to set the initial vertical drag offset; determine the current offset; or force the current offset. It's not automatically updated when `drag_vertical_enabled` is `true` or the drag margins are changed.

### `editor_draw_drag_margin` (`bool`)

If `true`, draws the camera's drag margin rectangle in the editor.

### `editor_draw_limits` (`bool`)

If `true`, draws the camera's limits rectangle in the editor.

### `editor_draw_screen` (`bool`)

If `true`, draws the camera's screen rectangle in the editor.

### `enabled` (`bool`)

Controls whether the camera can be active or not. If `true`, the [Camera2D](class_camera2d.md) will become the main camera when it enters the scene tree and there is no active camera currently (see `Viewport.get_camera_2d`).
			When the camera is currently active and `enabled` is set to `false`, the next enabled [Camera2D](class_camera2d.md) in the scene tree will become active.

### `ignore_rotation` (`bool`)

If `true`, the camera's rendered view is not affected by its `Node2D.rotation` and `Node2D.global_rotation`.

### `limit_bottom` (`int`)

Bottom scroll limit in pixels. The camera stops moving when reaching this value, but `offset` can push the view past the limit.

### `limit_enabled` (`bool`)

If `true`, the limits will be enabled. Disabling this will allow the camera to focus anywhere, when the four `limit_*` properties will not work.

### `limit_left` (`int`)

Left scroll limit in pixels. The camera stops moving when reaching this value, but `offset` can push the view past the limit.

### `limit_right` (`int`)

Right scroll limit in pixels. The camera stops moving when reaching this value, but `offset` can push the view past the limit.

### `limit_smoothed` (`bool`)

If `true`, the camera smoothly stops when reaches its limits.
			This property has no effect if `position_smoothing_enabled` is `false`.
			**Note:** To immediately update the camera's position to be within limits without smoothing, even with this setting enabled, invoke `reset_smoothing`.

### `limit_top` (`int`)

Top scroll limit in pixels. The camera stops moving when reaching this value, but `offset` can push the view past the limit.

### `offset` (`Vector2`)

The camera's relative offset. Useful for looking around or camera shake animations. The offsetted camera can go past the limits defined in `limit_top`, `limit_bottom`, `limit_left` and `limit_right`.

### `position_smoothing_enabled` (`bool`)

If `true`, the camera's view smoothly moves towards its target position at `position_smoothing_speed`.

### `position_smoothing_speed` (`float`)

Speed in pixels per second of the camera's smoothing effect when `position_smoothing_enabled` is `true`.

### `process_callback` (`int`)

The camera's process callback.

### `rotation_smoothing_enabled` (`bool`)

If `true`, the camera's view smoothly rotates, via asymptotic smoothing, to align with its target rotation at `rotation_smoothing_speed`.
			**Note:** This property has no effect if `ignore_rotation` is `true`.

### `rotation_smoothing_speed` (`float`)

The angular, asymptotic speed of the camera's rotation smoothing effect when `rotation_smoothing_enabled` is `true`.

### `zoom` (`Vector2`)

The camera's zoom. Higher values are more zoomed in. For example, a zoom of `Vector2(2.0, 2.0)` will be twice as zoomed in on each axis (the view covers an area four times smaller). In contrast, a zoom of `Vector2(0.5, 0.5)` will be twice as zoomed out on each axis (the view covers an area four times larger). The X and Y components should generally always be set to the same value, unless you wish to stretch the camera view.
			**Note:** `FontFile.oversampling` does *not* take [Camera2D](class_camera2d.md) zoom into account. This means that zooming in/out will cause bitmap fonts and rasterized (non-MSDF) dynamic fonts to appear blurry or pixelated unless the font is part of a [CanvasLayer](class_canvaslayer.md) that makes it ignore camera zoom. To ensure text remains crisp regardless of zoom, you can enable MSDF font rendering by enabling `ProjectSettings.gui/theme/default_font_multichannel_signed_distance_field` (applies to the default project font only), or enabling **Multichannel Signed Distance Field** in the import options of a DynamicFont for custom fonts. On system fonts, `SystemFont.multichannel_signed_distance_field` can be enabled in the inspector.

## Method Descriptions

### `align()`

Aligns the camera to the tracked node.
				**Note:** Calling `force_update_scroll` after this method is not required.

### `force_update_scroll()`

Forces the camera to update scroll immediately.

### `get_drag_margin(margin: int) const`

Returns the specified `Side`'s margin. See also `drag_bottom_margin`, `drag_top_margin`, `drag_left_margin`, and `drag_right_margin`.

### `get_limit(margin: int) const`

Returns the camera limit for the specified `Side`. See also `limit_bottom`, `limit_top`, `limit_left`, and `limit_right`.

### `get_screen_center_position() const`

Returns the center of the screen from this camera's point of view, in global coordinates.
				**Note:** The exact targeted position of the camera may be different. See `get_target_position`.

### `get_screen_rotation() const`

Returns the current screen rotation from this camera's point of view.
				**Note:** The screen rotation can be different from `Node2D.global_rotation` if the camera is rotating smoothly due to `rotation_smoothing_enabled`.

### `get_target_position() const`

Returns this camera's target position, in global coordinates.
				**Note:** The returned value is not the same as `Node2D.global_position`, as it is affected by the drag properties. It is also not the same as the current position if `position_smoothing_enabled` is `true` (see `get_screen_center_position`).

### `is_current() const`

Returns `true` if this [Camera2D](class_camera2d.md) is the active camera (see `Viewport.get_camera_2d`).

### `make_current()`

Forces this [Camera2D](class_camera2d.md) to become the current active one. `enabled` must be `true`.

### `reset_smoothing()`

Sets the camera's position immediately to its current smoothing destination.
				This method has no effect if `position_smoothing_enabled` is `false`.

### `set_drag_margin(margin: int, drag_margin: float)`

Sets the specified `Side`'s margin. See also `drag_bottom_margin`, `drag_top_margin`, `drag_left_margin`, and `drag_right_margin`.

### `set_limit(margin: int, limit: int)`

Sets the camera limit for the specified `Side`. See also `limit_bottom`, `limit_top`, `limit_left`, and `limit_right`.

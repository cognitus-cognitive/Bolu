# ScrollContainer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Container](class_container.md)

**A container used to provide scrollbars to a child control when needed.**

## Description

A container used to provide a child control with scrollbars when needed. Scrollbars will automatically be drawn at the right (for vertical) or bottom (for horizontal) and will enable dragging to move the viewable Control (and its children) within the ScrollContainer. Scrollbars will also automatically resize the grabber based on the `Control.custom_minimum_size` of the Control relative to the ScrollContainer.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `clip_contents` | `true` |
| [bool](class_bool.md) | `draw_focus_border` | `false` |
| [bool](class_bool.md) | `follow_focus` | `false` |
| [int](class_int.md) | `horizontal_scroll_mode` | `1` |
| [bool](class_bool.md) | `propagate_maximum_size` | `false` |
| [int](class_int.md) | `scroll_deadzone` | `0` |
| [int](class_int.md) | `scroll_hint_mode` | `0` |
| [int](class_int.md) | `scroll_horizontal` | `0` |
| [bool](class_bool.md) | `scroll_horizontal_by_default` | `false` |
| [float](class_float.md) | `scroll_horizontal_custom_step` | `-1.0` |
| [int](class_int.md) | `scroll_vertical` | `0` |
| [float](class_float.md) | `scroll_vertical_custom_step` | `-1.0` |
| [bool](class_bool.md) | `tile_scroll_hint` | `false` |
| [int](class_int.md) | `vertical_scroll_mode` | `1` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `ensure_control_visible(control: Control)` |
| [HScrollBar](class_hscrollbar.md) | `get_h_scroll_bar()` |
| [VScrollBar](class_vscrollbar.md) | `get_v_scroll_bar()` |

## Signals

- **`scroll_ended()`** — Emitted when scrolling stops when dragging the scrollable area *with a touch event*. This signal is *not* emitted when scrolling by dragging the scrollbar, scrolling with the mouse wheel or scrolling with keyboard/gamepad events.
				**Note:** This signal is only emitted on Android or iOS, or on desktop/web platforms when `ProjectSettings.input_devices/pointing/emulate_touch_from_mouse` is enabled.
- **`scroll_started()`** — Emitted when scrolling starts when dragging the scrollable area *with a touch event*. This signal is *not* emitted when scrolling by dragging the scrollbar, scrolling with the mouse wheel or scrolling with keyboard/gamepad events.
				**Note:** This signal is only emitted on Android or iOS, or on desktop/web platforms when `ProjectSettings.input_devices/pointing/emulate_touch_from_mouse` is enabled.

## Enumerations & Constants

- [ScrollMode] `SCROLL_MODE_DISABLED = 0` — Scrolling disabled, scrollbar will be invisible.
- [ScrollMode] `SCROLL_MODE_AUTO = 1` — Scrolling enabled, scrollbar will be visible only if necessary, i.e. container's content is bigger than the container.
- [ScrollMode] `SCROLL_MODE_SHOW_ALWAYS = 2` — Scrolling enabled, scrollbar will be always visible.
- [ScrollMode] `SCROLL_MODE_SHOW_NEVER = 3` — Scrolling enabled, scrollbar will be hidden.
- [ScrollMode] `SCROLL_MODE_RESERVE = 4` — Combines `SCROLL_MODE_AUTO` and `SCROLL_MODE_SHOW_ALWAYS`. The scrollbar is only visible if necessary, but the content size is adjusted as if it was always visible. It's useful for ensuring that content size stays the same regardless if the scrollbar is visible.
- [ScrollMode] `SCROLL_MODE_MAXIMIZE_FIRST = 5` — Behaves like `SCROLL_MODE_AUTO`, but makes the [ScrollContainer](class_scrollcontainer.md) report a minimum size based on its content (limited by `Control.custom_maximum_size` when set on the corresponding axis). This allows it to grow first and only start scrolling once constrained.
- [ScrollHintMode] `SCROLL_HINT_MODE_DISABLED = 0` — Scroll hints will never be shown.
- [ScrollHintMode] `SCROLL_HINT_MODE_ALL = 1` — Scroll hints will be shown at the top and bottom (if vertical), or left and right (if horizontal).
- [ScrollHintMode] `SCROLL_HINT_MODE_TOP_AND_LEFT = 2` — Scroll hints will be shown at the top (if vertical), or the left (if horizontal).
- [ScrollHintMode] `SCROLL_HINT_MODE_BOTTOM_AND_RIGHT = 3` — Scroll hints will be shown at the bottom (if horizontal), or the right (if horizontal).

## Property Descriptions

### `draw_focus_border` (`bool`)

If `true`, `focus` is drawn when the ScrollContainer or one of its descendant nodes is focused.

### `follow_focus` (`bool`)

If `true`, the ScrollContainer will automatically scroll to focused children (including indirect children) to make sure they are fully visible.

### `horizontal_scroll_mode` (`int`)

Controls whether horizontal scrollbar can be used and when it should be visible.

### `scroll_deadzone` (`int`)

Deadzone for touch scrolling. Lower deadzone makes the scrolling more sensitive.

### `scroll_hint_mode` (`int`)

The way which scroll hints (indicators that show that the content can still be scrolled in a certain direction) will be shown.
			**Note:** Hints won't be shown if the content can be scrolled both vertically and horizontally.

### `scroll_horizontal` (`int`)

The current horizontal scroll value.
			**Note:** If you are setting this value in the `Node._ready` function or earlier, it needs to be wrapped with `Object.set_deferred`, since scroll bar's `Range.max_value` is not initialized yet.
			
func _ready():
				set_deferred("scroll_horizontal", 600)

### `scroll_horizontal_by_default` (`bool`)

If `true`, the mouse wheel scrolls the view horizontally, and holding `Shift` scrolls vertically.
			If `false` (default), the mouse wheel scrolls the view vertically, and holding `Shift` scrolls horizontally.

### `scroll_horizontal_custom_step` (`float`)

Overrides the `ScrollBar.custom_step` used when clicking the internal scroll bar's horizontal increment and decrement buttons or when using arrow keys when the [ScrollBar](class_scrollbar.md) is focused.

### `scroll_vertical` (`int`)

The current vertical scroll value.
			**Note:** Setting it early needs to be deferred, just like in `scroll_horizontal`.
			
func _ready():
				set_deferred("scroll_vertical", 600)

### `scroll_vertical_custom_step` (`float`)

Overrides the `ScrollBar.custom_step` used when clicking the internal scroll bar's vertical increment and decrement buttons or when using arrow keys when the [ScrollBar](class_scrollbar.md) is focused.

### `tile_scroll_hint` (`bool`)

If `true`, the scroll hint texture will be tiled instead of stretched. See `scroll_hint_mode`.

### `vertical_scroll_mode` (`int`)

Controls whether vertical scrollbar can be used and when it should be visible.

## Method Descriptions

### `ensure_control_visible(control: Control)`

Ensures the given `control` is visible (must be a direct or indirect child of the ScrollContainer). Used by `follow_focus`.
				**Note:** This will not work on a node that was just added during the same frame. If you want to scroll to a newly added child, you must wait until the next frame using `SceneTree.process_frame`:
				
add_child(child_node)
				await get_tree().process_frame
				ensure_control_visible(child_node)

### `get_h_scroll_bar()`

Returns the horizontal scrollbar [HScrollBar](class_hscrollbar.md) of this [ScrollContainer](class_scrollcontainer.md).
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to disable or hide a scrollbar, you can use `horizontal_scroll_mode`.

### `get_v_scroll_bar()`

Returns the vertical scrollbar [VScrollBar](class_vscrollbar.md) of this [ScrollContainer](class_scrollcontainer.md).
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to disable or hide a scrollbar, you can use `vertical_scroll_mode`.

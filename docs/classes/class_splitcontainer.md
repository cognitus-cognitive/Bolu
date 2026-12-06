# SplitContainer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Container](class_container.md)

**A container that arranges child controls horizontally or vertically and provides grabbers for adjusting the split ratios between them.**

## Description

A container that arranges child controls horizontally or vertically and creates grabbers between them. The grabbers can be dragged around to change the size relations between the child controls.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `collapsed` | `false` |
| [bool](class_bool.md) | `drag_area_highlight_in_editor` | `false` |
| [int](class_int.md) | `drag_area_margin_begin` | `0` |
| [int](class_int.md) | `drag_area_margin_end` | `0` |
| [int](class_int.md) | `drag_area_offset` | `0` |
| [bool](class_bool.md) | `drag_nested_intersections` | `false` |
| [int](class_int.md) | `dragger_visibility` | `0` |
| [bool](class_bool.md) | `dragging_enabled` | `true` |
| [int](class_int.md) | `split_offset` | `0` |
| [PackedInt32Array](class_packedint32array.md) | `split_offsets` | `PackedInt32Array(0)` |
| [bool](class_bool.md) | `touch_dragger_enabled` | `false` |
| [bool](class_bool.md) | `vertical` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `clamp_split_offset(priority_index: int = 0)` |
| [Control](class_control.md) | `get_drag_area_control()` |
| `Control[]` | `get_drag_area_controls()` |

## Signals

- **`drag_ended()`** — Emitted when the user ends dragging.
- **`drag_started()`** — Emitted when the user starts dragging.
- **`dragged(offset: int)`** — Emitted when any dragger is dragged by user.

## Enumerations & Constants

- [DraggerVisibility] `DRAGGER_VISIBLE = 0` — The split dragger icon is always visible when `autohide` is `false`, otherwise visible only when the cursor hovers it.
			The size of the grabber icon determines the minimum `separation`.
			The dragger icon is automatically hidden if the length of the grabber icon is longer than the split bar.
- [DraggerVisibility] `DRAGGER_HIDDEN = 1` — The split dragger icon is never visible regardless of the value of `autohide`.
			The size of the grabber icon determines the minimum `separation`.
- [DraggerVisibility] `DRAGGER_HIDDEN_COLLAPSED = 2` — The split dragger icon is not visible, and the split bar is collapsed to zero thickness.

## Property Descriptions

### `collapsed` (`bool`)

If `true`, the draggers will be disabled and the children will be sized as if all `split_offsets` were `0`.

### `drag_area_highlight_in_editor` (`bool`)

Highlights the drag area [Rect2](class_rect2.md) so you can see where it is during development. The drag area is gold if `dragging_enabled` is `true`, and red if `false`.

### `drag_area_margin_begin` (`int`)

Reduces the size of the drag area and split bar `split_bar_background` at the beginning of the container.

### `drag_area_margin_end` (`int`)

Reduces the size of the drag area and split bar `split_bar_background` at the end of the container.

### `drag_area_offset` (`int`)

Shifts the drag area in the axis of the container to prevent the drag area from overlapping the [ScrollBar](class_scrollbar.md) or other selectable [Control](class_control.md) of a child node.

### `drag_nested_intersections` (`bool`)

Adds extra draggers at the intersection of the draggers of two SplitContainers to allow dragging both at once. This must be set to `true` for both SplitContainers, and one needs to be a descendant of the other. They also must be orthogonal (their `vertical` are different) and the descendant must be next to at least one of the ancestor's draggers (within `minimum_grab_thickness`).

### `dragger_visibility` (`int`)

Determines the dragger's visibility. This property does not determine whether dragging is enabled or not. Use `dragging_enabled` for that.

### `dragging_enabled` (`bool`)

Enables or disables split dragging.

### `split_offset` (`int`)

The first element of `split_offsets`.

### `split_offsets` (`PackedInt32Array`)

Offsets for each dragger in pixels. Each one is the offset of the split between the [Control](class_control.md) nodes before and after the dragger, with `0` being the default position. The default position is based on the [Control](class_control.md) nodes expand flags and minimum sizes. See `Control.size_flags_horizontal`, `Control.size_flags_vertical`, and `Control.size_flags_stretch_ratio`.
			If none of the [Control](class_control.md) nodes before the dragger are expanded, the default position will be at the start of the [SplitContainer](class_splitcontainer.md). If none of the [Control](class_control.md) nodes after the dragger are expanded, the default position will be at the end of the [SplitContainer](class_splitcontainer.md). If the dragger is in between expanded [Control](class_control.md) nodes, the default position will be in the middle, based on the `Control.size_flags_stretch_ratio`s and minimum sizes.
			**Note:** If the split offsets cause [Control](class_control.md) nodes to overlap, the first split will take priority when resolving the positions.

### `touch_dragger_enabled` (`bool`)

If `true`, a touch-friendly drag handle will be enabled for better usability on smaller screens. Unlike the standard grabber, this drag handle overlaps the [SplitContainer](class_splitcontainer.md)'s children and does not affect their minimum separation. The standard grabber will no longer be drawn when this option is enabled.

### `vertical` (`bool`)

If `true`, the [SplitContainer](class_splitcontainer.md) will arrange its children vertically, rather than horizontally.
			Can't be changed when using [HSplitContainer](class_hsplitcontainer.md) and [VSplitContainer](class_vsplitcontainer.md).

## Method Descriptions

### `clamp_split_offset(priority_index: int = 0)`

Clamps the `split_offsets` values to ensure they are within valid ranges and do not overlap with each other. When overlaps occur, this method prioritizes one split offset (at index `priority_index`) by clamping any overlapping split offsets to it.

### `get_drag_area_control()`

Returns the drag area [Control](class_control.md). For example, you can move a pre-configured button into the drag area [Control](class_control.md) so that it rides along with the split bar. Try setting the [Button](class_button.md) anchors to `center` prior to the `reparent()` call.
				
$BarnacleButton.reparent($SplitContainer.get_drag_area_control())

				**Note:** The drag area [Control](class_control.md) is drawn over the [SplitContainer](class_splitcontainer.md)'s children, so [CanvasItem](class_canvasitem.md) draw objects called from the [Control](class_control.md) and children added to the [Control](class_control.md) will also appear over the [SplitContainer](class_splitcontainer.md)'s children. Try setting `Control.mouse_filter` of custom children to `Control.MOUSE_FILTER_IGNORE` to prevent blocking the mouse from dragging if desired.
				**Warning:** This is a required internal node, removing and freeing it may cause a crash.

### `get_drag_area_controls()`

Returns an [Array](class_array.md) of the drag area [Control](class_control.md)s. These are the interactable [Control](class_control.md) nodes between each child. For example, this can be used to add a pre-configured button to a drag area [Control](class_control.md) so that it rides along with the split bar. Try setting the [Button](class_button.md) anchors to `center` prior to the `Node.reparent` call.
				
$BarnacleButton.reparent($SplitContainer.get_drag_area_controls()`0`)

				**Note:** The drag area [Control](class_control.md)s are drawn over the [SplitContainer](class_splitcontainer.md)'s children, so [CanvasItem](class_canvasitem.md) draw objects called from a drag area and children added to it will also appear over the [SplitContainer](class_splitcontainer.md)'s children. Try setting `Control.mouse_filter` of custom children to `Control.MOUSE_FILTER_IGNORE` to prevent blocking the mouse from dragging if desired.
				**Warning:** These are required internal nodes, removing or freeing them may cause a crash.

# GraphElement

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Container](class_container.md)

**A container that represents a basic element that can be placed inside a [GraphEdit](class_graphedit.md) control.**

## Description

[GraphElement](class_graphelement.md) allows to create custom elements for a [GraphEdit](class_graphedit.md) graph. By default such elements can be selected, resized, and repositioned, but they cannot be connected. For a graph element that allows for connections see [GraphNode](class_graphnode.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `draggable` | `true` |
| [Vector2](class_vector2.md) | `position_offset` | `Vector2(0, 0)` |
| [bool](class_bool.md) | `resizable` | `false` |
| [bool](class_bool.md) | `scaling_menus` | `false` |
| [bool](class_bool.md) | `selectable` | `true` |
| [bool](class_bool.md) | `selected` | `false` |

## Signals

- **`delete_request()`** — Emitted when removing the GraphElement is requested.
- **`dragged(from: Vector2, to: Vector2)`** — Emitted when the GraphElement is dragged.
- **`node_deselected()`** — Emitted when the GraphElement is deselected.
- **`node_selected()`** — Emitted when the GraphElement is selected.
- **`position_offset_changed()`** — Emitted when the GraphElement is moved.
- **`raise_request()`** — Emitted when displaying the GraphElement over other ones is requested. Happens on focusing (clicking into) the GraphElement.
- **`resize_end(new_size: Vector2)`** — Emitted when releasing the mouse button after dragging the resizer handle (see `resizable`).
- **`resize_request(new_size: Vector2)`** — Emitted when resizing the GraphElement is requested. Happens on dragging the resizer handle (see `resizable`).

## Property Descriptions

### `draggable` (`bool`)

If `true`, the user can drag the GraphElement.

### `position_offset` (`Vector2`)

The offset of the GraphElement, relative to the scroll offset of the [GraphEdit](class_graphedit.md).

### `resizable` (`bool`)

If `true`, the user can resize the GraphElement.
			**Note:** Dragging the handle will only emit the `resize_request` and `resize_end` signals, the GraphElement needs to be resized manually.

### `scaling_menus` (`bool`)

If `true`, [PopupMenu](class_popupmenu.md)s that are descendants of the GraphElement are scaled with the [GraphEdit](class_graphedit.md) zoom.

### `selectable` (`bool`)

If `true`, the user can select the GraphElement.

### `selected` (`bool`)

If `true`, the GraphElement is selected.

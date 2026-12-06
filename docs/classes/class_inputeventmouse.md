# InputEventMouse

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [InputEventWithModifiers](class_inputeventwithmodifiers.md)

**Base input event type for mouse events.**

## Description

Stores general information about mouse events.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `button_mask` | `0` |
| [int](class_int.md) | `device` | `32` |
| [Vector2](class_vector2.md) | `global_position` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `position` | `Vector2(0, 0)` |

## Property Descriptions

### `button_mask` (`int`)

The mouse button mask identifier, one of or a bitwise combination of the `MouseButton` button masks.

### `global_position` (`Vector2`)

When received in `Node._input` or `Node._unhandled_input`, returns the mouse's position in the root [Viewport](class_viewport.md) using the coordinate system of the root [Viewport](class_viewport.md).
			When received in `Control._gui_input`, returns the mouse's position in the [CanvasLayer](class_canvaslayer.md) that the [Control](class_control.md) is in using the coordinate system of the [CanvasLayer](class_canvaslayer.md).

### `position` (`Vector2`)

When received in `Node._input` or `Node._unhandled_input`, returns the mouse's position in the [Viewport](class_viewport.md) this [Node](class_node.md) is in using the coordinate system of this [Viewport](class_viewport.md).
			When received in `Control._gui_input`, returns the mouse's position in the [Control](class_control.md) using the local coordinate system of the [Control](class_control.md).

# InputEventGesture

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [InputEventWithModifiers](class_inputeventwithmodifiers.md)

**Abstract base class for touch gestures.**

## Description

InputEventGestures are sent when a user performs a supported gesture on a touch screen. Gestures can't be emulated using mouse, because they typically require multi-touch.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `device` | `0` |
| [Vector2](class_vector2.md) | `position` | `Vector2(0, 0)` |

## Property Descriptions

### `position` (`Vector2`)

The local gesture position relative to the [Viewport](class_viewport.md). If used in `Control._gui_input`, the position is relative to the current [Control](class_control.md) that received this gesture.

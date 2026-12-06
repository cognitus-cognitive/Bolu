# InputEventScreenTouch

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [InputEventFromWindow](class_inputeventfromwindow.md)

**Represents a screen touch event.**

## Description

Stores information about multi-touch press/release input events. Supports touch press, touch release and `index` for multi-touch count and order.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `canceled` | `false` |
| [bool](class_bool.md) | `double_tap` | `false` |
| [int](class_int.md) | `index` | `0` |
| [Vector2](class_vector2.md) | `position` | `Vector2(0, 0)` |
| [bool](class_bool.md) | `pressed` | `false` |

## Property Descriptions

### `canceled` (`bool`)

If `true`, the touch event has been canceled.

### `double_tap` (`bool`)

If `true`, the touch's state is a double tap.

### `index` (`int`)

The touch index in the case of a multi-touch event. One index = one finger.

### `position` (`Vector2`)

The touch position in the viewport the node is in, using the coordinate system of this viewport.

### `pressed` (`bool`)

If `true`, the touch's state is pressed. If `false`, the touch's state is released.

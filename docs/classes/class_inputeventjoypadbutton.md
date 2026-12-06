# InputEventJoypadButton

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [InputEvent](class_inputevent.md)

**Represents a gamepad button being pressed or released.**

## Description

Input event type for gamepad buttons. For gamepad analog sticks and joysticks, see [InputEventJoypadMotion](class_inputeventjoypadmotion.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `button_index` | `0` |
| [bool](class_bool.md) | `pressed` | `false` |
| [float](class_float.md) | `pressure` | `0.0` |

## Property Descriptions

### `button_index` (`int`)

Button identifier. One of the `JoyButton` button constants.

### `pressed` (`bool`)

If `true`, the button's state is pressed. If `false`, the button's state is released.

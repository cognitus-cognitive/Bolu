# InputEventJoypadMotion

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [InputEvent](class_inputevent.md)

**Represents axis motions (such as joystick or analog triggers) from a gamepad.**

## Description

Stores information about joystick motions. One [InputEventJoypadMotion](class_inputeventjoypadmotion.md) represents one axis at a time. For gamepad buttons, see [InputEventJoypadButton](class_inputeventjoypadbutton.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `axis` | `0` |
| [float](class_float.md) | `axis_value` | `0.0` |

## Property Descriptions

### `axis` (`int`)

Axis identifier.

### `axis_value` (`float`)

Current position of the joystick on the given axis. The value ranges from `-1.0` to `1.0`. A value of `0` means the axis is in its resting position.

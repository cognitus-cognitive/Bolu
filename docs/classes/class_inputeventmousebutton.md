# InputEventMouseButton

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [InputEventMouse](class_inputeventmouse.md)

**Represents a mouse button being pressed or released.**

## Description

Stores information about mouse click events. See `Node._input`.
		**Note:** On Wear OS devices, rotary input is mapped to `MOUSE_BUTTON_WHEEL_UP` and `MOUSE_BUTTON_WHEEL_DOWN`. This can be changed to `MOUSE_BUTTON_WHEEL_LEFT` and `MOUSE_BUTTON_WHEEL_RIGHT` with the `ProjectSettings.input_devices/pointing/android/rotary_input_scroll_axis` setting.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `button_index` | `0` |
| [bool](class_bool.md) | `canceled` | `false` |
| [bool](class_bool.md) | `double_click` | `false` |
| [float](class_float.md) | `factor` | `1.0` |
| [bool](class_bool.md) | `pressed` | `false` |

## Property Descriptions

### `button_index` (`int`)

The mouse button identifier, one of the `MouseButton` button or button wheel constants.

### `canceled` (`bool`)

If `true`, the mouse button event has been canceled.

### `double_click` (`bool`)

If `true`, the mouse button's state is a double-click.

### `factor` (`float`)

The amount (or delta) of the event. When used for high-precision scroll events, this indicates the scroll amount (vertical or horizontal). This is only supported on some platforms; the reported sensitivity varies depending on the platform. May be `0` if not supported.

### `pressed` (`bool`)

If `true`, the mouse button's state is pressed. If `false`, the mouse button's state is released.

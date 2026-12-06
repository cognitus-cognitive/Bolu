# InputEventWithModifiers

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [InputEventFromWindow](class_inputeventfromwindow.md)

**Abstract base class for input events affected by modifier keys like `Shift` and `Alt`.**

## Description

Stores information about mouse, keyboard, and touch gesture input events. This includes information about which modifier keys are pressed, such as `Shift` or `Alt`. See `Node._input`.
		**Note:** Modifier keys are considered modifiers only when used in combination with another key. As a result, their corresponding member variables, such as `ctrl_pressed`, will return `false` if the key is pressed on its own.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `alt_pressed` | `false` |
| [bool](class_bool.md) | `command_or_control_autoremap` | `false` |
| [bool](class_bool.md) | `ctrl_pressed` | `false` |
| [int](class_int.md) | `device` | `16` |
| [bool](class_bool.md) | `meta_pressed` | `false` |
| [bool](class_bool.md) | `shift_pressed` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_modifiers_mask() const` |
| [bool](class_bool.md) | `is_command_or_control_pressed() const` |

## Property Descriptions

### `alt_pressed` (`bool`)

State of the `Alt` modifier.

### `command_or_control_autoremap` (`bool`)

Automatically use `Meta` (`Cmd`) on macOS and `Ctrl` on other platforms. If `true`, `ctrl_pressed` and `meta_pressed` cannot be set.

### `ctrl_pressed` (`bool`)

State of the `Ctrl` modifier.

### `meta_pressed` (`bool`)

State of the `Meta` modifier. On Windows and Linux, this represents the Windows key (sometimes called "meta" or "super" on Linux). On macOS, this represents the Command key.

### `shift_pressed` (`bool`)

State of the `Shift` modifier.

## Method Descriptions

### `get_modifiers_mask() const`

Returns the keycode combination of modifier keys.

### `is_command_or_control_pressed() const`

On macOS, returns `true` if `Meta` (`Cmd`) is pressed.
				On other platforms, returns `true` if `Ctrl` is pressed.

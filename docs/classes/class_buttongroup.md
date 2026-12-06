# ButtonGroup

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A group of buttons that doesn't allow more than one button to be pressed at a time.**

## Description

A group of [BaseButton](class_basebutton.md)-derived buttons. The buttons in a [ButtonGroup](class_buttongroup.md) are treated like radio buttons: No more than one button can be pressed at a time. Some types of buttons (such as [CheckBox](class_checkbox.md)) may have a special appearance in this state.
		Every member of a [ButtonGroup](class_buttongroup.md) should have `BaseButton.toggle_mode` set to `true`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `allow_unpress` | `false` |
| [bool](class_bool.md) | `resource_local_to_scene` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| `BaseButton[]` | `get_buttons()` |
| [BaseButton](class_basebutton.md) | `get_pressed_button()` |

## Signals

- **`pressed(button: BaseButton)`** — Emitted when one of the buttons of the group is pressed.

## Property Descriptions

### `allow_unpress` (`bool`)

If `true`, it is possible to unpress all buttons in this [ButtonGroup](class_buttongroup.md).

## Method Descriptions

### `get_buttons()`

Returns an [Array](class_array.md) of [Button](class_button.md)s who have this as their [ButtonGroup](class_buttongroup.md) (see `BaseButton.button_group`).

### `get_pressed_button()`

Returns the current pressed button.

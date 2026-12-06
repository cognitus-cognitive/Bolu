# CheckBox

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Button](class_button.md)

**A button that represents a binary choice.**

## Description

[CheckBox](class_checkbox.md) allows the user to choose one of only two possible options. It's similar to [CheckButton](class_checkbutton.md) in functionality, but it has a different appearance. To follow established UX patterns, it's recommended to use [CheckBox](class_checkbox.md) when toggling it has **no** immediate effect on something. For example, it could be used when toggling it will only do something once a confirmation button is pressed.
		See also [BaseButton](class_basebutton.md) which contains common properties and methods associated with this node.
		When `BaseButton.button_group` specifies a [ButtonGroup](class_buttongroup.md), [CheckBox](class_checkbox.md) changes its appearance to that of a radio button and uses the various `radio_*` theme properties.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `alignment` | `0` |
| [bool](class_bool.md) | `toggle_mode` | `true` |

## Property Descriptions

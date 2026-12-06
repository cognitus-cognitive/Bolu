# ColorPickerButton

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Button](class_button.md)

**A button that brings up a [ColorPicker](class_colorpicker.md) when pressed.**

## Description

Encapsulates a [ColorPicker](class_colorpicker.md), making it accessible by pressing a button. Pressing the button will toggle the [ColorPicker](class_colorpicker.md)'s visibility.
		See also [BaseButton](class_basebutton.md) which contains common properties and methods associated with this node.
		**Note:** By default, the button may not be wide enough for the color preview swatch to be visible. Make sure to set `Control.custom_minimum_size` to a big enough value to give the button enough space.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Color](class_color.md) | `color` | `Color(0, 0, 0, 1)` |
| [bool](class_bool.md) | `edit_alpha` | `true` |
| [bool](class_bool.md) | `edit_intensity` | `true` |
| [bool](class_bool.md) | `toggle_mode` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| [ColorPicker](class_colorpicker.md) | `get_picker()` |
| [PopupPanel](class_popuppanel.md) | `get_popup()` |

## Signals

- **`color_changed(color: Color)`** — Emitted when the color changes.
- **`picker_created()`** — Emitted when the [ColorPicker](class_colorpicker.md) is created (the button is pressed for the first time).
- **`popup_closed()`** — Emitted when the [ColorPicker](class_colorpicker.md) is closed.

## Property Descriptions

### `color` (`Color`)

The currently selected color.

### `edit_alpha` (`bool`)

If `true`, the alpha channel in the displayed [ColorPicker](class_colorpicker.md) will be visible.

### `edit_intensity` (`bool`)

If `true`, the intensity slider in the displayed [ColorPicker](class_colorpicker.md) will be visible.

## Method Descriptions

### `get_picker()`

Returns the [ColorPicker](class_colorpicker.md) that this node toggles.
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `CanvasItem.visible` property.

### `get_popup()`

Returns the control's [PopupPanel](class_popuppanel.md) which allows you to connect to popup signals. This allows you to handle events when the ColorPicker is shown or hidden.
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `Window.visible` property.

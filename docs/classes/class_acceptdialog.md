# AcceptDialog

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Window](class_window.md)

**A base dialog used for user notification.**

## Description

The default use of [AcceptDialog](class_acceptdialog.md) is to allow it to only be accepted or closed, with the same result. However, the `confirmed` and `canceled` signals allow to make the two actions different, and the `add_button` method allows to add custom buttons and actions.
		**Note:** [AcceptDialog](class_acceptdialog.md) is invisible by default. To make it visible, call one of the `popup_*` methods from [Window](class_window.md) on the node, such as `Window.popup_centered_clamped`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `dialog_autowrap` | `false` |
| [bool](class_bool.md) | `dialog_close_on_escape` | `true` |
| [bool](class_bool.md) | `dialog_hide_on_ok` | `true` |
| [String](class_string.md) | `dialog_text` | `""` |
| [bool](class_bool.md) | `exclusive` | `true` |
| [bool](class_bool.md) | `keep_title_visible` | `true` |
| [bool](class_bool.md) | `maximize_disabled` | `true` |
| [bool](class_bool.md) | `minimize_disabled` | `true` |
| [String](class_string.md) | `ok_button_text` | `""` |
| [String](class_string.md) | `title` | `"Alert!"` |
| [bool](class_bool.md) | `transient` | `true` |
| [bool](class_bool.md) | `visible` | `false` |
| [bool](class_bool.md) | `wrap_controls` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Button](class_button.md) | `add_button(text: String, right: bool = false, action: String = "")` |
| [Button](class_button.md) | `add_cancel_button(name: String)` |
| [Label](class_label.md) | `get_label()` |
| [Button](class_button.md) | `get_ok_button()` |
| `void` | `register_text_enter(line_edit: LineEdit)` |
| `void` | `remove_button(button: Button)` |

## Signals

- **`canceled()`** — Emitted when the dialog is closed or the button created with `add_cancel_button` is pressed.
- **`confirmed()`** — Emitted when the dialog is accepted, i.e. the OK button is pressed.
- **`custom_action(action: StringName)`** — Emitted when a custom button with an action is pressed. See `add_button`.

## Property Descriptions

### `dialog_autowrap` (`bool`)

Sets autowrapping for the text in the dialog.

### `dialog_close_on_escape` (`bool`)

If `true`, the dialog will be hidden when the `ui_close_dialog` action is pressed (by default, this action is bound to `Escape`, or `Cmd + W` on macOS).

### `dialog_hide_on_ok` (`bool`)

If `true`, the dialog is hidden when the OK button is pressed. You can set it to `false` if you want to do e.g. input validation when receiving the `confirmed` signal, and handle hiding the dialog in your own logic.
			**Note:** Some nodes derived from this class can have a different default value, and potentially their own built-in logic overriding this setting. For example [FileDialog](class_filedialog.md) defaults to `false`, and has its own input validation code that is called when you press OK, which eventually hides the dialog if the input is valid. As such, this property can't be used in [FileDialog](class_filedialog.md) to disable hiding the dialog when pressing OK.

### `dialog_text` (`String`)

The text displayed by the dialog.

### `ok_button_text` (`String`)

The text displayed by the OK button (see `get_ok_button`). If empty, a default text will be used.

## Method Descriptions

### `add_button(text: String, right: bool = false, action: String = "")`

Adds a button with label `text` and a custom `action` to the dialog and returns the created button.
				If `action` is not empty, pressing the button will emit the `custom_action` signal with the specified action string.
				If `true`, `right` will place the button to the right of any sibling buttons.
				You can use `remove_button` method to remove a button created with this method from the dialog.

### `add_cancel_button(name: String)`

Adds a button with label `name` and a cancel action to the dialog and returns the created button.
				You can use `remove_button` method to remove a button created with this method from the dialog.

### `get_label()`

Returns the label used for built-in text.
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `CanvasItem.visible` property.

### `get_ok_button()`

Returns the OK [Button](class_button.md) instance.
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `CanvasItem.visible` property.

### `register_text_enter(line_edit: LineEdit)`

Registers a [LineEdit](class_lineedit.md) in the dialog. When the enter key is pressed, the dialog will be accepted.

### `remove_button(button: Button)`

Removes the `button` from the dialog. Does NOT free the `button`. The `button` must be a [Button](class_button.md) added with `add_button` or `add_cancel_button` method. After removal, pressing the `button` will no longer emit this dialog's `custom_action` or `canceled` signals.

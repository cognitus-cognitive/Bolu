# ConfirmationDialog

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AcceptDialog](class_acceptdialog.md)

**A dialog used for confirmation of actions.**

## Description

A dialog used for confirmation of actions. This window is similar to [AcceptDialog](class_acceptdialog.md), but pressing its Cancel button can have a different outcome from pressing the OK button. The order of the two buttons varies depending on the host OS.
		To get cancel action, you can use:
		

```gdscript
get_cancel_button().pressed.connect(_on_canceled)
```

		
```csharp
GetCancelButton().Pressed += OnCanceled;
```

		**Note:** [AcceptDialog](class_acceptdialog.md) is invisible by default. To make it visible, call one of the `popup_*` methods from [Window](class_window.md) on the node, such as `Window.popup_centered_clamped`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `cancel_button_text` | `"Cancel"` |
| [Vector2i](class_vector2i.md) | `min_size` | `Vector2i(200, 70)` |
| [Vector2i](class_vector2i.md) | `size` | `Vector2i(200, 100)` |
| [String](class_string.md) | `title` | `"Please Confirm..."` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Button](class_button.md) | `get_cancel_button()` |

## Property Descriptions

### `cancel_button_text` (`String`)

The text displayed by the cancel button (see `get_cancel_button`).

## Method Descriptions

### `get_cancel_button()`

Returns the cancel button.
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `CanvasItem.visible` property.

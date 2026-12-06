# SpinBox

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Range](class_range.md)

**An input field for numbers.**

## Description

[SpinBox](class_spinbox.md) is a numerical input text field. It allows entering integers and floating-point numbers. The [SpinBox](class_spinbox.md) also has up and down buttons that can be clicked to increase or decrease the value. The value can also be changed by dragging the mouse up or down over the [SpinBox](class_spinbox.md)'s arrows.
		Additionally, mathematical expressions can be entered. These are evaluated when the user presses `Enter` while editing the [SpinBox](class_spinbox.md)'s text field. This uses the [Expression](class_expression.md) class to parse and evaluate the expression. The result of the expression is then set as the value of the [SpinBox](class_spinbox.md). Some examples of valid expressions are `5 + 2 * 3`, `pow(2, 4)`, and `PI + sin(0.5)`. Expressions are case-sensitive.
		**Example:** Create a [SpinBox](class_spinbox.md), disable its context menu and set its text alignment to right.
		

```gdscript
var spin_box = SpinBox.new()
		add_child(spin_box)
		var line_edit = spin_box.get_line_edit()
		line_edit.context_menu_enabled = false
		spin_box.horizontal_alignment = LineEdit.HORIZONTAL_ALIGNMENT_RIGHT
```

		
```csharp
var spinBox = new SpinBox();
		AddChild(spinBox);
		var lineEdit = spinBox.GetLineEdit();
		lineEdit.ContextMenuEnabled = false;
		spinBox.AlignHorizontal = LineEdit.HorizontalAlignEnum.Right;
```

		See [Range](class_range.md) class for more options over the [SpinBox](class_spinbox.md).
		**Note:** With the [SpinBox](class_spinbox.md)'s context menu disabled, you can right-click the bottom half of the spinbox to set the value to its minimum, while right-clicking the top half sets the value to its maximum.
		**Note:** [SpinBox](class_spinbox.md) relies on an underlying [LineEdit](class_lineedit.md) node. To theme a [SpinBox](class_spinbox.md)'s background, add theme items for [LineEdit](class_lineedit.md) and customize them. The [LineEdit](class_lineedit.md) has the `SpinBoxInnerLineEdit` theme variation, so that you can give it a distinct appearance from regular [LineEdit](class_lineedit.md)s.
		**Note:** If you want to implement drag and drop for the underlying [LineEdit](class_lineedit.md), you can use `Control.set_drag_forwarding` on the node returned by `get_line_edit`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `alignment` | `0` |
| [bool](class_bool.md) | `custom_arrow_round` | `false` |
| [float](class_float.md) | `custom_arrow_step` | `0.0` |
| [bool](class_bool.md) | `editable` | `true` |
| [String](class_string.md) | `prefix` | `""` |
| [bool](class_bool.md) | `select_all_on_focus` | `false` |
| [int](class_int.md) | `size_flags_vertical` | `1` |
| [float](class_float.md) | `step` | `1.0` |
| [String](class_string.md) | `suffix` | `""` |
| [bool](class_bool.md) | `update_on_text_changed` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `apply()` |
| [LineEdit](class_lineedit.md) | `get_line_edit()` |

## Property Descriptions

### `alignment` (`int`)

Changes the alignment of the underlying [LineEdit](class_lineedit.md).

### `custom_arrow_round` (`bool`)

If `true`, the value will be rounded to a multiple of `custom_arrow_step` when interacting with the arrow buttons. Otherwise, increments the value by `custom_arrow_step` and then rounds it according to `Range.step`.

### `custom_arrow_step` (`float`)

If not `0`, sets the step when interacting with the arrow buttons of the [SpinBox](class_spinbox.md).
			**Note:** `Range.value` will still be rounded to a multiple of `Range.step`.

### `editable` (`bool`)

If `true`, the [SpinBox](class_spinbox.md) will be editable. Otherwise, it will be read only.

### `prefix` (`String`)

Adds the specified prefix string before the numerical value of the [SpinBox](class_spinbox.md).

### `select_all_on_focus` (`bool`)

If `true`, the [SpinBox](class_spinbox.md) will select the whole text when the [LineEdit](class_lineedit.md) gains focus. Clicking the up and down arrows won't trigger this behavior.

### `suffix` (`String`)

Adds the specified suffix string after the numerical value of the [SpinBox](class_spinbox.md).

### `update_on_text_changed` (`bool`)

Sets the value of the [Range](class_range.md) for this [SpinBox](class_spinbox.md) when the [LineEdit](class_lineedit.md) text is *changed* instead of *submitted*. See `LineEdit.text_changed` and `LineEdit.text_submitted`.
			**Note:** If set to `true`, this will interfere with entering mathematical expressions in the [SpinBox](class_spinbox.md). The [SpinBox](class_spinbox.md) will try to evaluate the expression as you type, which means symbols like a trailing `+` are removed immediately by the expression being evaluated.

## Method Descriptions

### `apply()`

Applies the current value of this [SpinBox](class_spinbox.md). This is equivalent to pressing `Enter` while editing the [LineEdit](class_lineedit.md) used by the [SpinBox](class_spinbox.md). This will cause `LineEdit.text_submitted` to be emitted and its currently contained expression to be evaluated.

### `get_line_edit()`

Returns the [LineEdit](class_lineedit.md) instance from this [SpinBox](class_spinbox.md). You can use it to access properties and methods of [LineEdit](class_lineedit.md).
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `CanvasItem.visible` property.

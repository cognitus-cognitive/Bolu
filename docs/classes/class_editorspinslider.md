# EditorSpinSlider

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Range](class_range.md)

**Bolu editor's control for editing numeric values.**

## Description

This [Control](class_control.md) node is used in the editor's Inspector dock to allow editing of numeric values. Can be used with [EditorInspectorPlugin](class_editorinspectorplugin.md) to recreate the same behavior.
		If the `Range.step` value is `1`, the [EditorSpinSlider](class_editorspinslider.md) will display up/down arrows, similar to [SpinBox](class_spinbox.md). If the `Range.step` value is not `1`, a slider will be displayed instead.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `control_state` | `0` |
| [bool](class_bool.md) | `deferred_drag_mode` | `false` |
| [bool](class_bool.md) | `editing_integer` | `false` |
| [bool](class_bool.md) | `flat` | `false` |
| [int](class_int.md) | `focus_mode` | `2` |
| [bool](class_bool.md) | `hide_slider` | `false` |
| [String](class_string.md) | `label` | `""` |
| [bool](class_bool.md) | `read_only` | `false` |
| [int](class_int.md) | `size_flags_vertical` | `1` |
| [float](class_float.md) | `step` | `1.0` |
| [String](class_string.md) | `suffix` | `""` |

## Signals

- **`grabbed()`** — Emitted when the spinner/slider is grabbed.
- **`ungrabbed()`** — Emitted when the spinner/slider is ungrabbed.
- **`updown_pressed()`** — Emitted when the updown button is pressed.
- **`value_focus_entered()`** — Emitted when the value form gains focus.
- **`value_focus_exited()`** — Emitted when the value form loses focus.

## Enumerations & Constants

- [ControlState] `CONTROL_STATE_DEFAULT = 0` — The type of control used will depend on the value of `editing_integer`. Up-down arrows if `true`, a slider if `false`.
- [ControlState] `CONTROL_STATE_PREFER_SLIDER = 1` — A slider will always be used, even if `editing_integer` is enabled.
- [ControlState] `CONTROL_STATE_HIDE = 2` — Neither the up-down arrows nor the slider will be shown.

## Property Descriptions

### `control_state` (`int`)

The state in which the control used to manipulate the value will be.

### `deferred_drag_mode` (`bool`)

If `true`, changing via dragging is applied only at the end of the input (for example, when the user releases a mouse button).

### `editing_integer` (`bool`)

If `true`, the [EditorSpinSlider](class_editorspinslider.md) is considered to be editing an integer value. If `false`, the [EditorSpinSlider](class_editorspinslider.md) is considered to be editing a floating-point value. This is used to determine whether a slider should be drawn by default. The slider is only drawn for floats; integers use up-down arrows similar to [SpinBox](class_spinbox.md) instead, unless `control_state` is set to `CONTROL_STATE_PREFER_SLIDER`. It will also use `EditorSettings.interface/inspector/integer_drag_speed` instead of `EditorSettings.interface/inspector/float_drag_speed` if the slider is available.

### `flat` (`bool`)

If `true`, the slider will not draw background.

### `hide_slider` (`bool`)

If `true`, the slider and up/down arrows are hidden.

### `label` (`String`)

The text that displays to the left of the value.

### `read_only` (`bool`)

If `true`, the slider can't be interacted with.

### `suffix` (`String`)

The suffix to display after the value (in a faded color). This should generally be a plural word. You may have to use an abbreviation if the suffix is too long to be displayed.

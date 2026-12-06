# Range

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Control](class_control.md)

**Abstract base class for controls that represent a number within a range.**

## Description

Range is an abstract base class for controls that represent a number within a range, using a configured `step` and `page` size. See e.g. [ScrollBar](class_scrollbar.md) and [Slider](class_slider.md) for examples of higher-level nodes using Range.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `allow_greater` | `false` |
| [bool](class_bool.md) | `allow_lesser` | `false` |
| [bool](class_bool.md) | `exp_edit` | `false` |
| [float](class_float.md) | `max_value` | `100.0` |
| [float](class_float.md) | `min_value` | `0.0` |
| [float](class_float.md) | `page` | `0.0` |
| [float](class_float.md) | `ratio` | `—` |
| [bool](class_bool.md) | `rounded` | `false` |
| [int](class_int.md) | `size_flags_vertical` | `0` |
| [float](class_float.md) | `step` | `0.01` |
| [float](class_float.md) | `value` | `0.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_value_changed(new_value: float) virtual` |
| `void` | `set_value_no_signal(value: float)` |
| `void` | `share(with: Node)` |
| `void` | `unshare()` |

## Signals

- **`changed()`** — Emitted when `min_value`, `max_value`, `page`, or `step` change.
- **`value_changed(value: float)`** — Emitted when `value` changes. When used on a [Slider](class_slider.md), this is called continuously while dragging (potentially every frame). If you are performing an expensive operation in a function connected to `value_changed`, consider using a *debouncing* [Timer](class_timer.md) to call the function less often.
				**Note:** Unlike signals such as `LineEdit.text_changed`, `value_changed` is also emitted when `value` is set directly via code.

## Property Descriptions

### `allow_greater` (`bool`)

If `true`, `value` may be greater than `max_value`.

### `allow_lesser` (`bool`)

If `true`, `value` may be less than `min_value`.

### `exp_edit` (`bool`)

If `true`, and `min_value` is greater or equal to `0`, `value` will be represented exponentially rather than linearly.

### `max_value` (`float`)

Maximum value. Range is clamped if `value` is greater than `max_value`.

### `min_value` (`float`)

Minimum value. Range is clamped if `value` is less than `min_value`.

### `page` (`float`)

Page size. Used mainly for [ScrollBar](class_scrollbar.md). A [ScrollBar](class_scrollbar.md)'s grabber length is the [ScrollBar](class_scrollbar.md)'s size multiplied by `page` over the difference between `min_value` and `max_value`.

### `ratio` (`float`)

The value mapped between 0 and 1.

### `rounded` (`bool`)

If `true`, `value` will always be rounded to the nearest integer.

### `step` (`float`)

If greater than `0.0`, `value` will always be rounded to a multiple of this property's value above `min_value`. For example, if `min_value` is `0.1` and step is `0.2`, then `value` is limited to `0.1`, `0.3`, `0.5`, and so on. If `rounded` is also `true`, `value` will first be rounded to a multiple of this property's value, then rounded to the nearest integer.

### `value` (`float`)

Range's current value. Changing this property (even via code) will trigger `value_changed` signal. Use `set_value_no_signal` if you want to avoid it.

## Method Descriptions

### `_value_changed(new_value: float) virtual`

Called when the [Range](class_range.md)'s value is changed (following the same conditions as `value_changed`).

### `set_value_no_signal(value: float)`

Sets the [Range](class_range.md)'s current value to the specified `value`, without emitting the `value_changed` signal.

### `share(with: Node)`

Binds two [Range](class_range.md)s together along with any ranges previously grouped with either of them. When any of range's member variables change, it will share the new value with all other ranges in its group.

### `unshare()`

Stops the [Range](class_range.md) from sharing its member variables with any other.

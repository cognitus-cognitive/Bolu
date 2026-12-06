# VisualShaderNodeIntParameter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNodeParameter](class_visualshadernodeparameter.md)

**A visual shader node for shader parameter (uniform) of type [int](class_int.md).**

## Description

A [VisualShaderNodeParameter](class_visualshadernodeparameter.md) of type [int](class_int.md). Offers additional customization for range of accepted values.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `default_value` | `0` |
| [bool](class_bool.md) | `default_value_enabled` | `false` |
| [PackedStringArray](class_packedstringarray.md) | `enum_names` | `PackedStringArray()` |
| [int](class_int.md) | `hint` | `0` |
| [int](class_int.md) | `max` | `100` |
| [int](class_int.md) | `min` | `0` |
| [int](class_int.md) | `step` | `1` |

## Enumerations & Constants

- [Hint] `HINT_NONE = 0` — The parameter will not constrain its value.
- [Hint] `HINT_RANGE = 1` — The parameter's value must be within the specified `min`/`max` range.
- [Hint] `HINT_RANGE_STEP = 2` — The parameter's value must be within the specified range, with the given `step` between values.
- [Hint] `HINT_ENUM = 3` — The parameter uses an enum to associate preset values to names in the editor.
- [Hint] `HINT_MAX = 4` — Represents the size of the `Hint` enum.

## Property Descriptions

### `default_value` (`int`)

Default value of this parameter, which will be used if not set externally. `default_value_enabled` must be enabled; defaults to `0` otherwise.

### `default_value_enabled` (`bool`)

If `true`, the node will have a custom default value.

### `enum_names` (`PackedStringArray`)

The names used for the enum select in the editor. `hint` must be `HINT_ENUM` for this to take effect.

### `hint` (`int`)

Range hint of this node. Use it to customize valid parameter range.

### `max` (`int`)

The maximum value this parameter can take. `hint` must be either `HINT_RANGE` or `HINT_RANGE_STEP` for this to take effect.

### `min` (`int`)

The minimum value this parameter can take. `hint` must be either `HINT_RANGE` or `HINT_RANGE_STEP` for this to take effect.

### `step` (`int`)

The step between parameter's values. Forces the parameter to be a multiple of the given value. `hint` must be `HINT_RANGE_STEP` for this to take effect.

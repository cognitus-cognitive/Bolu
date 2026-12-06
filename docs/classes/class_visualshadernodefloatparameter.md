# VisualShaderNodeFloatParameter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNodeParameter](class_visualshadernodeparameter.md)

**A scalar float parameter to be used within the visual shader graph.**

## Description

Translated to `uniform float` in the shader language.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `default_value` | `0.0` |
| [bool](class_bool.md) | `default_value_enabled` | `false` |
| [int](class_int.md) | `hint` | `0` |
| [float](class_float.md) | `max` | `1.0` |
| [float](class_float.md) | `min` | `0.0` |
| [float](class_float.md) | `step` | `0.1` |

## Enumerations & Constants

- [Hint] `HINT_NONE = 0` — No hint used.
- [Hint] `HINT_RANGE = 1` — A range hint for scalar value, which limits possible input values between `min` and `max`. Translated to `hint_range(min, max)` in shader code.
- [Hint] `HINT_RANGE_STEP = 2` — A range hint for scalar value with step, which limits possible input values between `min` and `max`, with a step (increment) of `step`). Translated to `hint_range(min, max, step)` in shader code.
- [Hint] `HINT_MAX = 3` — Represents the size of the `Hint` enum.

## Property Descriptions

### `default_value` (`float`)

A default value to be assigned within the shader.

### `default_value_enabled` (`bool`)

Enables usage of the `default_value`.

### `hint` (`int`)

A hint applied to the uniform, which controls the values it can take when set through the Inspector.

### `max` (`float`)

Minimum value for range hints. Used if `hint` is set to `HINT_RANGE` or `HINT_RANGE_STEP`.

### `min` (`float`)

Maximum value for range hints. Used if `hint` is set to `HINT_RANGE` or `HINT_RANGE_STEP`.

### `step` (`float`)

Step (increment) value for the range hint with step. Used if `hint` is set to `HINT_RANGE_STEP`.

# VisualShaderNodeIs

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNode](class_visualshadernode.md)

**A boolean comparison operator to be used within the visual shader graph.**

## Description

Returns the boolean result of the comparison between `INF` or `NaN` and a scalar parameter.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `function` | `0` |

## Enumerations & Constants

- [Function] `FUNC_IS_INF = 0` — Comparison with `INF` (Infinity).
- [Function] `FUNC_IS_NAN = 1` — Comparison with `NaN` (Not a Number; indicates invalid numeric results, such as division by zero).
- [Function] `FUNC_MAX = 2` — Represents the size of the `Function` enum.

## Property Descriptions

### `function` (`int`)

The comparison function.

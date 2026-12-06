# VisualShaderNodeIntFunc

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNode](class_visualshadernode.md)

**A scalar integer function to be used within the visual shader graph.**

## Description

Accept an integer scalar (`x`) to the input port and transform it according to `function`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `function` | `2` |

## Enumerations & Constants

- [Function] `FUNC_ABS = 0` — Returns the absolute value of the parameter. Translates to `abs(x)` in the Bolu Shader Language.
- [Function] `FUNC_NEGATE = 1` — Negates the `x` using `-(x)`.
- [Function] `FUNC_SIGN = 2` — Extracts the sign of the parameter. Translates to `sign(x)` in the Bolu Shader Language.
- [Function] `FUNC_BITWISE_NOT = 3` — Returns the result of bitwise `NOT` operation on the integer. Translates to `~a` in the Bolu Shader Language.
- [Function] `FUNC_MAX = 4` — Represents the size of the `Function` enum.

## Property Descriptions

### `function` (`int`)

A function to be applied to the scalar.

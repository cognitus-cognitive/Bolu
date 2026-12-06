# VisualShaderNodeUIntFunc

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNode](class_visualshadernode.md)

**An unsigned scalar integer function to be used within the visual shader graph.**

## Description

Accept an unsigned integer scalar (`x`) to the input port and transform it according to `function`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `function` | `0` |

## Enumerations & Constants

- [Function] `FUNC_NEGATE = 0` — Negates the `x` using `-(x)`.
- [Function] `FUNC_BITWISE_NOT = 1` — Returns the result of bitwise `NOT` operation on the integer. Translates to `~a` in the Bolu Shader Language.
- [Function] `FUNC_MAX = 2` — Represents the size of the `Function` enum.

## Property Descriptions

### `function` (`int`)

A function to be applied to the scalar.

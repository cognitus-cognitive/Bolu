# VisualShaderNodeMix

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNode](class_visualshadernode.md)

**Linearly interpolates between two values within the visual shader graph.**

## Description

Translates to `mix(a, b, weight)` in the shader language.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `op_type` | `0` |

## Enumerations & Constants

- [OpType] `OP_TYPE_SCALAR = 0` — A floating-point scalar.
- [OpType] `OP_TYPE_VECTOR_2D = 1` — A 2D vector type.
- [OpType] `OP_TYPE_VECTOR_2D_SCALAR = 2` — The `a` and `b` ports use a 2D vector type. The `weight` port uses a scalar type.
- [OpType] `OP_TYPE_VECTOR_3D = 3` — A 3D vector type.
- [OpType] `OP_TYPE_VECTOR_3D_SCALAR = 4` — The `a` and `b` ports use a 3D vector type. The `weight` port uses a scalar type.
- [OpType] `OP_TYPE_VECTOR_4D = 5` — A 4D vector type.
- [OpType] `OP_TYPE_VECTOR_4D_SCALAR = 6` — The `a` and `b` ports use a 4D vector type. The `weight` port uses a scalar type.
- [OpType] `OP_TYPE_MAX = 7` — Represents the size of the `OpType` enum.

## Property Descriptions

### `op_type` (`int`)

A type of operands and returned value.

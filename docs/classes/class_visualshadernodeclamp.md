# VisualShaderNodeClamp

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNode](class_visualshadernode.md)

**Clamps a value within the visual shader graph.**

## Description

Constrains a value to lie between `min` and `max` values.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `op_type` | `0` |

## Enumerations & Constants

- [OpType] `OP_TYPE_FLOAT = 0` — A floating-point scalar.
- [OpType] `OP_TYPE_INT = 1` — An integer scalar.
- [OpType] `OP_TYPE_UINT = 2` — An unsigned integer scalar.
- [OpType] `OP_TYPE_VECTOR_2D = 3` — A 2D vector type.
- [OpType] `OP_TYPE_VECTOR_3D = 4` — A 3D vector type.
- [OpType] `OP_TYPE_VECTOR_4D = 5` — A 4D vector type.
- [OpType] `OP_TYPE_MAX = 6` — Represents the size of the `OpType` enum.

## Property Descriptions

### `op_type` (`int`)

A type of operands and returned value.

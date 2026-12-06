# VisualShaderNodeRemap

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNode](class_visualshadernode.md)

**A visual shader node for remap function.**

## Description

Remap will transform the input range into output range, e.g. you can change a `0..1` value to `-2..2` etc. See `@GlobalScope.remap` for more details.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `op_type` | `0` |

## Enumerations & Constants

- [OpType] `OP_TYPE_SCALAR = 0` — A floating-point scalar type.
- [OpType] `OP_TYPE_VECTOR_2D = 1` — A 2D vector type.
- [OpType] `OP_TYPE_VECTOR_2D_SCALAR = 2` — The `value` port uses a 2D vector type, while the `input min`, `input max`, `output min`, and `output max` ports use a floating-point scalar type.
- [OpType] `OP_TYPE_VECTOR_3D = 3` — A 3D vector type.
- [OpType] `OP_TYPE_VECTOR_3D_SCALAR = 4` — The `value` port uses a 3D vector type, while the `input min`, `input max`, `output min`, and `output max` ports use a floating-point scalar type.
- [OpType] `OP_TYPE_VECTOR_4D = 5` — A 4D vector type.
- [OpType] `OP_TYPE_VECTOR_4D_SCALAR = 6` — The `value` port uses a 4D vector type, while the `input min`, `input max`, `output min`, and `output max` ports use a floating-point scalar type.
- [OpType] `OP_TYPE_MAX = 7` — Represents the size of the `OpType` enum.

## Property Descriptions

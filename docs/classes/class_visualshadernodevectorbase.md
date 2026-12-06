# VisualShaderNodeVectorBase

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNode](class_visualshadernode.md)

**A base type for the nodes that perform vector operations within the visual shader graph.**

## Description

This is an abstract class. See the derived types for descriptions of the possible operations.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `op_type` | `1` |

## Enumerations & Constants

- [OpType] `OP_TYPE_VECTOR_2D = 0` — A 2D vector type.
- [OpType] `OP_TYPE_VECTOR_3D = 1` — A 3D vector type.
- [OpType] `OP_TYPE_VECTOR_4D = 2` — A 4D vector type.
- [OpType] `OP_TYPE_MAX = 3` — Represents the size of the `OpType` enum.

## Property Descriptions

### `op_type` (`int`)

A vector type that this operation is performed on.

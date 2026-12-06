# VisualShaderNodeTransformVecMult

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNode](class_visualshadernode.md)

**Multiplies a [Transform3D](class_transform3d.md) and a [Vector3](class_vector3.md) within the visual shader graph.**

## Description

A multiplication operation on a transform (4×4 matrix) and a vector, with support for different multiplication operators.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `operator` | `0` |

## Enumerations & Constants

- [Operator] `OP_AxB = 0` — Multiplies transform `a` by the vector `b`.
- [Operator] `OP_BxA = 1` — Multiplies vector `b` by the transform `a`.
- [Operator] `OP_3x3_AxB = 2` — Multiplies transform `a` by the vector `b`, skipping the last row and column of the transform.
- [Operator] `OP_3x3_BxA = 3` — Multiplies vector `b` by the transform `a`, skipping the last row and column of the transform.
- [Operator] `OP_MAX = 4` — Represents the size of the `Operator` enum.

## Property Descriptions

### `operator` (`int`)

The multiplication type to be performed.

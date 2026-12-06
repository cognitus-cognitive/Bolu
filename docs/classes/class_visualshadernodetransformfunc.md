# VisualShaderNodeTransformFunc

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNode](class_visualshadernode.md)

**Computes a [Transform3D](class_transform3d.md) function within the visual shader graph.**

## Description

Computes an inverse or transpose function on the provided [Transform3D](class_transform3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `function` | `0` |

## Enumerations & Constants

- [Function] `FUNC_INVERSE = 0` — Perform the inverse operation on the [Transform3D](class_transform3d.md) matrix.
- [Function] `FUNC_TRANSPOSE = 1` — Perform the transpose operation on the [Transform3D](class_transform3d.md) matrix.
- [Function] `FUNC_MAX = 2` — Represents the size of the `Function` enum.

## Property Descriptions

### `function` (`int`)

The function to be computed.

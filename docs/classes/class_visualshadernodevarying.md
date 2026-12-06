# VisualShaderNodeVarying

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNode](class_visualshadernode.md)

**A visual shader node that represents a "varying" shader value.**

## Description

Varying values are shader variables that can be passed between shader functions, e.g. from Vertex shader to Fragment shader.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `varying_name` | `"[None]"` |
| [int](class_int.md) | `varying_type` | `0` |

## Property Descriptions

### `varying_name` (`String`)

Name of the variable. Must be unique.

### `varying_type` (`int`)

Type of the variable. Determines where the variable can be accessed.

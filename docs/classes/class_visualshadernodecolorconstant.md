# VisualShaderNodeColorConstant

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNodeConstant](class_visualshadernodeconstant.md)

**A [Color](class_color.md) constant to be used within the visual shader graph.**

## Description

Has two output ports representing RGB and alpha channels of [Color](class_color.md).
		Translated to `vec3 rgb` and `float alpha` in the shader language.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Color](class_color.md) | `constant` | `Color(1, 1, 1, 1)` |

## Property Descriptions

### `constant` (`Color`)

A [Color](class_color.md) constant which represents a state of this node.

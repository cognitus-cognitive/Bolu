# VisualShaderNodeExpression

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNodeGroupBase](class_visualshadernodegroupbase.md)

**A custom visual shader graph expression written in Bolu Shading Language.**

## Description

Custom Bolu Shading Language expression, with a custom number of input and output ports.
		The provided code is directly injected into the graph's matching shader function (`vertex`, `fragment`, or `light`), so it cannot be used to declare functions, varyings, uniforms, or global constants. See [VisualShaderNodeGlobalExpression](class_visualshadernodeglobalexpression.md) for such global definitions.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `expression` | `""` |

## Property Descriptions

### `expression` (`String`)

An expression in Bolu Shading Language, which will be injected at the start of the graph's matching shader function (`vertex`, `fragment`, or `light`), and thus cannot be used to declare functions, varyings, uniforms, or global constants.

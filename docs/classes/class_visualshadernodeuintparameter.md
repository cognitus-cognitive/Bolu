# VisualShaderNodeUIntParameter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNodeParameter](class_visualshadernodeparameter.md)

**A visual shader node for shader parameter (uniform) of type unsigned [int](class_int.md).**

## Description

A [VisualShaderNodeParameter](class_visualshadernodeparameter.md) of type unsigned [int](class_int.md). Offers additional customization for range of accepted values.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `default_value` | `0` |
| [bool](class_bool.md) | `default_value_enabled` | `false` |

## Property Descriptions

### `default_value` (`int`)

Default value of this parameter, which will be used if not set externally. `default_value_enabled` must be enabled; defaults to `0` otherwise.

### `default_value_enabled` (`bool`)

If `true`, the node will have a custom default value.

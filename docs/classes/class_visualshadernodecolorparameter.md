# VisualShaderNodeColorParameter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNodeParameter](class_visualshadernodeparameter.md)

**A [Color](class_color.md) parameter to be used within the visual shader graph.**

## Description

Translated to `uniform vec4` in the shader language.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Color](class_color.md) | `default_value` | `Color(1, 1, 1, 1)` |
| [bool](class_bool.md) | `default_value_enabled` | `false` |

## Property Descriptions

### `default_value` (`Color`)

A default value to be assigned within the shader.

### `default_value_enabled` (`bool`)

Enables usage of the `default_value`.

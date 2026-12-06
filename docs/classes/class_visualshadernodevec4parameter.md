# VisualShaderNodeVec4Parameter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNodeParameter](class_visualshadernodeparameter.md)

**A 4D vector parameter to be used within the visual shader graph.**

## Description

Translated to `uniform vec4` in the shader language.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector4](class_vector4.md) | `default_value` | `Vector4(0, 0, 0, 0)` |
| [bool](class_bool.md) | `default_value_enabled` | `false` |

## Property Descriptions

### `default_value` (`Vector4`)

A default value to be assigned within the shader.

### `default_value_enabled` (`bool`)

Enables usage of the `default_value`.

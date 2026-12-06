# VisualShaderNodeVec3Parameter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNodeParameter](class_visualshadernodeparameter.md)

**A [Vector3](class_vector3.md) parameter to be used within the visual shader graph.**

## Description

Translated to `uniform vec3` in the shader language.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector3](class_vector3.md) | `default_value` | `Vector3(0, 0, 0)` |
| [bool](class_bool.md) | `default_value_enabled` | `false` |

## Property Descriptions

### `default_value` (`Vector3`)

A default value to be assigned within the shader.

### `default_value_enabled` (`bool`)

Enables usage of the `default_value`.

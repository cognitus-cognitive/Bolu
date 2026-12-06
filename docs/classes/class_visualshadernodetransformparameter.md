# VisualShaderNodeTransformParameter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNodeParameter](class_visualshadernodeparameter.md)

**A [Transform3D](class_transform3d.md) parameter for use within the visual shader graph.**

## Description

Translated to `uniform mat4` in the shader language.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Transform3D](class_transform3d.md) | `default_value` | `Transform3D(1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0)` |
| [bool](class_bool.md) | `default_value_enabled` | `false` |

## Property Descriptions

### `default_value` (`Transform3D`)

A default value to be assigned within the shader.

### `default_value_enabled` (`bool`)

Enables usage of the `default_value`.

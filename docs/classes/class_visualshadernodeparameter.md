# VisualShaderNodeParameter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNode](class_visualshadernode.md)

**A base type for the parameters within the visual shader graph.**

## Description

A parameter represents a variable in the shader which is set externally, i.e. from the [ShaderMaterial](class_shadermaterial.md). Parameters are exposed as properties in the [ShaderMaterial](class_shadermaterial.md) and can be assigned from the Inspector or from a script.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `instance_index` | `0` |
| [String](class_string.md) | `parameter_name` | `""` |
| [int](class_int.md) | `qualifier` | `0` |

## Enumerations & Constants

- [Qualifier] `QUAL_NONE = 0` — The parameter will be tied to the [ShaderMaterial](class_shadermaterial.md) using this shader.
- [Qualifier] `QUAL_GLOBAL = 1` — The parameter will use a global value, defined in Project Settings.
- [Qualifier] `QUAL_INSTANCE = 2` — The parameter will be tied to the node with attached [ShaderMaterial](class_shadermaterial.md) using this shader.
- [Qualifier] `QUAL_INSTANCE_INDEX = 3` — The parameter will be tied to the node with attached [ShaderMaterial](class_shadermaterial.md) using this shader. Enables setting a `instance_index` property.
- [Qualifier] `QUAL_MAX = 4` — Represents the size of the `Qualifier` enum.

## Property Descriptions

### `instance_index` (`int`)

The index within 0-15 range, which is used to avoid clashes when shader used on multiple materials.

### `parameter_name` (`String`)

Name of the parameter, by which it can be accessed through the [ShaderMaterial](class_shadermaterial.md) properties.

### `qualifier` (`int`)

Defines the scope of the parameter.

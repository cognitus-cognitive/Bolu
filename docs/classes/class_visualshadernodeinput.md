# VisualShaderNodeInput

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNode](class_visualshadernode.md)

**Represents the input shader parameter within the visual shader graph.**

## Description

Gives access to input variables (built-ins) available for the shader. See the shading reference for the list of available built-ins for each shader type (check `Tutorials` section for link).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `input_name` | `"[None]"` |

## Methods

| Return | Signature |
| :--- | :--- |
| [String](class_string.md) | `get_input_real_name() const` |

## Signals

- **`input_type_changed()`** — Emitted when input is changed via `input_name`.

## Property Descriptions

### `input_name` (`String`)

One of the several input constants in lower-case style like: "vertex" (`VERTEX`) or "point_size" (`POINT_SIZE`).

## Method Descriptions

### `get_input_real_name() const`

Returns a translated name of the current constant in the Bolu Shader Language. E.g. `"ALBEDO"` if the `input_name` equal to `"albedo"`.

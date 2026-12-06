# RDShaderFile

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Compiled shader file in SPIR-V form (used by [RenderingDevice](class_renderingdevice.md)). Not to be confused with Bolu's own [Shader](class_shader.md).**

## Description

Compiled shader file in SPIR-V form.
		See also [RDShaderSource](class_rdshadersource.md). [RDShaderFile](class_rdshaderfile.md) is only meant to be used with the [RenderingDevice](class_renderingdevice.md) API. It should not be confused with Bolu's own [Shader](class_shader.md) resource, which is what Bolu's various nodes use for high-level shader programming.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `base_error` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [RDShaderSPIRV](class_rdshaderspirv.md) | `get_spirv(version: StringName = &"") const` |
| `StringName[]` | `get_version_list() const` |
| `void` | `set_bytecode(bytecode: RDShaderSPIRV, version: StringName = &"")` |

## Property Descriptions

### `base_error` (`String`)

The base compilation error message, which indicates errors not related to a specific shader stage if non-empty. If empty, shader compilation is not necessarily successful (check [RDShaderSPIRV](class_rdshaderspirv.md)'s error message members).

## Method Descriptions

### `get_spirv(version: StringName = &"") const`

Returns the SPIR-V intermediate representation for the specified shader `version`.

### `get_version_list() const`

Returns the list of compiled versions for this shader.

### `set_bytecode(bytecode: RDShaderSPIRV, version: StringName = &"")`

Sets the SPIR-V `bytecode` that will be compiled for the specified `version`.

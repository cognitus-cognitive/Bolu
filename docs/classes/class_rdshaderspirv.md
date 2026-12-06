# RDShaderSPIRV

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**SPIR-V intermediate representation as part of an [RDShaderFile](class_rdshaderfile.md) (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

[RDShaderSPIRV](class_rdshaderspirv.md) represents an [RDShaderFile](class_rdshaderfile.md)'s [SPIR-V](https://www.khronos.org/spir/) code for various shader stages, as well as possible compilation error messages. SPIR-V is a low-level intermediate shader representation. This intermediate representation is not used directly by GPUs for rendering, but it can be compiled into binary shaders that GPUs can understand. Unlike compiled shaders, SPIR-V is portable across GPU models and driver versions.
		This object is used by [RenderingDevice](class_renderingdevice.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [PackedByteArray](class_packedbytearray.md) | `bytecode_any_hit` | `PackedByteArray()` |
| [PackedByteArray](class_packedbytearray.md) | `bytecode_closest_hit` | `PackedByteArray()` |
| [PackedByteArray](class_packedbytearray.md) | `bytecode_compute` | `PackedByteArray()` |
| [PackedByteArray](class_packedbytearray.md) | `bytecode_fragment` | `PackedByteArray()` |
| [PackedByteArray](class_packedbytearray.md) | `bytecode_intersection` | `PackedByteArray()` |
| [PackedByteArray](class_packedbytearray.md) | `bytecode_miss` | `PackedByteArray()` |
| [PackedByteArray](class_packedbytearray.md) | `bytecode_raygen` | `PackedByteArray()` |
| [PackedByteArray](class_packedbytearray.md) | `bytecode_tesselation_control` | `PackedByteArray()` |
| [PackedByteArray](class_packedbytearray.md) | `bytecode_tesselation_evaluation` | `PackedByteArray()` |
| [PackedByteArray](class_packedbytearray.md) | `bytecode_vertex` | `PackedByteArray()` |
| [String](class_string.md) | `compile_error_any_hit` | `""` |
| [String](class_string.md) | `compile_error_closest_hit` | `""` |
| [String](class_string.md) | `compile_error_compute` | `""` |
| [String](class_string.md) | `compile_error_fragment` | `""` |
| [String](class_string.md) | `compile_error_intersection` | `""` |
| [String](class_string.md) | `compile_error_miss` | `""` |
| [String](class_string.md) | `compile_error_raygen` | `""` |
| [String](class_string.md) | `compile_error_tesselation_control` | `""` |
| [String](class_string.md) | `compile_error_tesselation_evaluation` | `""` |
| [String](class_string.md) | `compile_error_vertex` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [PackedByteArray](class_packedbytearray.md) | `get_stage_bytecode(stage: int) const` |
| [String](class_string.md) | `get_stage_compile_error(stage: int) const` |
| `void` | `set_stage_bytecode(stage: int, bytecode: PackedByteArray)` |
| `void` | `set_stage_compile_error(stage: int, compile_error: String)` |

## Property Descriptions

### `bytecode_any_hit` (`PackedByteArray`)

The SPIR-V bytecode for the any hit shader stage.

### `bytecode_closest_hit` (`PackedByteArray`)

The SPIR-V bytecode for the closest hit shader stage.

### `bytecode_compute` (`PackedByteArray`)

The SPIR-V bytecode for the compute shader stage.

### `bytecode_fragment` (`PackedByteArray`)

The SPIR-V bytecode for the fragment shader stage.

### `bytecode_intersection` (`PackedByteArray`)

The SPIR-V bytecode for the intersection shader stage.

### `bytecode_miss` (`PackedByteArray`)

The SPIR-V bytecode for the miss shader stage.

### `bytecode_raygen` (`PackedByteArray`)

The SPIR-V bytecode for the ray generation shader stage.

### `bytecode_tesselation_control` (`PackedByteArray`)

The SPIR-V bytecode for the tessellation control shader stage.

### `bytecode_tesselation_evaluation` (`PackedByteArray`)

The SPIR-V bytecode for the tessellation evaluation shader stage.

### `bytecode_vertex` (`PackedByteArray`)

The SPIR-V bytecode for the vertex shader stage.

### `compile_error_any_hit` (`String`)

The compilation error message for the any hit shader stage (set by the SPIR-V compiler and Bolu). If empty, shader compilation was successful.

### `compile_error_closest_hit` (`String`)

The compilation error message for the closest hit shader stage (set by the SPIR-V compiler and Bolu). If empty, shader compilation was successful.

### `compile_error_compute` (`String`)

The compilation error message for the compute shader stage (set by the SPIR-V compiler and Bolu). If empty, shader compilation was successful.

### `compile_error_fragment` (`String`)

The compilation error message for the fragment shader stage (set by the SPIR-V compiler and Bolu). If empty, shader compilation was successful.

### `compile_error_intersection` (`String`)

The compilation error message for the intersection shader stage (set by the SPIR-V compiler and Bolu). If empty, shader compilation was successful.

### `compile_error_miss` (`String`)

The compilation error message for the miss shader stage (set by the SPIR-V compiler and Bolu). If empty, shader compilation was successful.

### `compile_error_raygen` (`String`)

The compilation error message for the ray generation shader stage (set by the SPIR-V compiler and Bolu). If empty, shader compilation was successful.

### `compile_error_tesselation_control` (`String`)

The compilation error message for the tessellation control shader stage (set by the SPIR-V compiler and Bolu). If empty, shader compilation was successful.

### `compile_error_tesselation_evaluation` (`String`)

The compilation error message for the tessellation evaluation shader stage (set by the SPIR-V compiler and Bolu). If empty, shader compilation was successful.

### `compile_error_vertex` (`String`)

The compilation error message for the vertex shader stage (set by the SPIR-V compiler and Bolu). If empty, shader compilation was successful.

## Method Descriptions

### `get_stage_bytecode(stage: int) const`

Equivalent to getting one of `bytecode_compute`, `bytecode_fragment`, `bytecode_tesselation_control`, `bytecode_tesselation_evaluation`, `bytecode_vertex`.

### `get_stage_compile_error(stage: int) const`

Returns the compilation error message for the given shader `stage`. Equivalent to getting one of `compile_error_compute`, `compile_error_fragment`, `compile_error_tesselation_control`, `compile_error_tesselation_evaluation`, `compile_error_vertex`.

### `set_stage_bytecode(stage: int, bytecode: PackedByteArray)`

Sets the SPIR-V `bytecode` for the given shader `stage`. Equivalent to setting one of `bytecode_compute`, `bytecode_fragment`, `bytecode_tesselation_control`, `bytecode_tesselation_evaluation`, `bytecode_vertex`.

### `set_stage_compile_error(stage: int, compile_error: String)`

Sets the compilation error message for the given shader `stage` to `compile_error`. Equivalent to setting one of `compile_error_compute`, `compile_error_fragment`, `compile_error_tesselation_control`, `compile_error_tesselation_evaluation`, `compile_error_vertex`.

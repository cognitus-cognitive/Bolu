# Shader

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A shader implemented in the Bolu shading language.**

## Description

A custom shader program implemented in the Bolu shading language, saved with the `.gdshader` extension.
		This class is used by a [ShaderMaterial](class_shadermaterial.md) and allows you to write your own custom behavior for rendering visual items or updating particle information. For a detailed explanation and usage, please see the tutorials linked below.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `code` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Texture](class_texture.md) | `get_default_texture_parameter(name: StringName, index: int = 0) const` |
| [int](class_int.md) | `get_mode() const` |
| [Array](class_array.md) | `get_shader_uniform_list(get_groups: bool = false)` |
| `void` | `inspect_native_shader_code()` |
| `void` | `set_default_texture_parameter(name: StringName, texture: Texture, index: int = 0)` |

## Enumerations & Constants

- [Mode] `MODE_SPATIAL = 0` — Mode used to draw all 3D objects.
- [Mode] `MODE_CANVAS_ITEM = 1` — Mode used to draw all 2D objects.
- [Mode] `MODE_PARTICLES = 2` — Mode used to calculate particle information on a per-particle basis. Not used for drawing.
- [Mode] `MODE_SKY = 3` — Mode used for drawing skies. Only works with shaders attached to [Sky](class_sky.md) objects.
- [Mode] `MODE_FOG = 4` — Mode used for setting the color and density of volumetric fog effect.
- [Mode] `MODE_TEXTURE_BLIT = 5` — Mode used for drawing to DrawableTexture resources via blit calls.

## Property Descriptions

### `code` (`String`)

Returns the shader's code as the user has written it, not the full generated code used internally.

## Method Descriptions

### `get_default_texture_parameter(name: StringName, index: int = 0) const`

Returns the texture that is set as default for the specified parameter.
				**Note:** `name` must match the name of the uniform in the code exactly.
				**Note:** If the sampler array is used use `index` to access the specified texture.

### `get_mode() const`

Returns the shader mode for the shader.

### `get_shader_uniform_list(get_groups: bool = false)`

Returns the list of shader uniforms that can be assigned to a [ShaderMaterial](class_shadermaterial.md), for use with `ShaderMaterial.set_shader_parameter` and `ShaderMaterial.get_shader_parameter`. The parameters returned are contained in dictionaries in a similar format to the ones returned by `Object.get_property_list`.
				If argument `get_groups` is `true`, parameter grouping hints are also included in the list.

### `inspect_native_shader_code()`

Only available when running in the editor. Opens a popup that visualizes the generated shader code, including all variants and internal shader code. See also `Material.inspect_native_shader_code`.

### `set_default_texture_parameter(name: StringName, texture: Texture, index: int = 0)`

Sets the default texture to be used with a texture uniform. The default is used if a texture is not set in the [ShaderMaterial](class_shadermaterial.md).
				**Note:** `name` must match the name of the uniform in the code exactly.
				**Note:** If the sampler array is used use `index` to access the specified texture.

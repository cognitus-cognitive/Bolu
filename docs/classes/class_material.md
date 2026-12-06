# Material

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Virtual base class for applying visual properties to an object, such as color and roughness.**

## Description

[Material](class_material.md) is a base resource used for coloring and shading geometry. All materials inherit from it and almost all [VisualInstance3D](class_visualinstance3d.md) derived nodes carry a [Material](class_material.md). A few flags and parameters are shared between all material types and are configured here.
		Importantly, you can inherit from [Material](class_material.md) to create your own custom material type in script or in GDExtension.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Material](class_material.md) | `next_pass` | `—` |
| [int](class_int.md) | `render_priority` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `_can_do_next_pass() virtual const` |
| [bool](class_bool.md) | `_can_use_render_priority() virtual const` |
| [int](class_int.md) | `_get_shader_mode() virtual required const` |
| [RID](class_rid.md) | `_get_shader_rid() virtual required const` |
| [Resource](class_resource.md) | `create_placeholder() const` |
| `void` | `inspect_native_shader_code()` |

## Enumerations & Constants

- `RENDER_PRIORITY_MAX = 127` — Maximum value for the `render_priority` parameter.
- `RENDER_PRIORITY_MIN = -128` — Minimum value for the `render_priority` parameter.

## Property Descriptions

### `next_pass` (`Material`)

Sets the [Material](class_material.md) to be used for the next pass. This renders the object again using a different material.
			**Note:** `next_pass` materials are not necessarily drawn immediately after the source [Material](class_material.md). Draw order is determined by material properties, `render_priority`, and distance to camera.
			**Note:** This only applies to [StandardMaterial3D](class_standardmaterial3d.md)s and [ShaderMaterial](class_shadermaterial.md)s with type "Spatial".

### `render_priority` (`int`)

Sets the render priority for objects in 3D scenes. Higher priority objects will be sorted in front of lower priority objects. In other words, all objects with `render_priority` `1` will render on top of all objects with `render_priority` `0`.
			**Note:** This only applies to [StandardMaterial3D](class_standardmaterial3d.md)s and [ShaderMaterial](class_shadermaterial.md)s with type "Spatial".
			**Note:** This will not impact how transparent objects are sorted relative to opaque objects or how dynamic meshes will be sorted relative to other opaque meshes. This is because all transparent objects are drawn after all opaque objects and all dynamic opaque meshes are drawn before other opaque meshes.

## Method Descriptions

### `_can_do_next_pass() virtual const`

Only exposed for the purpose of overriding. You cannot call this function directly. Used internally to determine if `next_pass` should be shown in the editor or not.

### `_can_use_render_priority() virtual const`

Only exposed for the purpose of overriding. You cannot call this function directly. Used internally to determine if `render_priority` should be shown in the editor or not.

### `_get_shader_mode() virtual required const`

Only exposed for the purpose of overriding. You cannot call this function directly. Used internally by various editor tools.

### `_get_shader_rid() virtual required const`

Only exposed for the purpose of overriding. You cannot call this function directly. Used internally by various editor tools. Used to access the RID of the [Material](class_material.md)'s [Shader](class_shader.md).

### `create_placeholder() const`

Creates a placeholder version of this resource ([PlaceholderMaterial](class_placeholdermaterial.md)).

### `inspect_native_shader_code()`

Only available when running in the editor. Opens a popup that visualizes the generated shader code, including all variants and internal shader code. See also `Shader.inspect_native_shader_code`.

# FogMaterial

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Material](class_material.md)

**A material that controls how volumetric fog is rendered, to be assigned to a [FogVolume](class_fogvolume.md).**

## Description

A [Material](class_material.md) resource that can be used by [FogVolume](class_fogvolume.md)s to draw volumetric effects.
		If you need more advanced effects, use a custom [fog shader](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/shaders/shader_reference/fog_shader.html).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Color](class_color.md) | `albedo` | `Color(1, 1, 1, 1)` |
| [float](class_float.md) | `density` | `1.0` |
| [Texture3D](class_texture3d.md) | `density_texture` | `—` |
| [float](class_float.md) | `edge_fade` | `0.1` |
| [Color](class_color.md) | `emission` | `Color(0, 0, 0, 1)` |
| [float](class_float.md) | `height_falloff` | `0.0` |

## Property Descriptions

### `albedo` (`Color`)

The single-scattering [Color](class_color.md) of the [FogVolume](class_fogvolume.md). Internally, `albedo` is converted into single-scattering, which is additively blended with other [FogVolume](class_fogvolume.md)s and the `Environment.volumetric_fog_albedo`.

### `density` (`float`)

The density of the [FogVolume](class_fogvolume.md). Denser objects are more opaque, but may suffer from under-sampling artifacts that look like stripes. Negative values can be used to subtract fog from other [FogVolume](class_fogvolume.md)s or global volumetric fog.
			**Note:** Due to limited precision, `density` values between `-0.001` and `0.001` (exclusive) act like `0.0`. This does not apply to `Environment.volumetric_fog_density`.

### `density_texture` (`Texture3D`)

The 3D texture that is used to scale the `density` of the [FogVolume](class_fogvolume.md). This can be used to vary fog density within the [FogVolume](class_fogvolume.md) with any kind of static pattern. For animated effects, consider using a custom [fog shader](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/shaders/shader_reference/fog_shader.html).

### `edge_fade` (`float`)

The hardness of the edges of the [FogVolume](class_fogvolume.md). A higher value will result in softer edges, while a lower value will result in harder edges.

### `emission` (`Color`)

The [Color](class_color.md) of the light emitted by the [FogVolume](class_fogvolume.md). Emitted light will not cast light or shadows on other objects, but can be useful for modulating the [Color](class_color.md) of the [FogVolume](class_fogvolume.md) independently from light sources.

### `height_falloff` (`float`)

The rate by which the height-based fog decreases in density as height increases in world space. A high falloff will result in a sharp transition, while a low falloff will result in a smoother transition. A value of `0.0` results in uniform-density fog. The height threshold is determined by the height of the associated [FogVolume](class_fogvolume.md).

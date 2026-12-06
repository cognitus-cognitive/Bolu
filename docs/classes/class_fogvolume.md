# FogVolume

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualInstance3D](class_visualinstance3d.md)

**A region that contributes to the default volumetric fog from the world environment.**

## Description

[FogVolume](class_fogvolume.md)s are used to add localized fog into the global volumetric fog effect. [FogVolume](class_fogvolume.md)s can also remove volumetric fog from specific areas if using a [FogMaterial](class_fogmaterial.md) with a negative `FogMaterial.density`.
		Performance of [FogVolume](class_fogvolume.md)s is directly related to their relative size on the screen and the complexity of their attached [FogMaterial](class_fogmaterial.md). It is best to keep [FogVolume](class_fogvolume.md)s relatively small and simple where possible.
		**Note:** [FogVolume](class_fogvolume.md)s only have a visible effect if `Environment.volumetric_fog_enabled` is `true`. If you don't want fog to be globally visible (but only within [FogVolume](class_fogvolume.md) nodes), set `Environment.volumetric_fog_density` to `0.0`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Material](class_material.md) | `material` | `—` |
| [int](class_int.md) | `shape` | `3` |
| [Vector3](class_vector3.md) | `size` | `Vector3(2, 2, 2)` |

## Property Descriptions

### `material` (`Material`)

The [Material](class_material.md) used by the [FogVolume](class_fogvolume.md). Can be either a built-in [FogMaterial](class_fogmaterial.md) or a custom [ShaderMaterial](class_shadermaterial.md).

### `shape` (`int`)

The shape of the [FogVolume](class_fogvolume.md). This can be set to either `RenderingServer.FOG_VOLUME_SHAPE_ELLIPSOID`, `RenderingServer.FOG_VOLUME_SHAPE_CONE`, `RenderingServer.FOG_VOLUME_SHAPE_CYLINDER`, `RenderingServer.FOG_VOLUME_SHAPE_BOX` or `RenderingServer.FOG_VOLUME_SHAPE_WORLD`.

### `size` (`Vector3`)

The size of the [FogVolume](class_fogvolume.md) when `shape` is `RenderingServer.FOG_VOLUME_SHAPE_ELLIPSOID`, `RenderingServer.FOG_VOLUME_SHAPE_CONE`, `RenderingServer.FOG_VOLUME_SHAPE_CYLINDER` or `RenderingServer.FOG_VOLUME_SHAPE_BOX`.
			**Note:** Thin fog volumes may appear to flicker when the camera moves or rotates. This can be alleviated by increasing `ProjectSettings.rendering/environment/volumetric_fog/volume_depth` (at a performance cost) or by decreasing `Environment.volumetric_fog_length` (at no performance cost, but at the cost of lower fog range). Alternatively, the [FogVolume](class_fogvolume.md) can be made thicker and use a lower density in the `material`.
			**Note:** If `shape` is `RenderingServer.FOG_VOLUME_SHAPE_CONE` or `RenderingServer.FOG_VOLUME_SHAPE_CYLINDER`, the cone/cylinder will be adjusted to fit within the size. Non-uniform scaling of cone/cylinder shapes via the `size` property is not supported, but you can scale the [FogVolume](class_fogvolume.md) node instead.

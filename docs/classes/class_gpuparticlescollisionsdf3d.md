# GPUParticlesCollisionSDF3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [GPUParticlesCollision3D](class_gpuparticlescollision3d.md)

**A baked signed distance field 3D particle collision shape affecting [GPUParticles3D](class_gpuparticles3d.md) nodes.**

## Description

A baked signed distance field 3D particle collision shape affecting [GPUParticles3D](class_gpuparticles3d.md) nodes.
		Signed distance fields (SDF) allow for efficiently representing approximate collision shapes for convex and concave objects of any shape. This is more flexible than [GPUParticlesCollisionHeightField3D](class_gpuparticlescollisionheightfield3d.md), but it requires a baking step.
		**Baking:** The signed distance field texture can be baked by selecting the [GPUParticlesCollisionSDF3D](class_gpuparticlescollisionsdf3d.md) node in the editor, then clicking **Bake SDF** at the top of the 3D viewport. Any *visible* [MeshInstance3D](class_meshinstance3d.md)s within the `size` will be taken into account for baking, regardless of their `GeometryInstance3D.gi_mode`.
		**Note:** Baking a [GPUParticlesCollisionSDF3D](class_gpuparticlescollisionsdf3d.md)'s `texture` is only possible within the editor, as there is no bake method exposed for use in exported projects. However, it's still possible to load pre-baked [Texture3D](class_texture3d.md)s into its `texture` property in an exported project.
		**Note:** `ParticleProcessMaterial.collision_mode` must be `ParticleProcessMaterial.COLLISION_RIGID` or `ParticleProcessMaterial.COLLISION_HIDE_ON_CONTACT` on the [GPUParticles3D](class_gpuparticles3d.md)'s process material for collision to work.
		**Note:** Particle collision only affects [GPUParticles3D](class_gpuparticles3d.md), not [CPUParticles3D](class_cpuparticles3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `bake_mask` | `4294967295` |
| [int](class_int.md) | `resolution` | `2` |
| [Vector3](class_vector3.md) | `size` | `Vector3(2, 2, 2)` |
| [Texture3D](class_texture3d.md) | `texture` | `—` |
| [float](class_float.md) | `thickness` | `1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `get_bake_mask_value(layer_number: int) const` |
| `void` | `set_bake_mask_value(layer_number: int, value: bool)` |

## Enumerations & Constants

- [Resolution] `RESOLUTION_16 = 0` — Bake a 16×16×16 signed distance field. This is the fastest option, but also the least precise.
- [Resolution] `RESOLUTION_32 = 1` — Bake a 32×32×32 signed distance field.
- [Resolution] `RESOLUTION_64 = 2` — Bake a 64×64×64 signed distance field.
- [Resolution] `RESOLUTION_128 = 3` — Bake a 128×128×128 signed distance field.
- [Resolution] `RESOLUTION_256 = 4` — Bake a 256×256×256 signed distance field.
- [Resolution] `RESOLUTION_512 = 5` — Bake a 512×512×512 signed distance field. This is the slowest option, but also the most precise.
- [Resolution] `RESOLUTION_MAX = 6` — Represents the size of the `Resolution` enum.

## Property Descriptions

### `bake_mask` (`int`)

The visual layers to account for when baking the particle collision SDF. Only [MeshInstance3D](class_meshinstance3d.md)s whose `VisualInstance3D.layers` match with this `bake_mask` will be included in the generated particle collision SDF. By default, all objects are taken into account for the particle collision SDF baking.

### `resolution` (`int`)

The bake resolution to use for the signed distance field `texture`. The texture must be baked again for changes to the `resolution` property to be effective. Higher resolutions have a greater performance cost and take more time to bake. Higher resolutions also result in larger baked textures, leading to increased VRAM and storage space requirements. To improve performance and reduce bake times, use the lowest resolution possible for the object you're representing the collision of.

### `size` (`Vector3`)

The collision SDF's size in 3D units. To improve SDF quality, the `size` should be set as small as possible while covering the parts of the scene you need.

### `texture` (`Texture3D`)

The 3D texture representing the signed distance field.

### `thickness` (`float`)

The collision shape's thickness. Unlike other particle colliders, [GPUParticlesCollisionSDF3D](class_gpuparticlescollisionsdf3d.md) is actually hollow on the inside. `thickness` can be increased to prevent particles from tunneling through the collision shape at high speeds, or when the [GPUParticlesCollisionSDF3D](class_gpuparticlescollisionsdf3d.md) is moved.

## Method Descriptions

### `get_bake_mask_value(layer_number: int) const`

Returns whether or not the specified layer of the `bake_mask` is enabled, given a `layer_number` between 1 and 32.

### `set_bake_mask_value(layer_number: int, value: bool)`

Based on `value`, enables or disables the specified layer in the `bake_mask`, given a `layer_number` between 1 and 32.

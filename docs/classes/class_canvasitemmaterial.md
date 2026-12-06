# CanvasItemMaterial

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Material](class_material.md)

**A material for [CanvasItem](class_canvasitem.md)s.**

## Description

[CanvasItemMaterial](class_canvasitemmaterial.md)s provide a means of modifying the textures associated with a CanvasItem. They specialize in describing blend and lighting behaviors for textures. Use a [ShaderMaterial](class_shadermaterial.md) to more fully customize a material's interactions with a [CanvasItem](class_canvasitem.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `blend_mode` | `0` |
| [int](class_int.md) | `light_mode` | `0` |
| [int](class_int.md) | `particles_anim_h_frames` | `—` |
| [bool](class_bool.md) | `particles_anim_loop` | `—` |
| [int](class_int.md) | `particles_anim_v_frames` | `—` |
| [bool](class_bool.md) | `particles_animation` | `false` |

## Enumerations & Constants

- [BlendMode] `BLEND_MODE_MIX = 0` — Mix blending mode. Colors are assumed to be independent of the alpha (opacity) value.
- [BlendMode] `BLEND_MODE_ADD = 1` — Additive blending mode.
- [BlendMode] `BLEND_MODE_SUB = 2` — Subtractive blending mode.
- [BlendMode] `BLEND_MODE_MUL = 3` — Multiplicative blending mode.
- [BlendMode] `BLEND_MODE_PREMULT_ALPHA = 4` — Mix blending mode. Colors are assumed to be premultiplied by the alpha (opacity) value.
- [LightMode] `LIGHT_MODE_NORMAL = 0` — Render the material using both light and non-light sensitive material properties.
- [LightMode] `LIGHT_MODE_UNSHADED = 1` — Render the material as if there were no light.
- [LightMode] `LIGHT_MODE_LIGHT_ONLY = 2` — Render the material as if there were only light.

## Property Descriptions

### `blend_mode` (`int`)

The manner in which a material's rendering is applied to underlying textures.

### `light_mode` (`int`)

The manner in which material reacts to lighting.

### `particles_anim_h_frames` (`int`)

The number of columns in the spritesheet assigned as [Texture2D](class_texture2d.md) for a [GPUParticles2D](class_gpuparticles2d.md) or [CPUParticles2D](class_cpuparticles2d.md).
			**Note:** This property is only used and visible in the editor if `particles_animation` is `true`.

### `particles_anim_loop` (`bool`)

If `true`, the particles animation will loop.
			**Note:** This property is only used and visible in the editor if `particles_animation` is `true`.

### `particles_anim_v_frames` (`int`)

The number of rows in the spritesheet assigned as [Texture2D](class_texture2d.md) for a [GPUParticles2D](class_gpuparticles2d.md) or [CPUParticles2D](class_cpuparticles2d.md).
			**Note:** This property is only used and visible in the editor if `particles_animation` is `true`.

### `particles_animation` (`bool`)

If `true`, enable spritesheet-based animation features when assigned to [GPUParticles2D](class_gpuparticles2d.md) and [CPUParticles2D](class_cpuparticles2d.md) nodes. The `ParticleProcessMaterial.anim_speed_max` or `CPUParticles2D.anim_speed_max` should also be set to a positive value for the animation to play.
			This property (and other `particles_anim_*` properties that depend on it) has no effect on other types of nodes.

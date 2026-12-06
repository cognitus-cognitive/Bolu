# GPUParticlesCollision3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualInstance3D](class_visualinstance3d.md)

**Abstract base class for 3D particle collision shapes affecting [GPUParticles3D](class_gpuparticles3d.md) nodes.**

## Description

Particle collision shapes can be used to make particles stop or bounce against them.
		Particle collision shapes work in real-time and can be moved, rotated and scaled during gameplay. Unlike attractors, non-uniform scaling of collision shapes is *not* supported.
		Particle collision shapes can be temporarily disabled by hiding them.
		**Note:** `ParticleProcessMaterial.collision_mode` must be `ParticleProcessMaterial.COLLISION_RIGID` or `ParticleProcessMaterial.COLLISION_HIDE_ON_CONTACT` on the [GPUParticles3D](class_gpuparticles3d.md)'s process material for collision to work.
		**Note:** Particle collision only affects [GPUParticles3D](class_gpuparticles3d.md), not [CPUParticles3D](class_cpuparticles3d.md).
		**Note:** Particles pushed by a collider that is being moved will not be interpolated, which can result in visible stuttering. This can be alleviated by setting `GPUParticles3D.fixed_fps` to `0` or a value that matches or exceeds the target framerate.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `cull_mask` | `4294967295` |

## Property Descriptions

### `cull_mask` (`int`)

The particle rendering layers (`VisualInstance3D.layers`) that will be affected by the collision shape. By default, all particles that have `ParticleProcessMaterial.collision_mode` set to `ParticleProcessMaterial.COLLISION_RIGID` or `ParticleProcessMaterial.COLLISION_HIDE_ON_CONTACT` will be affected by a collision shape.
			After configuring particle nodes accordingly, specific layers can be unchecked to prevent certain particles from being affected by colliders. For example, this can be used if you're using a collider as part of a spell effect but don't want the collider to affect unrelated weather particles at the same position.
			Particle collision can also be disabled on a per-process material basis by setting `ParticleProcessMaterial.collision_mode` on the [GPUParticles3D](class_gpuparticles3d.md) node.

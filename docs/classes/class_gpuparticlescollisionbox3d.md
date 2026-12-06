# GPUParticlesCollisionBox3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [GPUParticlesCollision3D](class_gpuparticlescollision3d.md)

**A box-shaped 3D particle collision shape affecting [GPUParticles3D](class_gpuparticles3d.md) nodes.**

## Description

A box-shaped 3D particle collision shape affecting [GPUParticles3D](class_gpuparticles3d.md) nodes.
		Particle collision shapes work in real-time and can be moved, rotated and scaled during gameplay. Unlike attractors, non-uniform scaling of collision shapes is *not* supported.
		**Note:** `ParticleProcessMaterial.collision_mode` must be `ParticleProcessMaterial.COLLISION_RIGID` or `ParticleProcessMaterial.COLLISION_HIDE_ON_CONTACT` on the [GPUParticles3D](class_gpuparticles3d.md)'s process material for collision to work.
		**Note:** Particle collision only affects [GPUParticles3D](class_gpuparticles3d.md), not [CPUParticles3D](class_cpuparticles3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector3](class_vector3.md) | `size` | `Vector3(2, 2, 2)` |

## Property Descriptions

### `size` (`Vector3`)

The collision box's size in 3D units.

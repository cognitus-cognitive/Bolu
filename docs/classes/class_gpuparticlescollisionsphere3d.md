# GPUParticlesCollisionSphere3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [GPUParticlesCollision3D](class_gpuparticlescollision3d.md)

**A sphere-shaped 3D particle collision shape affecting [GPUParticles3D](class_gpuparticles3d.md) nodes.**

## Description

A sphere-shaped 3D particle collision shape affecting [GPUParticles3D](class_gpuparticles3d.md) nodes.
		Particle collision shapes work in real-time and can be moved, rotated and scaled during gameplay. Unlike attractors, non-uniform scaling of collision shapes is *not* supported.
		**Note:** `ParticleProcessMaterial.collision_mode` must be `ParticleProcessMaterial.COLLISION_RIGID` or `ParticleProcessMaterial.COLLISION_HIDE_ON_CONTACT` on the [GPUParticles3D](class_gpuparticles3d.md)'s process material for collision to work.
		**Note:** Particle collision only affects [GPUParticles3D](class_gpuparticles3d.md), not [CPUParticles3D](class_cpuparticles3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `radius` | `1.0` |

## Property Descriptions

### `radius` (`float`)

The collision sphere's radius in 3D units.

# GPUParticlesAttractorBox3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [GPUParticlesAttractor3D](class_gpuparticlesattractor3d.md)

**A box-shaped attractor that influences particles from [GPUParticles3D](class_gpuparticles3d.md) nodes.**

## Description

A box-shaped attractor that influences particles from [GPUParticles3D](class_gpuparticles3d.md) nodes. Can be used to attract particles towards its origin, or to push them away from its origin.
		Particle attractors work in real-time and can be moved, rotated and scaled during gameplay. Unlike collision shapes, non-uniform scaling of attractors is also supported.
		**Note:** Particle attractors only affect [GPUParticles3D](class_gpuparticles3d.md), not [CPUParticles3D](class_cpuparticles3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector3](class_vector3.md) | `size` | `Vector3(2, 2, 2)` |

## Property Descriptions

### `size` (`Vector3`)

The attractor box's size in 3D units.

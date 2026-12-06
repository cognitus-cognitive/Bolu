# GPUParticlesAttractorVectorField3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [GPUParticlesAttractor3D](class_gpuparticlesattractor3d.md)

**A box-shaped attractor with varying directions and strengths defined in it that influences particles from [GPUParticles3D](class_gpuparticles3d.md) nodes.**

## Description

A box-shaped attractor with varying directions and strengths defined in it that influences particles from [GPUParticles3D](class_gpuparticles3d.md) nodes.
		Unlike [GPUParticlesAttractorBox3D](class_gpuparticlesattractorbox3d.md), [GPUParticlesAttractorVectorField3D](class_gpuparticlesattractorvectorfield3d.md) uses a `texture` to affect attraction strength within the box. This can be used to create complex attraction scenarios where particles travel in different directions depending on their location. This can be useful for weather effects such as sandstorms.
		Particle attractors work in real-time and can be moved, rotated and scaled during gameplay. Unlike collision shapes, non-uniform scaling of attractors is also supported.
		**Note:** Particle attractors only affect [GPUParticles3D](class_gpuparticles3d.md), not [CPUParticles3D](class_cpuparticles3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector3](class_vector3.md) | `size` | `Vector3(2, 2, 2)` |
| [Texture3D](class_texture3d.md) | `texture` | `—` |

## Property Descriptions

### `size` (`Vector3`)

The size of the vector field box in 3D units.

### `texture` (`Texture3D`)

The 3D texture to be used. Values are linearly interpolated between the texture's pixels.
			**Note:** To get better performance, the 3D texture's resolution should reflect the `size` of the attractor. Since particle attraction is usually low-frequency data, the texture can be kept at a low resolution such as 64×64×64.

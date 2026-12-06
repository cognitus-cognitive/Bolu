# GPUParticlesAttractorSphere3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [GPUParticlesAttractor3D](class_gpuparticlesattractor3d.md)

**A spheroid-shaped attractor that influences particles from [GPUParticles3D](class_gpuparticles3d.md) nodes.**

## Description

A spheroid-shaped attractor that influences particles from [GPUParticles3D](class_gpuparticles3d.md) nodes. Can be used to attract particles towards its origin, or to push them away from its origin.
		Particle attractors work in real-time and can be moved, rotated and scaled during gameplay. Unlike collision shapes, non-uniform scaling of attractors is also supported.
		**Note:** Particle attractors only affect [GPUParticles3D](class_gpuparticles3d.md), not [CPUParticles3D](class_cpuparticles3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `radius` | `1.0` |

## Property Descriptions

### `radius` (`float`)

The attractor sphere's radius in 3D units.
			**Note:** Stretched ellipses can be obtained by using non-uniform scaling on the [GPUParticlesAttractorSphere3D](class_gpuparticlesattractorsphere3d.md) node.

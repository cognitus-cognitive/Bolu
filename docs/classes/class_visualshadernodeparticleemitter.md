# VisualShaderNodeParticleEmitter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNode](class_visualshadernode.md)

**A base class for particle emitters.**

## Description

Particle emitter nodes can be used in "start" step of particle shaders and they define the starting position of the particles. Connect them to the Position output port.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `mode_2d` | `false` |

## Property Descriptions

### `mode_2d` (`bool`)

If `true`, the result of this emitter is projected to 2D space. By default it is `false` and meant for use in 3D space.

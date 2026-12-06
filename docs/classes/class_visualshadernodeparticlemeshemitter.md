# VisualShaderNodeParticleMeshEmitter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNodeParticleEmitter](class_visualshadernodeparticleemitter.md)

**A visual shader node that makes particles emitted in a shape defined by a [Mesh](class_mesh.md).**

## Description

[VisualShaderNodeParticleEmitter](class_visualshadernodeparticleemitter.md) that makes the particles emitted in a shape of the assigned `mesh`. It will emit from the mesh's surfaces, either all or only the specified one.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Mesh](class_mesh.md) | `mesh` | `—` |
| [int](class_int.md) | `surface_index` | `0` |
| [bool](class_bool.md) | `use_all_surfaces` | `true` |

## Property Descriptions

### `mesh` (`Mesh`)

The [Mesh](class_mesh.md) that defines emission shape.

### `surface_index` (`int`)

Index of the surface that emits particles. `use_all_surfaces` must be `false` for this to take effect.

### `use_all_surfaces` (`bool`)

If `true`, the particles will emit from all surfaces of the mesh.

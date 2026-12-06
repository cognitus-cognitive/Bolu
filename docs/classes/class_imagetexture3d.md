# ImageTexture3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture3D](class_texture3d.md)

**Texture with 3 dimensions.**

## Description

[ImageTexture3D](class_imagetexture3d.md) is a 3-dimensional [ImageTexture](class_imagetexture.md) that has a width, height, and depth. See also [ImageTextureLayered](class_imagetexturelayered.md).
		3D textures are typically used to store density maps for [FogMaterial](class_fogmaterial.md), color correction LUTs for [Environment](class_environment.md), vector fields for [GPUParticlesAttractorVectorField3D](class_gpuparticlesattractorvectorfield3d.md) and collision maps for [GPUParticlesCollisionSDF3D](class_gpuparticlescollisionsdf3d.md). 3D textures can also be used in custom shaders.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `create(format: int, width: int, height: int, depth: int, use_mipmaps: bool, data: Image[])` |
| `void` | `update(data: Image[])` |

## Method Descriptions

### `create(format: int, width: int, height: int, depth: int, use_mipmaps: bool, data: Image[])`

Creates the [ImageTexture3D](class_imagetexture3d.md) with specified `format`, `width`, `height`, and `depth`. If `use_mipmaps` is `true`, generates mipmaps for the [ImageTexture3D](class_imagetexture3d.md).

### `update(data: Image[])`

Replaces the texture's existing data with the layers specified in `data`. The size of `data` must match the parameters that were used for `create`. In other words, the texture cannot be resized or have its format changed by calling `update`.

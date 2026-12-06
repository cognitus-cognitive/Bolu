# CompressedTexture3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture3D](class_texture3d.md)

**Texture with 3 dimensions, optionally compressed.**

## Description

[CompressedTexture3D](class_compressedtexture3d.md) is the VRAM-compressed counterpart of [ImageTexture3D](class_imagetexture3d.md). The file extension for [CompressedTexture3D](class_compressedtexture3d.md) files is `.ctex3d`. This file format is internal to Bolu; it is created by importing other image formats with the import system.
		[CompressedTexture3D](class_compressedtexture3d.md) uses VRAM compression, which allows to reduce memory usage on the GPU when rendering the texture. This also improves loading times, as VRAM-compressed textures are faster to load compared to textures using lossless compression. VRAM compression can exhibit noticeable artifacts and is intended to be used for 3D rendering, not 2D.
		See [Texture3D](class_texture3d.md) for a general description of 3D textures.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `load_path` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `load(path: String)` |

## Property Descriptions

### `load_path` (`String`)

The [CompressedTexture3D](class_compressedtexture3d.md)'s file path to a `.ctex3d` file.

## Method Descriptions

### `load(path: String)`

Loads the texture from the specified `path`.

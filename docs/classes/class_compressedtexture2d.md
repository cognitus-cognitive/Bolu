# CompressedTexture2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture2D](class_texture2d.md)

**Texture with 2 dimensions, optionally compressed.**

## Description

A texture that is loaded from a `.ctex` file. This file format is internal to Bolu; it is created by importing other image formats with the import system. [CompressedTexture2D](class_compressedtexture2d.md) can use one of 4 compression methods (including a lack of any compression):
		- Lossless (WebP or PNG, uncompressed on the GPU)
		- Lossy (WebP, uncompressed on the GPU)
		- VRAM Compressed (compressed on the GPU)
		- VRAM Uncompressed (uncompressed on the GPU)
		- Basis Universal (compressed on the GPU. Lower file sizes than VRAM Compressed, but slower to compress and lower quality than VRAM Compressed)
		Only **VRAM Compressed** actually reduces the memory usage on the GPU. The **Lossless** and **Lossy** compression methods will reduce the required storage on disk, but they will not reduce memory usage on the GPU as the texture is sent to the GPU uncompressed.
		Using **VRAM Compressed** also improves loading times, as VRAM-compressed textures are faster to load compared to textures using lossless or lossy compression. VRAM compression can exhibit noticeable artifacts and is intended to be used for 3D rendering, not 2D.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `load_path` | `""` |
| [bool](class_bool.md) | `resource_local_to_scene` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `load(path: String)` |

## Property Descriptions

### `load_path` (`String`)

The [CompressedTexture2D](class_compressedtexture2d.md)'s file path to a `.ctex` file.

## Method Descriptions

### `load(path: String)`

Loads the texture from the specified `path`.

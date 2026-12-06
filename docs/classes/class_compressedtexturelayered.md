# CompressedTextureLayered

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [TextureLayered](class_texturelayered.md)

**Base class for texture arrays that can optionally be compressed.**

## Description

Base class for [CompressedTexture2DArray](class_compressedtexture2darray.md) and [CompressedTexture3D](class_compressedtexture3d.md). Cannot be used directly, but contains all the functions necessary for accessing the derived resource types. See also [TextureLayered](class_texturelayered.md).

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

The path the texture should be loaded from.

## Method Descriptions

### `load(path: String)`

Loads the texture at `path`.

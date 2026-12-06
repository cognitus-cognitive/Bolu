# TextureLayered

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture](class_texture.md)

**Base class for texture types which contain the data of multiple [Image](class_image.md)s. Each image is of the same size and format.**

## Description

Base class for [ImageTextureLayered](class_imagetexturelayered.md) and [CompressedTextureLayered](class_compressedtexturelayered.md). Cannot be used directly, but contains all the functions necessary for accessing the derived resource types. See also [Texture3D](class_texture3d.md).
		Data is set on a per-layer basis. For [Texture2DArray](class_texture2darray.md)s, the layer specifies the array layer.
		All images need to have the same width, height and number of mipmap levels.
		A [TextureLayered](class_texturelayered.md) can be loaded with `ResourceLoader.load`.
		Internally, Bolu maps these files to their respective counterparts in the target rendering driver (Vulkan, OpenGL3).

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `_get_format() virtual required const` |
| [int](class_int.md) | `_get_height() virtual required const` |
| [Image](class_image.md) | `_get_layer_data(layer_index: int) virtual required const` |
| [int](class_int.md) | `_get_layered_type() virtual required const` |
| [int](class_int.md) | `_get_layers() virtual required const` |
| [int](class_int.md) | `_get_width() virtual required const` |
| [bool](class_bool.md) | `_has_mipmaps() virtual required const` |
| [int](class_int.md) | `get_format() const` |
| [int](class_int.md) | `get_height() const` |
| [Image](class_image.md) | `get_layer_data(layer: int) const` |
| [int](class_int.md) | `get_layered_type() const` |
| [int](class_int.md) | `get_layers() const` |
| [int](class_int.md) | `get_width() const` |
| [bool](class_bool.md) | `has_mipmaps() const` |

## Enumerations & Constants

- [LayeredType] `LAYERED_TYPE_2D_ARRAY = 0` — Texture is a generic [Texture2DArray](class_texture2darray.md).
- [LayeredType] `LAYERED_TYPE_CUBEMAP = 1` — Texture is a [Cubemap](class_cubemap.md), with each side in its own layer (6 in total).
- [LayeredType] `LAYERED_TYPE_CUBEMAP_ARRAY = 2` — Texture is a [CubemapArray](class_cubemaparray.md), with each cubemap being made of 6 layers.

## Method Descriptions

### `_get_format() virtual required const`

Called when the [TextureLayered](class_texturelayered.md)'s format is queried.

### `_get_height() virtual required const`

Called when the [TextureLayered](class_texturelayered.md)'s height is queried.

### `_get_layer_data(layer_index: int) virtual required const`

Called when the data for a layer in the [TextureLayered](class_texturelayered.md) is queried.

### `_get_layered_type() virtual required const`

Called when the layers' type in the [TextureLayered](class_texturelayered.md) is queried.

### `_get_layers() virtual required const`

Called when the number of layers in the [TextureLayered](class_texturelayered.md) is queried.

### `_get_width() virtual required const`

Called when the [TextureLayered](class_texturelayered.md)'s width queried.

### `_has_mipmaps() virtual required const`

Called when the presence of mipmaps in the [TextureLayered](class_texturelayered.md) is queried.

### `get_format() const`

Returns the current format being used by this texture.

### `get_height() const`

Returns the height of the texture in pixels. Height is typically represented by the Y axis.

### `get_layer_data(layer: int) const`

Returns an [Image](class_image.md) resource with the data from specified `layer`.

### `get_layered_type() const`

Returns the [TextureLayered](class_texturelayered.md)'s type. The type determines how the data is accessed, with cubemaps having special types.

### `get_layers() const`

Returns the number of referenced [Image](class_image.md)s.

### `get_width() const`

Returns the width of the texture in pixels. Width is typically represented by the X axis.

### `has_mipmaps() const`

Returns `true` if the layers have generated mipmaps.

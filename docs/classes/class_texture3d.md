# Texture3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture](class_texture.md)

**Base class for 3-dimensional textures.**

## Description

Base class for [ImageTexture3D](class_imagetexture3d.md) and [CompressedTexture3D](class_compressedtexture3d.md). Cannot be used directly, but contains all the functions necessary for accessing the derived resource types. [Texture3D](class_texture3d.md) is the base class for all 3-dimensional texture types. See also [TextureLayered](class_texturelayered.md).
		All images need to have the same width, height and number of mipmap levels.
		To create such a texture file yourself, reimport your image files using the Bolu Editor import presets.

## Methods

| Return | Signature |
| :--- | :--- |
| `Image[]` | `_get_data() virtual required const` |
| [int](class_int.md) | `_get_depth() virtual required const` |
| [int](class_int.md) | `_get_format() virtual required const` |
| [int](class_int.md) | `_get_height() virtual required const` |
| [int](class_int.md) | `_get_width() virtual required const` |
| [bool](class_bool.md) | `_has_mipmaps() virtual required const` |
| [Resource](class_resource.md) | `create_placeholder() const` |
| `Image[]` | `get_data() const` |
| [int](class_int.md) | `get_depth() const` |
| [int](class_int.md) | `get_format() const` |
| [int](class_int.md) | `get_height() const` |
| [int](class_int.md) | `get_width() const` |
| [bool](class_bool.md) | `has_mipmaps() const` |

## Method Descriptions

### `_get_data() virtual required const`

Called when the [Texture3D](class_texture3d.md)'s data is queried.

### `_get_depth() virtual required const`

Called when the [Texture3D](class_texture3d.md)'s depth is queried.

### `_get_format() virtual required const`

Called when the [Texture3D](class_texture3d.md)'s format is queried.

### `_get_height() virtual required const`

Called when the [Texture3D](class_texture3d.md)'s height is queried.

### `_get_width() virtual required const`

Called when the [Texture3D](class_texture3d.md)'s width is queried.

### `_has_mipmaps() virtual required const`

Called when the presence of mipmaps in the [Texture3D](class_texture3d.md) is queried.

### `create_placeholder() const`

Creates a placeholder version of this resource ([PlaceholderTexture3D](class_placeholdertexture3d.md)).

### `get_data() const`

Returns the [Texture3D](class_texture3d.md)'s data as an array of [Image](class_image.md)s. Each [Image](class_image.md) represents a *slice* of the [Texture3D](class_texture3d.md), with different slices mapping to different depth (Z axis) levels.

### `get_depth() const`

Returns the [Texture3D](class_texture3d.md)'s depth in pixels. Depth is typically represented by the Z axis (a dimension not present in [Texture2D](class_texture2d.md)).

### `get_format() const`

Returns the current format being used by this texture.

### `get_height() const`

Returns the [Texture3D](class_texture3d.md)'s height in pixels. Width is typically represented by the Y axis.

### `get_width() const`

Returns the [Texture3D](class_texture3d.md)'s width in pixels. Width is typically represented by the X axis.

### `has_mipmaps() const`

Returns `true` if the [Texture3D](class_texture3d.md) has generated mipmaps.

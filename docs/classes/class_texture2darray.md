# Texture2DArray

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [ImageTextureLayered](class_imagetexturelayered.md)

**A single texture resource which consists of multiple, separate images. Each image has the same dimensions and number of mipmap levels.**

## Description

A Texture2DArray is different from a Texture3D: The Texture2DArray does not support trilinear interpolation between the [Image](class_image.md)s, i.e. no blending. See also [Cubemap](class_cubemap.md) and [CubemapArray](class_cubemaparray.md), which are texture arrays with specialized cubemap functions.
		A Texture2DArray is also different from an [AtlasTexture](class_atlastexture.md): In a Texture2DArray, all images are treated separately. In an atlas, the regions (i.e. the single images) can be of different sizes. Furthermore, you usually need to add a padding around the regions, to prevent accidental UV mapping to more than one region. The same goes for mipmapping: Mipmap chains are handled separately for each layer. In an atlas, the slicing has to be done manually in the fragment shader.
		To create such a texture file yourself, reimport your image files using the Bolu Editor import presets. To create a Texture2DArray from code, use `ImageTextureLayered.create_from_images` on an instance of the Texture2DArray class.

## Methods

| Return | Signature |
| :--- | :--- |
| [Resource](class_resource.md) | `create_placeholder() const` |

## Method Descriptions

### `create_placeholder() const`

Creates a placeholder version of this resource ([PlaceholderTexture2DArray](class_placeholdertexture2darray.md)).

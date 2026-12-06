# RDTextureFormat

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Texture format (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

This object is used by [RenderingDevice](class_renderingdevice.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `array_layers` | `1` |
| [int](class_int.md) | `depth` | `1` |
| [int](class_int.md) | `format` | `8` |
| [int](class_int.md) | `height` | `1` |
| [bool](class_bool.md) | `is_discardable` | `false` |
| [bool](class_bool.md) | `is_resolve_buffer` | `false` |
| [int](class_int.md) | `mipmaps` | `1` |
| [int](class_int.md) | `samples` | `0` |
| [int](class_int.md) | `texture_type` | `1` |
| [int](class_int.md) | `usage_bits` | `0` |
| [int](class_int.md) | `width` | `1` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_shareable_format(format: int)` |
| `void` | `remove_shareable_format(format: int)` |

## Property Descriptions

### `array_layers` (`int`)

The number of layers in the texture. Only relevant for 2D texture arrays.

### `depth` (`int`)

The texture's depth (in pixels). This is always `1` for 2D textures.

### `format` (`int`)

The texture's pixel data format.

### `height` (`int`)

The texture's height (in pixels).

### `is_discardable` (`bool`)

If a texture is discardable, its contents do not need to be preserved between frames. This flag is only relevant when the texture is used as target in a draw list.
			This information is used by [RenderingDevice](class_renderingdevice.md) to figure out if a texture's contents can be discarded, eliminating unnecessary writes to memory and boosting performance.

### `is_resolve_buffer` (`bool`)

The texture will be used as the destination of a resolve operation.

### `mipmaps` (`int`)

The number of mipmaps available in the texture.

### `samples` (`int`)

The number of samples used when sampling the texture.

### `texture_type` (`int`)

The texture type.

### `usage_bits` (`int`)

The texture's usage bits, which determine what can be done using the texture.

### `width` (`int`)

The texture's width (in pixels).

## Method Descriptions

### `add_shareable_format(format: int)`

Adds `format` as a valid format for the corresponding [RDTextureView](class_rdtextureview.md)'s `RDTextureView.format_override` property. If any format is added as shareable, then the main `format` must also be added.

### `remove_shareable_format(format: int)`

Removes `format` from the list of valid formats that the corresponding [RDTextureView](class_rdtextureview.md)'s `RDTextureView.format_override` property can be set to.

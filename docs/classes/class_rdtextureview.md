# RDTextureView

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Texture view (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

This object is used by [RenderingDevice](class_renderingdevice.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `format_override` | `232` |
| [int](class_int.md) | `swizzle_a` | `6` |
| [int](class_int.md) | `swizzle_b` | `5` |
| [int](class_int.md) | `swizzle_g` | `4` |
| [int](class_int.md) | `swizzle_r` | `3` |

## Property Descriptions

### `format_override` (`int`)

Optional override for the data format to return sampled values in. The corresponding [RDTextureFormat](class_rdtextureformat.md) must have had this added as a shareable format. The default value of `RenderingDevice.DATA_FORMAT_MAX` does not override the format.

### `swizzle_a` (`int`)

The channel to sample when sampling the alpha channel.

### `swizzle_b` (`int`)

The channel to sample when sampling the blue color channel.

### `swizzle_g` (`int`)

The channel to sample when sampling the green color channel.

### `swizzle_r` (`int`)

The channel to sample when sampling the red color channel.

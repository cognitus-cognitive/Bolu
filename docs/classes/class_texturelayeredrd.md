# TextureLayeredRD

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [TextureLayered](class_texturelayered.md)

**Abstract base class for layered texture RD types.**

## Description

Base class for [Texture2DArrayRD](class_texture2darrayrd.md), [TextureCubemapRD](class_texturecubemaprd.md) and [TextureCubemapArrayRD](class_texturecubemaparrayrd.md). Cannot be used directly, but contains all the functions necessary for accessing the derived resource types.
		**Note:** [TextureLayeredRD](class_texturelayeredrd.md) is intended for low-level usage with [RenderingDevice](class_renderingdevice.md). For most use cases, use [TextureLayered](class_texturelayered.md) instead.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [RID](class_rid.md) | `texture_rd_rid` | `—` |

## Property Descriptions

### `texture_rd_rid` (`RID`)

The RID of the texture object created on the [RenderingDevice](class_renderingdevice.md).

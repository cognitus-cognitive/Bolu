# Texture2DRD

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture2D](class_texture2d.md)

**Texture for 2D that is bound to a texture created on the [RenderingDevice](class_renderingdevice.md).**

## Description

This texture class allows you to use a 2D texture created directly on the [RenderingDevice](class_renderingdevice.md) as a texture for materials, meshes, etc.
		**Note:** [Texture2DRD](class_texture2drd.md) is intended for low-level usage with [RenderingDevice](class_renderingdevice.md). For most use cases, use [Texture2D](class_texture2d.md) instead.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `resource_local_to_scene` | `false` |
| [RID](class_rid.md) | `texture_rd_rid` | `—` |

## Property Descriptions

### `texture_rd_rid` (`RID`)

The RID of the texture object created on the [RenderingDevice](class_renderingdevice.md).

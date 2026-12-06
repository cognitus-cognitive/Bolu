# Texture3DRD

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture3D](class_texture3d.md)

**Texture for 3D that is bound to a texture created on the [RenderingDevice](class_renderingdevice.md).**

## Description

This texture class allows you to use a 3D texture created directly on the [RenderingDevice](class_renderingdevice.md) as a texture for materials, meshes, etc.
		**Note:** [Texture3DRD](class_texture3drd.md) is intended for low-level usage with [RenderingDevice](class_renderingdevice.md). For most use cases, use [Texture3D](class_texture3d.md) instead.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [RID](class_rid.md) | `texture_rd_rid` | `—` |

## Property Descriptions

### `texture_rd_rid` (`RID`)

The RID of the texture object created on the [RenderingDevice](class_renderingdevice.md).

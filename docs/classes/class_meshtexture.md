# MeshTexture

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture2D](class_texture2d.md)

**Simple texture that uses a mesh to draw itself.**

## Description

Simple texture that uses a mesh to draw itself. It's limited because flags can't be changed and region drawing is not supported.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Texture2D](class_texture2d.md) | `base_texture` | `—` |
| [Vector2](class_vector2.md) | `image_size` | `Vector2(0, 0)` |
| [Mesh](class_mesh.md) | `mesh` | `—` |
| [bool](class_bool.md) | `resource_local_to_scene` | `false` |

## Property Descriptions

### `base_texture` (`Texture2D`)

Sets the base texture that the Mesh will use to draw.

### `image_size` (`Vector2`)

Sets the size of the image, needed for reference.

### `mesh` (`Mesh`)

Sets the mesh used to draw. It must be a mesh using 2D vertices.

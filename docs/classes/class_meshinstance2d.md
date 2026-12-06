# MeshInstance2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**Node used for displaying a [Mesh](class_mesh.md) in 2D.**

## Description

Node used for displaying a [Mesh](class_mesh.md) in 2D. This can be faster to render compared to displaying a [Sprite2D](class_sprite2d.md) node with large transparent areas, especially if the node takes up a lot of space on screen at high viewport resolutions. This is because using a mesh designed to fit the sprite's opaque areas will reduce GPU fill rate utilization (at the cost of increased vertex processing utilization).
		When a [Mesh](class_mesh.md) has to be instantiated more than thousands of times close to each other, consider using a [MultiMesh](class_multimesh.md) in a [MultiMeshInstance2D](class_multimeshinstance2d.md) instead.
		A [MeshInstance2D](class_meshinstance2d.md) can be created from an existing [Sprite2D](class_sprite2d.md) via a tool in the editor toolbar. Select the [Sprite2D](class_sprite2d.md) node, then choose **Sprite2D > Convert to MeshInstance2D** at the top of the 2D editor viewport.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Mesh](class_mesh.md) | `mesh` | `—` |
| [Texture2D](class_texture2d.md) | `texture` | `—` |

## Signals

- **`texture_changed()`** — Emitted when the `texture` is changed.

## Property Descriptions

### `mesh` (`Mesh`)

The [Mesh](class_mesh.md) that will be drawn by the [MeshInstance2D](class_meshinstance2d.md).

### `texture` (`Texture2D`)

The [Texture2D](class_texture2d.md) that will be used if using the default [CanvasItemMaterial](class_canvasitemmaterial.md). Can be accessed as `TEXTURE` in CanvasItem shader.

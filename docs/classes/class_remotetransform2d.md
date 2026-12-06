# RemoteTransform2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**RemoteTransform2D pushes its own [Transform2D](class_transform2d.md) to another [Node2D](class_node2d.md) derived node in the scene.**

## Description

RemoteTransform2D pushes its own [Transform2D](class_transform2d.md) to another [Node2D](class_node2d.md) derived node (called the remote node) in the scene.
		It can be set to update another node's position, rotation and/or scale. It can use either global or local coordinates.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [NodePath](class_nodepath.md) | `remote_path` | `NodePath("")` |
| [bool](class_bool.md) | `update_position` | `true` |
| [bool](class_bool.md) | `update_rotation` | `true` |
| [bool](class_bool.md) | `update_scale` | `true` |
| [bool](class_bool.md) | `use_global_coordinates` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `force_update_cache()` |

## Property Descriptions

### `remote_path` (`NodePath`)

The [NodePath](class_nodepath.md) to the remote node, relative to the RemoteTransform2D's position in the scene.

### `update_position` (`bool`)

If `true`, the remote node's position is updated.

### `update_rotation` (`bool`)

If `true`, the remote node's rotation is updated.

### `update_scale` (`bool`)

If `true`, the remote node's scale is updated.

### `use_global_coordinates` (`bool`)

If `true`, global coordinates are used. If `false`, local coordinates are used.

## Method Descriptions

### `force_update_cache()`

[RemoteTransform2D](class_remotetransform2d.md) caches the remote node. It may not notice if the remote node disappears; `force_update_cache` forces it to update the cache again.

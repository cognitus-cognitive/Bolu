# MultiplayerSynchronizer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node](class_node.md)

**Synchronizes properties from the multiplayer authority to the remote peers.**

## Description

By default, [MultiplayerSynchronizer](class_multiplayersynchronizer.md) synchronizes configured properties to all peers.
		Visibility can be handled directly with `set_visibility_for` or as-needed with `add_visibility_filter` and `update_visibility`.
		[MultiplayerSpawner](class_multiplayerspawner.md)s will handle nodes according to visibility of synchronizers as long as the node at `root_path` was spawned by one.
		Internally, [MultiplayerSynchronizer](class_multiplayersynchronizer.md) uses `MultiplayerAPI.object_configuration_add` to notify synchronization start passing the [Node](class_node.md) at `root_path` as the `object` and itself as the `configuration`, and uses `MultiplayerAPI.object_configuration_remove` to notify synchronization end in a similar way.
		**Note:** Synchronization is not supported for [Object](class_object.md) type properties, like [Resource](class_resource.md). Properties that are unique to each peer, like the instance IDs of [Object](class_object.md)s (see `Object.get_instance_id`) or [RID](class_rid.md)s, will also not work in synchronization.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `delta_interval` | `0.0` |
| [bool](class_bool.md) | `public_visibility` | `true` |
| [SceneReplicationConfig](class_scenereplicationconfig.md) | `replication_config` | `—` |
| [float](class_float.md) | `replication_interval` | `0.0` |
| [NodePath](class_nodepath.md) | `root_path` | `NodePath("..")` |
| [int](class_int.md) | `visibility_update_mode` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_visibility_filter(filter: Callable)` |
| [bool](class_bool.md) | `get_visibility_for(peer: int) const` |
| `void` | `remove_visibility_filter(filter: Callable)` |
| `void` | `set_visibility_for(peer: int, visible: bool)` |
| `void` | `update_visibility(for_peer: int = 0)` |

## Signals

- **`delta_synchronized()`** — Emitted when a new delta synchronization state is received by this synchronizer after the properties have been updated.
- **`synchronized()`** — Emitted when a new synchronization state is received by this synchronizer after the properties have been updated.
- **`visibility_changed(for_peer: int)`** — Emitted when visibility of `for_peer` is updated. See `update_visibility`.

## Enumerations & Constants

- [VisibilityUpdateMode] `VISIBILITY_PROCESS_IDLE = 0` — Visibility filters are updated during process frames (see `Node.NOTIFICATION_INTERNAL_PROCESS`).
- [VisibilityUpdateMode] `VISIBILITY_PROCESS_PHYSICS = 1` — Visibility filters are updated during physics frames (see `Node.NOTIFICATION_INTERNAL_PHYSICS_PROCESS`).
- [VisibilityUpdateMode] `VISIBILITY_PROCESS_NONE = 2` — Visibility filters are not updated automatically, and must be updated manually by calling `update_visibility`.

## Property Descriptions

### `delta_interval` (`float`)

Time interval between delta synchronizations. Used when the replication is set to `SceneReplicationConfig.REPLICATION_MODE_ON_CHANGE`. If set to `0.0` (the default), delta synchronizations happen every network process frame.

### `public_visibility` (`bool`)

Whether synchronization should be visible to all peers by default. See `set_visibility_for` and `add_visibility_filter` for ways of configuring fine-grained visibility options.

### `replication_config` (`SceneReplicationConfig`)

Resource containing which properties to synchronize.

### `replication_interval` (`float`)

Time interval between synchronizations. Used when the replication is set to `SceneReplicationConfig.REPLICATION_MODE_ALWAYS`. If set to `0.0` (the default), synchronizations happen every network process frame.

### `root_path` (`NodePath`)

Node path that replicated properties are relative to.
			If `root_path` was spawned by a [MultiplayerSpawner](class_multiplayerspawner.md), the node will be also be spawned and despawned based on this synchronizer visibility options.

### `visibility_update_mode` (`int`)

Specifies when visibility filters are updated.

## Method Descriptions

### `add_visibility_filter(filter: Callable)`

Adds a peer visibility filter for this synchronizer.
				`filter` should take a peer ID [int](class_int.md) and return a [bool](class_bool.md).

### `get_visibility_for(peer: int) const`

Queries the current visibility for peer `peer`.

### `remove_visibility_filter(filter: Callable)`

Removes a peer visibility filter from this synchronizer.

### `set_visibility_for(peer: int, visible: bool)`

Sets the visibility of `peer` to `visible`. If `peer` is `0`, the value of `public_visibility` will be updated instead.

### `update_visibility(for_peer: int = 0)`

Updates the visibility of `for_peer` according to visibility filters. If `for_peer` is `0` (the default), all peers' visibilties are updated.

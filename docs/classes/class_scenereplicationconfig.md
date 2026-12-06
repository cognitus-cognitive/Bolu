# SceneReplicationConfig

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Configuration for properties to synchronize with a [MultiplayerSynchronizer](class_multiplayersynchronizer.md).**

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_property(path: NodePath, index: int = -1)` |
| `NodePath[]` | `get_properties() const` |
| [bool](class_bool.md) | `has_property(path: NodePath) const` |
| [int](class_int.md) | `property_get_index(path: NodePath) const` |
| [int](class_int.md) | `property_get_replication_mode(path: NodePath)` |
| [bool](class_bool.md) | `property_get_spawn(path: NodePath)` |
| [bool](class_bool.md) | `property_get_sync(path: NodePath)` |
| [bool](class_bool.md) | `property_get_watch(path: NodePath)` |
| `void` | `property_set_replication_mode(path: NodePath, mode: int)` |
| `void` | `property_set_spawn(path: NodePath, enabled: bool)` |
| `void` | `property_set_sync(path: NodePath, enabled: bool)` |
| `void` | `property_set_watch(path: NodePath, enabled: bool)` |
| `void` | `remove_property(path: NodePath)` |

## Enumerations & Constants

- [ReplicationMode] `REPLICATION_MODE_NEVER = 0` — Do not keep the given property synchronized.
- [ReplicationMode] `REPLICATION_MODE_ALWAYS = 1` — Replicate the given property on process by constantly sending updates using unreliable transfer mode.
- [ReplicationMode] `REPLICATION_MODE_ON_CHANGE = 2` — Replicate the given property on process by sending updates using reliable transfer mode when its value changes.

## Method Descriptions

### `add_property(path: NodePath, index: int = -1)`

Adds the property identified by the given `path` to the list of the properties being synchronized, optionally passing an `index`.
				**Note:** For details on restrictions and limitations on property synchronization, see [MultiplayerSynchronizer](class_multiplayersynchronizer.md).

### `get_properties() const`

Returns a list of synchronized property [NodePath](class_nodepath.md)s.

### `has_property(path: NodePath) const`

Returns `true` if the given `path` is configured for synchronization.

### `property_get_index(path: NodePath) const`

Finds the index of the given `path`.

### `property_get_replication_mode(path: NodePath)`

Returns the replication mode for the property identified by the given `path`.

### `property_get_spawn(path: NodePath)`

Returns `true` if the property identified by the given `path` is configured to be synchronized on spawn.

### `property_get_sync(path: NodePath)`

Returns `true` if the property identified by the given `path` is configured to be synchronized on process.

### `property_get_watch(path: NodePath)`

Returns `true` if the property identified by the given `path` is configured to be reliably synchronized when changes are detected on process.

### `property_set_replication_mode(path: NodePath, mode: int)`

Sets the synchronization mode for the property identified by the given `path`.

### `property_set_spawn(path: NodePath, enabled: bool)`

Sets whether the property identified by the given `path` is configured to be synchronized on spawn.

### `property_set_sync(path: NodePath, enabled: bool)`

Sets whether the property identified by the given `path` is configured to be synchronized on process.

### `property_set_watch(path: NodePath, enabled: bool)`

Sets whether the property identified by the given `path` is configured to be reliably synchronized when changes are detected on process.

### `remove_property(path: NodePath)`

Removes the property identified by the given `path` from the configuration.

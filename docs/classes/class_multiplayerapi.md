# MultiplayerAPI

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**High-level multiplayer API interface.**

## Description

Base class for high-level multiplayer API implementations. See also [MultiplayerPeer](class_multiplayerpeer.md).
		By default, [SceneTree](class_scenetree.md) has a reference to an implementation of this class and uses it to provide multiplayer capabilities (i.e. RPCs) across the whole scene.
		It is possible to override the MultiplayerAPI instance used by specific tree branches by calling the `SceneTree.set_multiplayer` method, effectively allowing to run both client and server in the same scene.
		It is also possible to extend or replace the default implementation via scripting or native extensions. See [MultiplayerAPIExtension](class_multiplayerapiextension.md) for details about extensions, [SceneMultiplayer](class_scenemultiplayer.md) for the details about the default implementation.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [MultiplayerPeer](class_multiplayerpeer.md) | `multiplayer_peer` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| [MultiplayerAPI](class_multiplayerapi.md) | `create_default_interface() static` |
| [StringName](class_stringname.md) | `get_default_interface() static` |
| [PackedInt32Array](class_packedint32array.md) | `get_peers()` |
| [int](class_int.md) | `get_remote_sender_id()` |
| [int](class_int.md) | `get_unique_id()` |
| [bool](class_bool.md) | `has_multiplayer_peer()` |
| [bool](class_bool.md) | `is_server()` |
| [int](class_int.md) | `object_configuration_add(object: Object, configuration: Variant)` |
| [int](class_int.md) | `object_configuration_remove(object: Object, configuration: Variant)` |
| [int](class_int.md) | `poll()` |
| [int](class_int.md) | `rpc(peer: int, object: Object, method: StringName, arguments: Array = [])` |
| `void` | `set_default_interface(interface_name: StringName) static` |

## Signals

- **`connected_to_server()`** — Emitted when this MultiplayerAPI's `multiplayer_peer` successfully connected to a server. Only emitted on clients.
- **`connection_failed()`** — Emitted when this MultiplayerAPI's `multiplayer_peer` fails to establish a connection to a server. Only emitted on clients.
- **`peer_connected(id: int)`** — Emitted when this MultiplayerAPI's `multiplayer_peer` connects with a new peer. ID is the peer ID of the new peer. Clients get notified when other clients connect to the same server. Upon connecting to a server, a client also receives this signal for the server (with ID being 1).
- **`peer_disconnected(id: int)`** — Emitted when this MultiplayerAPI's `multiplayer_peer` disconnects from a peer. Clients get notified when other clients disconnect from the same server.
- **`server_disconnected()`** — Emitted when this MultiplayerAPI's `multiplayer_peer` disconnects from server. Only emitted on clients.

## Enumerations & Constants

- [RPCMode] `RPC_MODE_DISABLED = 0` — Used with `Node.rpc_config` to disable a method or property for all RPC calls, making it unavailable. Default for all methods.
- [RPCMode] `RPC_MODE_ANY_PEER = 1` — Used with `Node.rpc_config` to set a method to be callable remotely by any peer. Analogous to the `@rpc("any_peer")` annotation. Calls are accepted from all remote peers, no matter if they are node's authority or not.
- [RPCMode] `RPC_MODE_AUTHORITY = 2` — Used with `Node.rpc_config` to set a method to be callable remotely only by the current multiplayer authority (which is the server by default). Analogous to the `@rpc("authority")` annotation. See `Node.set_multiplayer_authority`.

## Property Descriptions

### `multiplayer_peer` (`MultiplayerPeer`)

The peer object to handle the RPC system (effectively enabling networking when set). Depending on the peer itself, the MultiplayerAPI will become a network server (check with `is_server`) and will set root node's network mode to authority, or it will become a regular client peer. All child nodes are set to inherit the network mode by default. Handling of networking-related events (connection, disconnection, new clients) is done by connecting to MultiplayerAPI's signals.

## Method Descriptions

### `create_default_interface() static`

Returns a new instance of the default MultiplayerAPI.

### `get_default_interface() static`

Returns the default MultiplayerAPI implementation class name. This is usually `"SceneMultiplayer"` when [SceneMultiplayer](class_scenemultiplayer.md) is available. See `set_default_interface`.

### `get_peers()`

Returns the peer IDs of all connected peers of this MultiplayerAPI's `multiplayer_peer`.

### `get_remote_sender_id()`

Returns the sender's peer ID for the RPC currently being executed.
				**Note:** This method returns `0` when called outside of an RPC. As such, the original peer ID may be lost when code execution is delayed (such as with GDScript's `await` keyword).

### `get_unique_id()`

Returns the unique peer ID of this MultiplayerAPI's `multiplayer_peer`.

### `has_multiplayer_peer()`

Returns `true` if there is a `multiplayer_peer` set.

### `is_server()`

Returns `true` if this MultiplayerAPI's `multiplayer_peer` is valid and in server mode (listening for connections).

### `object_configuration_add(object: Object, configuration: Variant)`

Notifies the MultiplayerAPI of a new `configuration` for the given `object`. This method is used internally by [SceneTree](class_scenetree.md) to configure the root path for this MultiplayerAPI (passing `null` and a valid [NodePath](class_nodepath.md) as `configuration`). This method can be further used by MultiplayerAPI implementations to provide additional features, refer to specific implementation (e.g. [SceneMultiplayer](class_scenemultiplayer.md)) for details on how they use it.
				**Note:** This method is mostly relevant when extending or overriding the MultiplayerAPI behavior via [MultiplayerAPIExtension](class_multiplayerapiextension.md).

### `object_configuration_remove(object: Object, configuration: Variant)`

Notifies the MultiplayerAPI to remove a `configuration` for the given `object`. This method is used internally by [SceneTree](class_scenetree.md) to configure the root path for this MultiplayerAPI (passing `null` and an empty [NodePath](class_nodepath.md) as `configuration`). This method can be further used by MultiplayerAPI implementations to provide additional features, refer to specific implementation (e.g. [SceneMultiplayer](class_scenemultiplayer.md)) for details on how they use it.
				**Note:** This method is mostly relevant when extending or overriding the MultiplayerAPI behavior via [MultiplayerAPIExtension](class_multiplayerapiextension.md).

### `poll()`

Method used for polling the MultiplayerAPI. You only need to worry about this if you set `SceneTree.multiplayer_poll` to `false`. By default, [SceneTree](class_scenetree.md) will poll its MultiplayerAPI(s) for you.
				**Note:** This method results in RPCs being called, so they will be executed in the same context of this function (e.g. `_process`, `physics`, [Thread](class_thread.md)).

### `rpc(peer: int, object: Object, method: StringName, arguments: Array = [])`

Sends an RPC to the target `peer`. The given `method` will be called on the remote `object` with the provided `arguments`. The RPC may also be called locally depending on the implementation and RPC configuration. See `Node.rpc` and `Node.rpc_config`.
				**Note:** Prefer using `Node.rpc`, `Node.rpc_id`, or `my_method.rpc(peer, arg1, arg2, ...)` (in GDScript), since they are faster. This method is mostly useful in conjunction with [MultiplayerAPIExtension](class_multiplayerapiextension.md) when extending or replacing the multiplayer capabilities.

### `set_default_interface(interface_name: StringName) static`

Sets the default MultiplayerAPI implementation class. This method can be used by modules and extensions to configure which implementation will be used by [SceneTree](class_scenetree.md) when the engine starts.

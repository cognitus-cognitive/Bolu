# SceneMultiplayer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [MultiplayerAPI](class_multiplayerapi.md)

**High-level multiplayer API implementation.**

## Description

This class is the default implementation of [MultiplayerAPI](class_multiplayerapi.md), used to provide multiplayer functionalities in Bolu Engine.
		This implementation supports RPCs via `Node.rpc` and `Node.rpc_id` and requires `MultiplayerAPI.rpc` to be passed a [Node](class_node.md) (it will fail for other object types).
		This implementation additionally provide [SceneTree](class_scenetree.md) replication via the [MultiplayerSpawner](class_multiplayerspawner.md) and [MultiplayerSynchronizer](class_multiplayersynchronizer.md) nodes, and the [SceneReplicationConfig](class_scenereplicationconfig.md) resource.
		**Note:** The high-level multiplayer API protocol is an implementation detail and isn't meant to be used by non-Bolu servers. It may change without notice.
		**Note:** When exporting to Android, make sure to enable the `INTERNET` permission in the Android export preset before exporting the project or using one-click deploy. Otherwise, network communication of any kind will be blocked by Android.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `allow_object_decoding` | `false` |
| [Callable](class_callable.md) | `auth_callback` | `Callable()` |
| [float](class_float.md) | `auth_timeout` | `3.0` |
| [int](class_int.md) | `max_delta_packet_size` | `65535` |
| [int](class_int.md) | `max_sync_packet_size` | `1350` |
| [bool](class_bool.md) | `refuse_new_connections` | `false` |
| [NodePath](class_nodepath.md) | `root_path` | `NodePath("")` |
| [bool](class_bool.md) | `server_relay` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `clear()` |
| [int](class_int.md) | `complete_auth(id: int)` |
| `void` | `disconnect_peer(id: int)` |
| [PackedInt32Array](class_packedint32array.md) | `get_authenticating_peers()` |
| [int](class_int.md) | `send_auth(id: int, data: PackedByteArray)` |
| [int](class_int.md) | `send_bytes(bytes: PackedByteArray, id: int = 0, mode: int = 2, channel: int = 0)` |

## Signals

- **`peer_authenticating(id: int)`** — Emitted when this MultiplayerAPI's `MultiplayerAPI.multiplayer_peer` connects to a new peer and a valid `auth_callback` is set. In this case, the `MultiplayerAPI.peer_connected` will not be emitted until `complete_auth` is called with given peer `id`. While in this state, the peer will not be included in the list returned by `MultiplayerAPI.get_peers` (but in the one returned by `get_authenticating_peers`), and only authentication data will be sent or received. See `send_auth` for sending authentication data.
- **`peer_authentication_failed(id: int)`** — Emitted when this MultiplayerAPI's `MultiplayerAPI.multiplayer_peer` disconnects from a peer for which authentication had not yet completed. See `peer_authenticating`.
- **`peer_packet(id: int, packet: PackedByteArray)`** — Emitted when this MultiplayerAPI's `MultiplayerAPI.multiplayer_peer` receives a `packet` with custom data (see `send_bytes`). ID is the peer ID of the peer that sent the packet.

## Property Descriptions

### `allow_object_decoding` (`bool`)

If `true`, the MultiplayerAPI will allow encoding and decoding of object during RPCs.
			**Warning:** Deserialized objects can contain code which gets executed. Do not use this option if the serialized object comes from untrusted sources to avoid potential security threat such as remote code execution.

### `auth_callback` (`Callable`)

The callback to execute when receiving authentication data sent via `send_auth`. If the [Callable](class_callable.md) is empty (default), peers will be automatically accepted as soon as they connect.

### `auth_timeout` (`float`)

If set to a value greater than `0.0`, the maximum duration in seconds peers can stay in the authenticating state, after which the authentication will automatically fail. See the `peer_authenticating` and `peer_authentication_failed` signals.

### `max_delta_packet_size` (`int`)

Maximum size of each delta packet. Higher values increase the chance of receiving full updates in a single frame, but also the chance of causing networking congestion (higher latency, disconnections). See [MultiplayerSynchronizer](class_multiplayersynchronizer.md).

### `max_sync_packet_size` (`int`)

Maximum size of each synchronization packet. Higher values increase the chance of receiving full updates in a single frame, but also the chance of packet loss. See [MultiplayerSynchronizer](class_multiplayersynchronizer.md).

### `refuse_new_connections` (`bool`)

If `true`, the MultiplayerAPI's `MultiplayerAPI.multiplayer_peer` refuses new incoming connections.

### `root_path` (`NodePath`)

The root path to use for RPCs and replication. Instead of an absolute path, a relative path will be used to find the node upon which the RPC should be executed.
			This effectively allows to have different branches of the scene tree to be managed by different MultiplayerAPI, allowing for example to run both client and server in the same scene.

### `server_relay` (`bool`)

Enable or disable the server feature that notifies clients of other peers' connection/disconnection, and relays messages between them. When this option is `false`, clients won't be automatically notified of other peers and won't be able to send them packets through the server.
			**Note:** Changing this option while other peers are connected may lead to unexpected behaviors.
			**Note:** Support for this feature may depend on the current [MultiplayerPeer](class_multiplayerpeer.md) configuration. See `MultiplayerPeer.is_server_relay_supported`.

## Method Descriptions

### `clear()`

Clears the current SceneMultiplayer network state (you shouldn't call this unless you know what you are doing).

### `complete_auth(id: int)`

Mark the authentication step as completed for the remote peer identified by `id`. The `MultiplayerAPI.peer_connected` signal will be emitted for this peer once the remote side also completes the authentication. No further authentication messages are expected to be received from this peer.
				If a peer disconnects before completing authentication, either due to a network issue, the `auth_timeout` expiring, or manually calling `disconnect_peer`, the `peer_authentication_failed` signal will be emitted instead of `MultiplayerAPI.peer_disconnected`.

### `disconnect_peer(id: int)`

Disconnects the peer identified by `id`, removing it from the list of connected peers, and closing the underlying connection with it.

### `get_authenticating_peers()`

Returns the IDs of the peers currently trying to authenticate with this [MultiplayerAPI](class_multiplayerapi.md).

### `send_auth(id: int, data: PackedByteArray)`

Sends the specified `data` to the remote peer identified by `id` as part of an authentication message. This can be used to authenticate peers, and control when `MultiplayerAPI.peer_connected` is emitted (and the remote peer accepted as one of the connected peers).

### `send_bytes(bytes: PackedByteArray, id: int = 0, mode: int = 2, channel: int = 0)`

Sends the given raw `bytes` to a specific peer identified by `id` (see `MultiplayerPeer.set_target_peer`). Default ID is `0`, i.e. broadcast to all peers.

# MultiplayerPeerExtension

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [MultiplayerPeer](class_multiplayerpeer.md)

**Class that can be inherited to implement custom multiplayer API networking layers via GDExtension.**

## Description

This class is designed to be inherited from a GDExtension plugin to implement custom networking layers for the multiplayer API (such as WebRTC). All the methods below **must** be implemented to have a working custom multiplayer implementation. See also [MultiplayerAPI](class_multiplayerapi.md).

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_close() virtual required` |
| `void` | `_disconnect_peer(peer: int, force: bool) virtual required` |
| [int](class_int.md) | `_get_available_packet_count() virtual required const` |
| [int](class_int.md) | `_get_connection_status() virtual required const` |
| [int](class_int.md) | `_get_max_packet_size() virtual required const` |
| [int](class_int.md) | `_get_packet(r_buffer: const uint8_t **, r_buffer_size: int32_t*) virtual` |
| [int](class_int.md) | `_get_packet_channel() virtual required const` |
| [int](class_int.md) | `_get_packet_mode() virtual required const` |
| [int](class_int.md) | `_get_packet_peer() virtual required const` |
| [PackedByteArray](class_packedbytearray.md) | `_get_packet_script() virtual` |
| [int](class_int.md) | `_get_transfer_channel() virtual required const` |
| [int](class_int.md) | `_get_transfer_mode() virtual required const` |
| [int](class_int.md) | `_get_unique_id() virtual required const` |
| [bool](class_bool.md) | `_is_refusing_new_connections() virtual const` |
| [bool](class_bool.md) | `_is_server() virtual required const` |
| [bool](class_bool.md) | `_is_server_relay_supported() virtual const` |
| `void` | `_poll() virtual required` |
| [int](class_int.md) | `_put_packet(buffer: const uint8_t*, buffer_size: int) virtual` |
| [int](class_int.md) | `_put_packet_script(buffer: PackedByteArray) virtual` |
| `void` | `_set_refuse_new_connections(enable: bool) virtual` |
| `void` | `_set_target_peer(peer: int) virtual required` |
| `void` | `_set_transfer_channel(channel: int) virtual required` |
| `void` | `_set_transfer_mode(mode: int) virtual required` |

## Method Descriptions

### `_close() virtual required`

Called when the multiplayer peer should be immediately closed (see `MultiplayerPeer.close`).

### `_disconnect_peer(peer: int, force: bool) virtual required`

Called when the connected `peer` should be forcibly disconnected (see `MultiplayerPeer.disconnect_peer`).

### `_get_available_packet_count() virtual required const`

Called when the available packet count is internally requested by the [MultiplayerAPI](class_multiplayerapi.md).

### `_get_connection_status() virtual required const`

Called when the connection status is requested on the [MultiplayerPeer](class_multiplayerpeer.md) (see `MultiplayerPeer.get_connection_status`).

### `_get_max_packet_size() virtual required const`

Called when the maximum allowed packet size (in bytes) is requested by the [MultiplayerAPI](class_multiplayerapi.md).

### `_get_packet(r_buffer: const uint8_t **, r_buffer_size: int32_t*) virtual`

Called when a packet needs to be received by the [MultiplayerAPI](class_multiplayerapi.md), with `r_buffer_size` being the size of the binary `r_buffer` in bytes.

### `_get_packet_channel() virtual required const`

Called to get the channel over which the next available packet was received. See `MultiplayerPeer.get_packet_channel`.

### `_get_packet_mode() virtual required const`

Called to get the transfer mode the remote peer used to send the next available packet. See `MultiplayerPeer.get_packet_mode`.

### `_get_packet_peer() virtual required const`

Called when the ID of the [MultiplayerPeer](class_multiplayerpeer.md) who sent the most recent packet is requested (see `MultiplayerPeer.get_packet_peer`).

### `_get_packet_script() virtual`

Called when a packet needs to be received by the [MultiplayerAPI](class_multiplayerapi.md), if `_get_packet` isn't implemented. Use this when extending this class via GDScript.

### `_get_transfer_channel() virtual required const`

Called when the transfer channel to use is read on this [MultiplayerPeer](class_multiplayerpeer.md) (see `MultiplayerPeer.transfer_channel`).

### `_get_transfer_mode() virtual required const`

Called when the transfer mode to use is read on this [MultiplayerPeer](class_multiplayerpeer.md) (see `MultiplayerPeer.transfer_mode`).

### `_get_unique_id() virtual required const`

Called when the unique ID of this [MultiplayerPeer](class_multiplayerpeer.md) is requested (see `MultiplayerPeer.get_unique_id`). The value must be between `1` and `2147483647`.

### `_is_refusing_new_connections() virtual const`

Called when the "refuse new connections" status is requested on this [MultiplayerPeer](class_multiplayerpeer.md) (see `MultiplayerPeer.refuse_new_connections`).

### `_is_server() virtual required const`

Called when the "is server" status is requested on the [MultiplayerAPI](class_multiplayerapi.md). See `MultiplayerAPI.is_server`.

### `_is_server_relay_supported() virtual const`

Called to check if the server can act as a relay in the current configuration. See `MultiplayerPeer.is_server_relay_supported`.

### `_poll() virtual required`

Called when the [MultiplayerAPI](class_multiplayerapi.md) is polled. See `MultiplayerAPI.poll`.

### `_put_packet(buffer: const uint8_t*, buffer_size: int) virtual`

Called when a packet needs to be sent by the [MultiplayerAPI](class_multiplayerapi.md), with `buffer_size` being the size of the binary `buffer` in bytes.

### `_put_packet_script(buffer: PackedByteArray) virtual`

Called when a packet needs to be sent by the [MultiplayerAPI](class_multiplayerapi.md), if `_put_packet` isn't implemented. Use this when extending this class via GDScript.

### `_set_refuse_new_connections(enable: bool) virtual`

Called when the "refuse new connections" status is set on this [MultiplayerPeer](class_multiplayerpeer.md) (see `MultiplayerPeer.refuse_new_connections`).

### `_set_target_peer(peer: int) virtual required`

Called when the target peer to use is set for this [MultiplayerPeer](class_multiplayerpeer.md) (see `MultiplayerPeer.set_target_peer`).

### `_set_transfer_channel(channel: int) virtual required`

Called when the channel to use is set for this [MultiplayerPeer](class_multiplayerpeer.md) (see `MultiplayerPeer.transfer_channel`).

### `_set_transfer_mode(mode: int) virtual required`

Called when the transfer mode is set on this [MultiplayerPeer](class_multiplayerpeer.md) (see `MultiplayerPeer.transfer_mode`).

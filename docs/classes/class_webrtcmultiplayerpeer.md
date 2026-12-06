# WebRTCMultiplayerPeer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [MultiplayerPeer](class_multiplayerpeer.md)

**A simple interface to create a peer-to-peer mesh network composed of [WebRTCPeerConnection](class_webrtcpeerconnection.md) that is compatible with the [MultiplayerAPI](class_multiplayerapi.md).**

## Description

This class constructs a full mesh of [WebRTCPeerConnection](class_webrtcpeerconnection.md) (one connection for each peer) that can be used as a `MultiplayerAPI.multiplayer_peer`.
		You can add each [WebRTCPeerConnection](class_webrtcpeerconnection.md) via `add_peer` or remove them via `remove_peer`. Peers must be added in `WebRTCPeerConnection.STATE_NEW` state to allow it to create the appropriate channels. This class will not create offers nor set descriptions, it will only poll them, and notify connections and disconnections.
		When creating the peer via `create_client` or `create_server` the `MultiplayerPeer.is_server_relay_supported` method will return `true` enabling peer exchange and packet relaying when supported by the [MultiplayerAPI](class_multiplayerapi.md) implementation.
		**Note:** When exporting to Android, make sure to enable the `INTERNET` permission in the Android export preset before exporting the project or using one-click deploy. Otherwise, network communication of any kind will be blocked by Android.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `add_peer(peer: WebRTCPeerConnection, peer_id: int, unreliable_lifetime: int = 1)` |
| [int](class_int.md) | `create_client(peer_id: int, channels_config: Array = [])` |
| [int](class_int.md) | `create_mesh(peer_id: int, channels_config: Array = [])` |
| [int](class_int.md) | `create_server(channels_config: Array = [])` |
| [Dictionary](class_dictionary.md) | `get_peer(peer_id: int)` |
| [Dictionary](class_dictionary.md) | `get_peers()` |
| [bool](class_bool.md) | `has_peer(peer_id: int)` |
| `void` | `remove_peer(peer_id: int)` |

## Method Descriptions

### `add_peer(peer: WebRTCPeerConnection, peer_id: int, unreliable_lifetime: int = 1)`

Add a new peer to the mesh with the given `peer_id`. The [WebRTCPeerConnection](class_webrtcpeerconnection.md) must be in state `WebRTCPeerConnection.STATE_NEW`.
				Three channels will be created for reliable, unreliable, and ordered transport. The value of `unreliable_lifetime` will be passed to the `"maxPacketLifetime"` option when creating unreliable and ordered channels (see `WebRTCPeerConnection.create_data_channel`).

### `create_client(peer_id: int, channels_config: Array = [])`

Initialize the multiplayer peer as a client with the given `peer_id` (must be between 2 and 2147483647). In this mode, you should only call `add_peer` once and with `peer_id` of `1`. This mode enables `MultiplayerPeer.is_server_relay_supported`, allowing the upper [MultiplayerAPI](class_multiplayerapi.md) layer to perform peer exchange and packet relaying.
				You can optionally specify a `channels_config` array of `MultiplayerPeer.TransferMode` which will be used to create extra channels (WebRTC only supports one transfer mode per channel).

### `create_mesh(peer_id: int, channels_config: Array = [])`

Initialize the multiplayer peer as a mesh (i.e. all peers connect to each other) with the given `peer_id` (must be between 1 and 2147483647).

### `create_server(channels_config: Array = [])`

Initialize the multiplayer peer as a server (with unique ID of `1`). This mode enables `MultiplayerPeer.is_server_relay_supported`, allowing the upper [MultiplayerAPI](class_multiplayerapi.md) layer to perform peer exchange and packet relaying.
				You can optionally specify a `channels_config` array of `MultiplayerPeer.TransferMode` which will be used to create extra channels (WebRTC only supports one transfer mode per channel).

### `get_peer(peer_id: int)`

Returns a dictionary representation of the peer with given `peer_id` with three keys. `"connection"` containing the [WebRTCPeerConnection](class_webrtcpeerconnection.md) to this peer, `"channels"` an array of three [WebRTCDataChannel](class_webrtcdatachannel.md), and `"connected"` a boolean representing if the peer connection is currently connected (all three channels are open).

### `get_peers()`

Returns a dictionary which keys are the peer ids and values the peer representation as in `get_peer`.

### `has_peer(peer_id: int)`

Returns `true` if the given `peer_id` is in the peers map (it might not be connected though).

### `remove_peer(peer_id: int)`

Remove the peer with given `peer_id` from the mesh. If the peer was connected, and `MultiplayerPeer.peer_connected` was emitted for it, then `MultiplayerPeer.peer_disconnected` will be emitted.

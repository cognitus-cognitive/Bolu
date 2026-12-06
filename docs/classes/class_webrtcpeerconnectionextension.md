# WebRTCPeerConnectionExtension

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [WebRTCPeerConnection](class_webrtcpeerconnection.md)

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `_add_ice_candidate(sdp_mid_name: String, sdp_mline_index: int, sdp_name: String) virtual required` |
| `void` | `_close() virtual required` |
| [WebRTCDataChannel](class_webrtcdatachannel.md) | `_create_data_channel(label: String, config: Dictionary) virtual required` |
| [int](class_int.md) | `_create_offer() virtual required` |
| [int](class_int.md) | `_get_connection_state() virtual required const` |
| [int](class_int.md) | `_get_gathering_state() virtual required const` |
| [int](class_int.md) | `_get_signaling_state() virtual required const` |
| [int](class_int.md) | `_initialize(config: Dictionary) virtual required` |
| [int](class_int.md) | `_poll() virtual required` |
| [int](class_int.md) | `_set_local_description(type: String, sdp: String) virtual required` |
| [int](class_int.md) | `_set_remote_description(type: String, sdp: String) virtual required` |

## Method Descriptions

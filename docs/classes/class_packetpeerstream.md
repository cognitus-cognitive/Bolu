# PacketPeerStream

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PacketPeer](class_packetpeer.md)

**Wrapper to use a PacketPeer over a StreamPeer.**

## Description

PacketStreamPeer provides a wrapper for working using packets over a stream. This allows for using packet based code with StreamPeers. PacketPeerStream implements a custom protocol over the StreamPeer, so the user should not read or write to the wrapped StreamPeer directly.
		**Note:** When exporting to Android, make sure to enable the `INTERNET` permission in the Android export preset before exporting the project or using one-click deploy. Otherwise, network communication of any kind will be blocked by Android.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `input_buffer_max_size` | `65532` |
| [int](class_int.md) | `output_buffer_max_size` | `65532` |
| [StreamPeer](class_streampeer.md) | `stream_peer` | `—` |

## Property Descriptions

### `stream_peer` (`StreamPeer`)

The wrapped [StreamPeer](class_streampeer.md) object.

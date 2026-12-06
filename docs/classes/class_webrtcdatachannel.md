# WebRTCDataChannel

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PacketPeer](class_packetpeer.md)

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `write_mode` | `1` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `close()` |
| [int](class_int.md) | `get_buffered_amount() const` |
| [int](class_int.md) | `get_id() const` |
| [String](class_string.md) | `get_label() const` |
| [int](class_int.md) | `get_max_packet_life_time() const` |
| [int](class_int.md) | `get_max_retransmits() const` |
| [String](class_string.md) | `get_protocol() const` |
| [int](class_int.md) | `get_ready_state() const` |
| [bool](class_bool.md) | `is_negotiated() const` |
| [bool](class_bool.md) | `is_ordered() const` |
| [int](class_int.md) | `poll()` |
| [bool](class_bool.md) | `was_string_packet() const` |

## Enumerations & Constants

- [WriteMode] `WRITE_MODE_TEXT = 0` — Tells the channel to send data over this channel as text. An external peer (non-Bolu) would receive this as a string.
- [WriteMode] `WRITE_MODE_BINARY = 1` — Tells the channel to send data over this channel as binary. An external peer (non-Bolu) would receive this as array buffer or blob.
- [ChannelState] `STATE_CONNECTING = 0` — The channel was created, but it's still trying to connect.
- [ChannelState] `STATE_OPEN = 1` — The channel is currently open, and data can flow over it.
- [ChannelState] `STATE_CLOSING = 2` — The channel is being closed, no new messages will be accepted, but those already in queue will be flushed.
- [ChannelState] `STATE_CLOSED = 3` — The channel was closed, or connection failed.

## Property Descriptions

### `write_mode` (`int`)

The transfer mode to use when sending outgoing packet. Either text or binary.

## Method Descriptions

### `close()`

Closes this data channel, notifying the other peer.

### `get_buffered_amount() const`

Returns the number of bytes currently queued to be sent over this channel.

### `get_id() const`

Returns the ID assigned to this channel during creation (or auto-assigned during negotiation).
				If the channel is not negotiated out-of-band the ID will only be available after the connection is established (will return `65535` until then).

### `get_label() const`

Returns the label assigned to this channel during creation.

### `get_max_packet_life_time() const`

Returns the `maxPacketLifeTime` value assigned to this channel during creation.
				Will be `65535` if not specified.

### `get_max_retransmits() const`

Returns the `maxRetransmits` value assigned to this channel during creation.
				Will be `65535` if not specified.

### `get_protocol() const`

Returns the sub-protocol assigned to this channel during creation. An empty string if not specified.

### `get_ready_state() const`

Returns the current state of this channel.

### `is_negotiated() const`

Returns `true` if this channel was created with out-of-band configuration.

### `is_ordered() const`

Returns `true` if this channel was created with ordering enabled (default).

### `poll()`

Reserved, but not used for now.

### `was_string_packet() const`

Returns `true` if the last received packet was transferred as text. See `write_mode`.

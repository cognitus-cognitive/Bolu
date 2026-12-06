# StreamPeerSocket

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [StreamPeer](class_streampeer.md)

**Abstract base class for interacting with socket streams.**

## Description

StreamPeerSocket is an abstract base class that defines common behavior for socket-based streams.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `disconnect_from_host()` |
| [int](class_int.md) | `get_status() const` |
| [int](class_int.md) | `poll()` |

## Enumerations & Constants

- [Status] `STATUS_NONE = 0` — The initial status of the [StreamPeerSocket](class_streampeersocket.md). This is also the status after disconnecting.
- [Status] `STATUS_CONNECTING = 1` — A status representing a [StreamPeerSocket](class_streampeersocket.md) that is connecting to a host.
- [Status] `STATUS_CONNECTED = 2` — A status representing a [StreamPeerSocket](class_streampeersocket.md) that is connected to a host.
- [Status] `STATUS_ERROR = 3` — A status representing a [StreamPeerSocket](class_streampeersocket.md) in error state.

## Method Descriptions

### `disconnect_from_host()`

Disconnects from host.

### `get_status() const`

Returns the status of the connection.

### `poll()`

Polls the socket, updating its state. See `get_status`.

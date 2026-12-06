# StreamPeerUDS

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [StreamPeerSocket](class_streampeersocket.md)

**A stream peer that handles UNIX Domain Socket (UDS) connections.**

## Description

A stream peer that handles UNIX Domain Socket (UDS) connections. This object can be used to connect to UDS servers, or also is returned by a UDS server. Unix Domain Sockets provide inter-process communication on the same machine using the filesystem namespace.
		**Note:** UNIX Domain Sockets are only available on UNIX-like systems (Linux, macOS, etc.) and are not supported on Windows.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `bind(path: String)` |
| [int](class_int.md) | `connect_to_host(path: String)` |
| [String](class_string.md) | `get_connected_path() const` |

## Method Descriptions

### `bind(path: String)`

Opens the UDS socket, and binds it to the specified socket path.
				This method is generally not needed, and only used to force the subsequent call to `connect_to_host` to use the specified `path` as the source address.

### `connect_to_host(path: String)`

Connects to the specified UNIX Domain Socket path. Returns `OK` on success.

### `get_connected_path() const`

Returns the socket path of this peer.

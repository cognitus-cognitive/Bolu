# SocketServer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**An abstract class for servers based on sockets.**

## Description

A socket server.

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `is_connection_available() const` |
| [bool](class_bool.md) | `is_listening() const` |
| `void` | `stop()` |
| [StreamPeerSocket](class_streampeersocket.md) | `take_socket_connection()` |

## Method Descriptions

### `is_connection_available() const`

Returns `true` if a connection is available for taking.

### `is_listening() const`

Returns `true` if the server is currently listening for connections.

### `stop()`

Stops listening.

### `take_socket_connection()`

If a connection is available, returns a StreamPeerSocket with the connection.

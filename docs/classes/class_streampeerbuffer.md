# StreamPeerBuffer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [StreamPeer](class_streampeer.md)

**A stream peer used to handle binary data streams.**

## Description

A data buffer stream peer that uses a byte array as the stream. This object can be used to handle binary data from network sessions. To handle binary data stored in files, [FileAccess](class_fileaccess.md) can be used directly.
		A [StreamPeerBuffer](class_streampeerbuffer.md) object keeps an internal cursor which is the offset in bytes to the start of the buffer. Get and put operations are performed at the cursor position and will move the cursor accordingly.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [PackedByteArray](class_packedbytearray.md) | `data_array` | `PackedByteArray()` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `clear()` |
| [StreamPeerBuffer](class_streampeerbuffer.md) | `duplicate() const` |
| [int](class_int.md) | `get_position() const` |
| [int](class_int.md) | `get_size() const` |
| `void` | `resize(size: int)` |
| `void` | `seek(position: int)` |

## Property Descriptions

### `data_array` (`PackedByteArray`)

The underlying data buffer. Setting this value resets the cursor.

## Method Descriptions

### `clear()`

Clears the `data_array` and resets the cursor.

### `duplicate() const`

Returns a new [StreamPeerBuffer](class_streampeerbuffer.md) with the same `data_array` content.

### `get_position() const`

Returns the current cursor position.

### `get_size() const`

Returns the size of `data_array`.

### `resize(size: int)`

Resizes the `data_array`. This *doesn't* update the cursor.

### `seek(position: int)`

Moves the cursor to the specified position. `position` must be a valid index of `data_array`.

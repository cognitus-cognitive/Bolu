# PacketPeer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Abstraction and base class for packet-based protocols.**

## Description

PacketPeer is an abstraction and base class for packet-based protocols (such as UDP). It provides an API for sending and receiving packets both as raw data or variables. This makes it easy to transfer data over a protocol, without having to encode data as low-level bytes or having to worry about network ordering.
		**Note:** When exporting to Android, make sure to enable the `INTERNET` permission in the Android export preset before exporting the project or using one-click deploy. Otherwise, network communication of any kind will be blocked by Android.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `encode_buffer_max_size` | `8388608` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_available_packet_count() const` |
| [PackedByteArray](class_packedbytearray.md) | `get_packet()` |
| [int](class_int.md) | `get_packet_error() const` |
| [Variant](class_variant.md) | `get_var(allow_objects: bool = false)` |
| [int](class_int.md) | `put_packet(buffer: PackedByteArray)` |
| [int](class_int.md) | `put_var(var: Variant, full_objects: bool = false)` |

## Property Descriptions

### `encode_buffer_max_size` (`int`)

Maximum buffer size allowed when encoding [Variant](class_variant.md)s. Raise this value to support heavier memory allocations.
			The `put_var` method allocates memory on the stack, and the buffer used will grow automatically to the closest power of two to match the size of the [Variant](class_variant.md). If the [Variant](class_variant.md) is bigger than `encode_buffer_max_size`, the method will error out with `ERR_OUT_OF_MEMORY`.

## Method Descriptions

### `get_available_packet_count() const`

Returns the number of packets currently available in the ring-buffer.

### `get_packet()`

Gets a raw packet.

### `get_packet_error() const`

Returns the error state of the last packet received (via `get_packet` and `get_var`).

### `get_var(allow_objects: bool = false)`

Gets a Variant. If `allow_objects` is `true`, decoding objects is allowed.
				Internally, this uses the same decoding mechanism as the `@GlobalScope.bytes_to_var` method.
				**Warning:** Deserialized objects can contain code which gets executed. Do not use this option if the serialized object comes from untrusted sources to avoid potential security threats such as remote code execution.

### `put_packet(buffer: PackedByteArray)`

Sends a raw packet.

### `put_var(var: Variant, full_objects: bool = false)`

Sends a [Variant](class_variant.md) as a packet. If `full_objects` is `true`, encoding objects is allowed (and can potentially include code).
				Internally, this uses the same encoding mechanism as the `@GlobalScope.var_to_bytes` method.

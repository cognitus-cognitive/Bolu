# StreamPeer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Abstract base class for interacting with streams.**

## Description

StreamPeer is an abstract base class mostly used for stream-based protocols (such as TCP). It provides an API for sending and receiving data through streams as raw data or strings.
		**Note:** When exporting to Android, make sure to enable the `INTERNET` permission in the Android export preset before exporting the project or using one-click deploy. Otherwise, network communication of any kind will be blocked by Android.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `big_endian` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_8()` |
| [int](class_int.md) | `get_16()` |
| [int](class_int.md) | `get_32()` |
| [int](class_int.md) | `get_64()` |
| [int](class_int.md) | `get_available_bytes() const` |
| [Array](class_array.md) | `get_data(bytes: int)` |
| [float](class_float.md) | `get_double()` |
| [float](class_float.md) | `get_float()` |
| [float](class_float.md) | `get_half()` |
| [Array](class_array.md) | `get_partial_data(bytes: int)` |
| [String](class_string.md) | `get_string(bytes: int = -1)` |
| [int](class_int.md) | `get_u8()` |
| [int](class_int.md) | `get_u16()` |
| [int](class_int.md) | `get_u32()` |
| [int](class_int.md) | `get_u64()` |
| [String](class_string.md) | `get_utf8_string(bytes: int = -1)` |
| [Variant](class_variant.md) | `get_var(allow_objects: bool = false)` |
| `void` | `put_8(value: int)` |
| `void` | `put_16(value: int)` |
| `void` | `put_32(value: int)` |
| `void` | `put_64(value: int)` |
| [int](class_int.md) | `put_data(data: PackedByteArray)` |
| `void` | `put_double(value: float)` |
| `void` | `put_float(value: float)` |
| `void` | `put_half(value: float)` |
| [Array](class_array.md) | `put_partial_data(data: PackedByteArray)` |
| `void` | `put_string(value: String)` |
| `void` | `put_u8(value: int)` |
| `void` | `put_u16(value: int)` |
| `void` | `put_u32(value: int)` |
| `void` | `put_u64(value: int)` |
| `void` | `put_utf8_string(value: String)` |
| `void` | `put_var(value: Variant, full_objects: bool = false)` |

## Property Descriptions

### `big_endian` (`bool`)

If `true`, this [StreamPeer](class_streampeer.md) will using big-endian format for encoding and decoding.

## Method Descriptions

### `get_8()`

Gets a signed byte from the stream.

### `get_16()`

Gets a signed 16-bit value from the stream.

### `get_32()`

Gets a signed 32-bit value from the stream.

### `get_64()`

Gets a signed 64-bit value from the stream.

### `get_available_bytes() const`

Returns the number of bytes this [StreamPeer](class_streampeer.md) has available.

### `get_data(bytes: int)`

Returns a chunk data with the received bytes, as an [Array](class_array.md) containing two elements: an `Error` constant and a [PackedByteArray](class_packedbytearray.md). `bytes` is the number of bytes to be received. If not enough bytes are available, the function will block until the desired amount is received.

### `get_double()`

Gets a double-precision float from the stream.

### `get_float()`

Gets a single-precision float from the stream.

### `get_half()`

Gets a half-precision float from the stream.

### `get_partial_data(bytes: int)`

Returns a chunk data with the received bytes, as an [Array](class_array.md) containing two elements: an `Error` constant and a [PackedByteArray](class_packedbytearray.md). `bytes` is the number of bytes to be received. If not enough bytes are available, the function will return how many were actually received.

### `get_string(bytes: int = -1)`

Gets an ASCII string with byte-length `bytes` from the stream. If `bytes` is negative (default) the length will be read from the stream using the reverse process of `put_string`.

### `get_u8()`

Gets an unsigned byte from the stream.

### `get_u16()`

Gets an unsigned 16-bit value from the stream.

### `get_u32()`

Gets an unsigned 32-bit value from the stream.

### `get_u64()`

Gets an unsigned 64-bit value from the stream.

### `get_utf8_string(bytes: int = -1)`

Gets a UTF-8 string with byte-length `bytes` from the stream (this decodes the string sent as UTF-8). If `bytes` is negative (default) the length will be read from the stream using the reverse process of `put_utf8_string`.

### `get_var(allow_objects: bool = false)`

Gets a Variant from the stream. If `allow_objects` is `true`, decoding objects is allowed.
				Internally, this uses the same decoding mechanism as the `@GlobalScope.bytes_to_var` method.
				**Warning:** Deserialized objects can contain code which gets executed. Do not use this option if the serialized object comes from untrusted sources to avoid potential security threats such as remote code execution.

### `put_8(value: int)`

Puts a signed byte into the stream.

### `put_16(value: int)`

Puts a signed 16-bit value into the stream.

### `put_32(value: int)`

Puts a signed 32-bit value into the stream.

### `put_64(value: int)`

Puts a signed 64-bit value into the stream.

### `put_data(data: PackedByteArray)`

Sends a chunk of data through the connection, blocking if necessary until the data is done sending. This function returns an `Error` code.

### `put_double(value: float)`

Puts a double-precision float into the stream.

### `put_float(value: float)`

Puts a single-precision float into the stream.

### `put_half(value: float)`

Puts a half-precision float into the stream.

### `put_partial_data(data: PackedByteArray)`

Sends a chunk of data through the connection. If all the data could not be sent at once, only part of it will. This function returns two values, an `Error` code and an integer, describing how much data was actually sent.

### `put_string(value: String)`

Puts a zero-terminated ASCII string into the stream prepended by a 32-bit unsigned integer representing its size.
				**Note:** To put an ASCII string without prepending its size, you can use `put_data`:
				

```gdscript
put_data("Hello world".to_ascii_buffer())
```

				
```csharp
PutData("Hello World".ToAsciiBuffer());
```

### `put_u8(value: int)`

Puts an unsigned byte into the stream.

### `put_u16(value: int)`

Puts an unsigned 16-bit value into the stream.

### `put_u32(value: int)`

Puts an unsigned 32-bit value into the stream.

### `put_u64(value: int)`

Puts an unsigned 64-bit value into the stream.

### `put_utf8_string(value: String)`

Puts a zero-terminated UTF-8 string into the stream prepended by a 32 bits unsigned integer representing its size.
				**Note:** To put a UTF-8 string without prepending its size, you can use `put_data`:
				

```gdscript
put_data("Hello world".to_utf8_buffer())
```

				
```csharp
PutData("Hello World".ToUtf8Buffer());
```

### `put_var(value: Variant, full_objects: bool = false)`

Puts a Variant into the stream. If `full_objects` is `true` encoding objects is allowed (and can potentially include code).
				Internally, this uses the same encoding mechanism as the `@GlobalScope.var_to_bytes` method.

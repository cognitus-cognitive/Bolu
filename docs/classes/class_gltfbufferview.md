# GLTFBufferView

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Represents a glTF buffer view.**

## Description

GLTFBufferView is a data structure representing a glTF `bufferView` that would be found in the `"bufferViews"` array. A buffer is a blob of binary data. A buffer view is a slice of a buffer that can be used to identify and extract data from the buffer.
		Most custom uses of buffers only need to use the `buffer`, `byte_length`, and `byte_offset`. The `byte_stride` and `indices` properties are for more advanced use cases such as interleaved mesh data encoded for the GPU.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `buffer` | `-1` |
| [int](class_int.md) | `byte_length` | `0` |
| [int](class_int.md) | `byte_offset` | `0` |
| [int](class_int.md) | `byte_stride` | `-1` |
| [bool](class_bool.md) | `indices` | `false` |
| [bool](class_bool.md) | `vertex_attributes` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| [GLTFBufferView](class_gltfbufferview.md) | `from_dictionary(dictionary: Dictionary) static` |
| [PackedByteArray](class_packedbytearray.md) | `load_buffer_view_data(state: GLTFState) const` |
| [Dictionary](class_dictionary.md) | `to_dictionary() const` |

## Property Descriptions

### `buffer` (`int`)

The index of the buffer this buffer view is referencing. If `-1`, this buffer view is not referencing any buffer.

### `byte_length` (`int`)

The length, in bytes, of this buffer view. If `0`, this buffer view is empty.

### `byte_offset` (`int`)

The offset, in bytes, from the start of the buffer to the start of this buffer view.

### `byte_stride` (`int`)

The stride, in bytes, between interleaved data. If `-1`, this buffer view is not interleaved.

### `indices` (`bool`)

`true` if the GLTFBufferView's OpenGL GPU buffer type is an `ELEMENT_ARRAY_BUFFER` used for vertex indices (integer constant `34963`). `false` if the buffer type is any other value. See [Buffers, BufferViews, and Accessors](https://github.com/KhronosGroup/glTF-Tutorials/blob/master/gltfTutorial/gltfTutorial_005_BuffersBufferViewsAccessors.md) for possible values. This property is set on import and used on export.

### `vertex_attributes` (`bool`)

`true` if the GLTFBufferView's OpenGL GPU buffer type is an `ARRAY_BUFFER` used for vertex attributes (integer constant `34962`). `false` if the buffer type is any other value. See [Buffers, BufferViews, and Accessors](https://github.com/KhronosGroup/glTF-Tutorials/blob/master/gltfTutorial/gltfTutorial_005_BuffersBufferViewsAccessors.md) for possible values. This property is set on import and used on export.

## Method Descriptions

### `from_dictionary(dictionary: Dictionary) static`

Creates a new GLTFBufferView instance by parsing the given [Dictionary](class_dictionary.md).

### `load_buffer_view_data(state: GLTFState) const`

Loads the buffer view data from the buffer referenced by this buffer view in the given [GLTFState](class_gltfstate.md). Interleaved data with a byte stride is not yet supported by this method. The data is returned as a [PackedByteArray](class_packedbytearray.md).

### `to_dictionary() const`

Serializes this GLTFBufferView instance into a [Dictionary](class_dictionary.md).

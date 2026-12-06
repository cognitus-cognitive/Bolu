# PackedDataContainer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Efficiently packs and serializes [Array](class_array.md) or [Dictionary](class_dictionary.md).**

## Description

[PackedDataContainer](class_packeddatacontainer.md) can be used to efficiently store data from untyped containers. The data is packed into raw bytes and can be saved to file. Only [Array](class_array.md) and [Dictionary](class_dictionary.md) can be stored this way.
		You can retrieve the data by iterating on the container, which will work as if iterating on the packed data itself. If the packed container is a [Dictionary](class_dictionary.md), the data can be retrieved by key names ([String](class_string.md)/[StringName](class_stringname.md) only).
		
var data = { "key": "value", "another_key": 123, "lock": Vector2() }
		var packed = PackedDataContainer.new()
		packed.pack(data)
		ResourceSaver.save(packed, "packed_data.res")

		
var container = load("packed_data.res")
		for key in container:
			prints(key, container`key`)

		Prints:
		
```gdscript
key value
		lock (0, 0)
		another_key 123
```

		Nested containers will be packed recursively. While iterating, they will be returned as [PackedDataContainerRef](class_packeddatacontainerref.md).

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `pack(value: Variant)` |
| [int](class_int.md) | `size() const` |

## Method Descriptions

### `pack(value: Variant)`

Packs the given container into a binary representation. The `value` must be either [Array](class_array.md) or [Dictionary](class_dictionary.md), any other type will result in invalid data error.
				**Note:** Subsequent calls to this method will overwrite the existing data.

### `size() const`

Returns the size of the packed container (see `Array.size` and `Dictionary.size`).

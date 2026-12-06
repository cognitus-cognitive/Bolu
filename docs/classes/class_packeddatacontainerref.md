# PackedDataContainerRef

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**An internal class used by [PackedDataContainer](class_packeddatacontainer.md) to pack nested arrays and dictionaries.**

## Description

When packing nested containers using [PackedDataContainer](class_packeddatacontainer.md), they are recursively packed into [PackedDataContainerRef](class_packeddatacontainerref.md) (only applies to [Array](class_array.md) and [Dictionary](class_dictionary.md)). Their data can be retrieved the same way as from [PackedDataContainer](class_packeddatacontainer.md).
		
var packed = PackedDataContainer.new()
		packed.pack([1, 2, 3, ["nested1", "nested2"], 4, 5, 6])

		for element in packed:
			if element is PackedDataContainerRef:
				for subelement in element:
					print("::", subelement)
			else:
				print(element)

		Prints:
		
```gdscript
1
		2
		3
		::nested1
		::nested2
		4
		5
		6
```

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `size() const` |

## Method Descriptions

### `size() const`

Returns the size of the packed container (see `Array.size` and `Dictionary.size`).

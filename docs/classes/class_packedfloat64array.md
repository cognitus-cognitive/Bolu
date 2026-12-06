# PackedFloat64Array

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**A packed array of 64-bit floating-point values.**

## Description

An array specifically designed to hold 64-bit floating-point values (double). Packs data tightly, so it saves memory for large array sizes.
		If you only need to pack 32-bit floats tightly, see [PackedFloat32Array](class_packedfloat32array.md) for a more memory-friendly alternative.
		**Differences between packed arrays, typed arrays, and untyped arrays:** Packed arrays are generally faster to iterate on and modify compared to a typed array of the same type (e.g. [PackedFloat64Array](class_packedfloat64array.md) versus `Array[float](class_float.md)`). Also, packed arrays consume less memory. As a downside, packed arrays are less flexible as they don't offer as many convenience methods such as `Array.map`. Typed arrays are in turn faster to iterate on and modify than untyped arrays.
		**Note:** Packed arrays are always passed by reference. To get a copy of an array that can be modified independently of the original array, use `duplicate`. This is *not* the case for built-in properties and methods. In these cases the returned packed array is a copy, and changing it will *not* affect the original value. To update a built-in property of this type, modify the returned array and then assign it to the property again.
		**Note:** In a boolean context, a packed array will evaluate to `false` if it's empty. Otherwise, a packed array will always evaluate to `true`.

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `append(value: float)` |
| `void` | `append_array(array: PackedFloat64Array)` |
| [int](class_int.md) | `bsearch(value: float, before: bool = true) const` |
| `void` | `clear()` |
| [int](class_int.md) | `count(value: float) const` |
| [PackedFloat64Array](class_packedfloat64array.md) | `duplicate() const` |
| [bool](class_bool.md) | `erase(value: float)` |
| `void` | `fill(value: float)` |
| [int](class_int.md) | `find(value: float, from: int = 0) const` |
| [float](class_float.md) | `get(index: int) const` |
| [bool](class_bool.md) | `has(value: float) const` |
| [int](class_int.md) | `insert(at_index: int, value: float)` |
| [bool](class_bool.md) | `is_empty() const` |
| [bool](class_bool.md) | `push_back(value: float)` |
| `void` | `remove_at(index: int)` |
| [int](class_int.md) | `resize(new_size: int)` |
| `void` | `reverse()` |
| [int](class_int.md) | `rfind(value: float, from: int = -1) const` |
| `void` | `set(index: int, value: float)` |
| [int](class_int.md) | `size() const` |
| [PackedFloat64Array](class_packedfloat64array.md) | `slice(begin: int, end: int = 2147483647) const` |
| `void` | `sort()` |
| [PackedByteArray](class_packedbytearray.md) | `to_byte_array() const` |

## Method Descriptions

### `append(value: float)`

Appends an element at the end of the array (alias of `push_back`).

### `append_array(array: PackedFloat64Array)`

Appends a [PackedFloat64Array](class_packedfloat64array.md) at the end of this array.

### `bsearch(value: float, before: bool = true) const`

Finds the index of an existing value (or the insertion index that maintains sorting order, if the value is not yet present in the array) using binary search. Optionally, a `before` specifier can be passed. If `false`, the returned index comes after all existing entries of the value in the array.
				**Note:** Calling `bsearch` on an unsorted array results in unexpected behavior.
				**Note:** `@GDScript.NAN` doesn't behave the same as other numbers. Therefore, the results from this method may not be accurate if NaNs are included.

### `clear()`

Clears the array. This is equivalent to using `resize` with a size of `0`.

### `count(value: float) const`

Returns the number of times an element is in the array.
				**Note:** `@GDScript.NAN` doesn't behave the same as other numbers. Therefore, the results from this method may not be accurate if NaNs are included.

### `duplicate() const`

Creates a copy of the array, and returns it.

### `erase(value: float)`

Removes the first occurrence of a value from the array and returns `true`. If the value does not exist in the array, nothing happens and `false` is returned. To remove an element by index, use `remove_at` instead.
				**Note:** `@GDScript.NAN` doesn't behave the same as other numbers. Therefore, the results from this method may not be accurate if NaNs are included.

### `fill(value: float)`

Assigns the given value to all elements in the array. This can typically be used together with `resize` to create an array with a given size and initialized elements.

### `find(value: float, from: int = 0) const`

Searches the array for a value and returns its index or `-1` if not found. Optionally, the initial search index can be passed.
				**Note:** `@GDScript.NAN` doesn't behave the same as other numbers. Therefore, the results from this method may not be accurate if NaNs are included.

### `get(index: int) const`

Returns the 64-bit float at the given `index` in the array. If `index` is out-of-bounds or negative, this method fails and returns `0.0`.
				This method is similar (but not identical) to the `[]` operator. Most notably, when this method fails, it doesn't pause project execution if run from the editor.

### `has(value: float) const`

Returns `true` if the array contains `value`.
				**Note:** `@GDScript.NAN` doesn't behave the same as other numbers. Therefore, the results from this method may not be accurate if NaNs are included.

### `insert(at_index: int, value: float)`

Inserts a new element at a given position in the array. The position must be valid, or at the end of the array (`idx == size()`).

### `is_empty() const`

Returns `true` if the array is empty.

### `push_back(value: float)`

Appends an element at the end of the array.

### `remove_at(index: int)`

Removes an element from the array by index.

### `resize(new_size: int)`

Sets the size of the array. If the array is grown, reserves elements at the end of the array. If the array is shrunk, truncates the array to the new size. Calling `resize` once and assigning the new values is faster than adding new elements one by one.
				Returns `OK` on success, or one of the following `Error` constants if this method fails: `ERR_INVALID_PARAMETER` if the size is negative, or `ERR_OUT_OF_MEMORY` if allocations fail. Use `size` to find the actual size of the array after resize.

### `reverse()`

Reverses the order of the elements in the array.

### `rfind(value: float, from: int = -1) const`

Searches the array in reverse order. Optionally, a start search index can be passed. If negative, the start index is considered relative to the end of the array.
				**Note:** `@GDScript.NAN` doesn't behave the same as other numbers. Therefore, the results from this method may not be accurate if NaNs are included.

### `set(index: int, value: float)`

Changes the float at the given index.

### `size() const`

Returns the number of elements in the array.

### `slice(begin: int, end: int = 2147483647) const`

Returns the slice of the [PackedFloat64Array](class_packedfloat64array.md), from `begin` (inclusive) to `end` (exclusive), as a new [PackedFloat64Array](class_packedfloat64array.md).
				The absolute value of `begin` and `end` will be clamped to the array size, so the default value for `end` makes it slice to the size of the array by default (i.e. `arr.slice(1)` is a shorthand for `arr.slice(1, arr.size())`).
				If either `begin` or `end` are negative, they will be relative to the end of the array (i.e. `arr.slice(0, -2)` is a shorthand for `arr.slice(0, arr.size() - 2)`).

### `sort()`

Sorts the elements of the array in ascending order.
				**Note:** `@GDScript.NAN` doesn't behave the same as other numbers. Therefore, the results from this method may not be accurate if NaNs are included.

### `to_byte_array() const`

Returns a copy of the data converted to a [PackedByteArray](class_packedbytearray.md), where each element has been encoded as 8 bytes.
				The size of the new array will be `float64_array.size() * 8`.

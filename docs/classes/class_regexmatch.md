# RegExMatch

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Contains the results of a [RegEx](class_regex.md) search.**

## Description

Contains the results of a single [RegEx](class_regex.md) match returned by `RegEx.search` and `RegEx.search_all`. It can be used to find the position and range of the match and its capturing groups, and it can extract its substring for you.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Dictionary](class_dictionary.md) | `names` | `{}` |
| [PackedStringArray](class_packedstringarray.md) | `strings` | `PackedStringArray()` |
| [String](class_string.md) | `subject` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_end(name: Variant = 0) const` |
| [int](class_int.md) | `get_group_count() const` |
| [int](class_int.md) | `get_start(name: Variant = 0) const` |
| [String](class_string.md) | `get_string(name: Variant = 0) const` |

## Property Descriptions

### `names` (`Dictionary`)

A dictionary of named groups and its corresponding group number. Only groups that were matched are included. If multiple groups have the same name, that name would refer to the first matching one.

### `strings` (`PackedStringArray`)

An [Array](class_array.md) of the match and its capturing groups.

### `subject` (`String`)

The source string used with the search pattern to find this matching result.

## Method Descriptions

### `get_end(name: Variant = 0) const`

Returns the end position of the match within the source string. The end position of capturing groups can be retrieved by providing its group number as an integer or its string name (if it's a named group). The default value of 0 refers to the whole pattern.
				Returns -1 if the group did not match or doesn't exist.

### `get_group_count() const`

Returns the number of capturing groups.

### `get_start(name: Variant = 0) const`

Returns the starting position of the match within the source string. The starting position of capturing groups can be retrieved by providing its group number as an integer or its string name (if it's a named group). The default value of 0 refers to the whole pattern.
				Returns -1 if the group did not match or doesn't exist.

### `get_string(name: Variant = 0) const`

Returns the substring of the match from the source string. Capturing groups can be retrieved by providing its group number as an integer or its string name (if it's a named group). The default value of 0 refers to the whole pattern.
				Returns an empty string if the group did not match or doesn't exist.

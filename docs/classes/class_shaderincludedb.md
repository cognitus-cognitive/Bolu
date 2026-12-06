# ShaderIncludeDB

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**Internal database of built in shader include files.**

## Description

This object contains shader fragments from Bolu's internal shaders. These can be used when access to internal uniform buffers and/or internal functions is required for instance when composing compositor effects or compute shaders. Only fragments for the current rendering device are loaded.

## Methods

| Return | Signature |
| :--- | :--- |
| [String](class_string.md) | `get_built_in_include_file(filename: String) static` |
| [bool](class_bool.md) | `has_built_in_include_file(filename: String) static` |
| [PackedStringArray](class_packedstringarray.md) | `list_built_in_include_files() static` |

## Method Descriptions

### `get_built_in_include_file(filename: String) static`

Returns the code for the built-in shader fragment. You can also access this in your shader code through `#include "filename"`.

### `has_built_in_include_file(filename: String) static`

Returns `true` if an include file with this name exists.

### `list_built_in_include_files() static`

Returns a list of built-in include files that are currently registered.

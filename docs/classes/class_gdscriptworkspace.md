# GDScriptWorkspace

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Workspace related language server functionality.**

## Description

Provides language server functionality related to the workspace.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `apply_new_signal(obj: Object, function: String, args: PackedStringArray)` |
| `void` | `didDeleteFiles(params: Dictionary)` |
| [Dictionary](class_dictionary.md) | `generate_script_api(path: String)` |
| [String](class_string.md) | `get_file_path(uri: String)` |
| [String](class_string.md) | `get_file_uri(path: String) const` |
| [int](class_int.md) | `parse_local_script(path: String)` |
| [int](class_int.md) | `parse_script(path: String, content: String)` |
| `void` | `publish_diagnostics(path: String)` |

## Method Descriptions

### `generate_script_api(path: String)`

Returns the interface of the script in a machine-readable format.

### `get_file_path(uri: String)`

Converts a URI to a file path.

### `get_file_uri(path: String) const`

Converts a file path to a URI.

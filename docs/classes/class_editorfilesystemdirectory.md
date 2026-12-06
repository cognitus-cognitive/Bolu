# EditorFileSystemDirectory

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**A directory for the resource filesystem.**

## Description

A more generalized, low-level variation of the directory concept.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `find_dir_index(name: String) const` |
| [int](class_int.md) | `find_file_index(name: String) const` |
| [String](class_string.md) | `get_file(idx: int) const` |
| [int](class_int.md) | `get_file_count() const` |
| [bool](class_bool.md) | `get_file_import_is_valid(idx: int) const` |
| [String](class_string.md) | `get_file_path(idx: int) const` |
| [String](class_string.md) | `get_file_script_class_extends(idx: int) const` |
| [String](class_string.md) | `get_file_script_class_name(idx: int) const` |
| [StringName](class_stringname.md) | `get_file_type(idx: int) const` |
| [String](class_string.md) | `get_name()` |
| [EditorFileSystemDirectory](class_editorfilesystemdirectory.md) | `get_parent()` |
| [String](class_string.md) | `get_path() const` |
| [EditorFileSystemDirectory](class_editorfilesystemdirectory.md) | `get_subdir(idx: int)` |
| [int](class_int.md) | `get_subdir_count() const` |

## Method Descriptions

### `find_dir_index(name: String) const`

Returns the index of the directory with name `name` or `-1` if not found.

### `find_file_index(name: String) const`

Returns the index of the file with name `name` or `-1` if not found.

### `get_file(idx: int) const`

Returns the name of the file at index `idx`.

### `get_file_count() const`

Returns the number of files in this directory.

### `get_file_import_is_valid(idx: int) const`

Returns `true` if the file at index `idx` imported properly.

### `get_file_path(idx: int) const`

Returns the path to the file at index `idx`.

### `get_file_script_class_extends(idx: int) const`

Returns the base class of the script class defined in the file at index `idx`. If the file doesn't define a script class using the `class_name` syntax, this will return an empty string.

### `get_file_script_class_name(idx: int) const`

Returns the name of the script class defined in the file at index `idx`. If the file doesn't define a script class using the `class_name` syntax, this will return an empty string.

### `get_file_type(idx: int) const`

Returns the resource type of the file at index `idx`. This returns a string such as `"Resource"` or `"GDScript"`, *not* a file extension such as `".gd"`.

### `get_name()`

Returns the name of this directory.

### `get_parent()`

Returns the parent directory for this directory or `null` if called on a directory at `res://` or `user://`.

### `get_path() const`

Returns the path to this directory.

### `get_subdir(idx: int)`

Returns the subdirectory at index `idx`.

### `get_subdir_count() const`

Returns the number of subdirectories in this directory.

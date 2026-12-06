# EditorFileSystemImportFormatSupportQuery

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Used to query and configure import format support.**

## Description

This class is used to query and configure a certain import format. It is used in conjunction with asset format import plugins.

## Methods

| Return | Signature |
| :--- | :--- |
| [PackedStringArray](class_packedstringarray.md) | `_get_file_extensions() virtual required const` |
| [bool](class_bool.md) | `_is_active() virtual required const` |
| [bool](class_bool.md) | `_query() virtual required const` |

## Method Descriptions

### `_get_file_extensions() virtual required const`

Return the file extensions supported.

### `_is_active() virtual required const`

Return whether this importer is active.

### `_query() virtual required const`

Query support. Return `false` if import must not continue.

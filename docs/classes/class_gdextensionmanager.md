# GDExtensionManager

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**Provides access to GDExtension functionality.**

## Description

The GDExtensionManager loads, initializes, and keeps track of all available [GDExtension](class_gdextension.md) libraries in the project.
		**Note:** Do not worry about GDExtension unless you know what you are doing.

## Methods

| Return | Signature |
| :--- | :--- |
| [GDExtension](class_gdextension.md) | `get_extension(path: String)` |
| [PackedStringArray](class_packedstringarray.md) | `get_loaded_extensions() const` |
| [bool](class_bool.md) | `is_extension_loaded(path: String) const` |
| [int](class_int.md) | `load_extension(path: String)` |
| [int](class_int.md) | `load_extension_from_function(path: String, init_func: const GDExtensionInitializationFunction*)` |
| [int](class_int.md) | `reload_extension(path: String)` |
| [int](class_int.md) | `unload_extension(path: String)` |

## Signals

- **`extension_loaded(extension: GDExtension)`** — Emitted after the editor has finished loading a new extension.
				**Note:** This signal is only emitted in editor builds.
- **`extension_unloading(extension: GDExtension)`** — Emitted before the editor starts unloading an extension.
				**Note:** This signal is only emitted in editor builds.
- **`extensions_reloaded()`** — Emitted after the editor has finished reloading one or more extensions.

## Enumerations & Constants

- [LoadStatus] `LOAD_STATUS_OK = 0` — The extension has loaded successfully.
- [LoadStatus] `LOAD_STATUS_FAILED = 1` — The extension has failed to load, possibly because it does not exist or has missing dependencies.
- [LoadStatus] `LOAD_STATUS_ALREADY_LOADED = 2` — The extension has already been loaded.
- [LoadStatus] `LOAD_STATUS_NOT_LOADED = 3` — The extension has not been loaded.
- [LoadStatus] `LOAD_STATUS_NEEDS_RESTART = 4` — The extension requires the application to restart to fully load.

## Method Descriptions

### `get_extension(path: String)`

Returns the [GDExtension](class_gdextension.md) at the given file `path`, or `null` if it has not been loaded or does not exist.

### `get_loaded_extensions() const`

Returns the file paths of all currently loaded extensions.

### `is_extension_loaded(path: String) const`

Returns `true` if the extension at the given file `path` has already been loaded successfully. See also `get_loaded_extensions`.

### `load_extension(path: String)`

Loads an extension by absolute file path. The `path` needs to point to a valid [GDExtension](class_gdextension.md). Returns `LOAD_STATUS_OK` if successful.

### `load_extension_from_function(path: String, init_func: const GDExtensionInitializationFunction*)`

Loads the extension already in address space via the given path and initialization function. The `path` needs to be unique and start with `"libgodot://"`. Returns `LOAD_STATUS_OK` if successful.

### `reload_extension(path: String)`

Reloads the extension at the given file path. The `path` needs to point to a valid [GDExtension](class_gdextension.md), otherwise this method may return either `LOAD_STATUS_NOT_LOADED` or `LOAD_STATUS_FAILED`.
				**Note:** You can only reload extensions in the editor. In release builds, this method always fails and returns `LOAD_STATUS_FAILED`.

### `unload_extension(path: String)`

Unloads an extension by file path. The `path` needs to point to an already loaded [GDExtension](class_gdextension.md), otherwise this method returns `LOAD_STATUS_NOT_LOADED`.

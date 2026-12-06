# ResourceFormatSaver

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Saves a specific resource type to a file.**

## Description

The engine can save resources when you do it from the editor, or when you use the [ResourceSaver](class_resourcesaver.md) singleton. This is accomplished thanks to multiple [ResourceFormatSaver](class_resourceformatsaver.md)s, each handling its own format and called automatically by the engine.
		By default, Bolu saves resources as `.tres` (text-based), `.res` (binary) or another built-in format, but you can choose to create your own format by extending this class. Be sure to respect the documented return types and values. You should give it a global class name with `class_name` for it to be registered. Like built-in ResourceFormatSavers, it will be called automatically when saving resources of its recognized type(s). You may also implement a [ResourceFormatLoader](class_resourceformatloader.md).

## Methods

| Return | Signature |
| :--- | :--- |
| [PackedStringArray](class_packedstringarray.md) | `_get_recognized_extensions(resource: Resource) virtual const` |
| [bool](class_bool.md) | `_recognize(resource: Resource) virtual const` |
| [bool](class_bool.md) | `_recognize_path(resource: Resource, path: String) virtual const` |
| [int](class_int.md) | `_save(resource: Resource, path: String, flags: int) virtual` |
| [int](class_int.md) | `_set_uid(path: String, uid: int) virtual` |

## Method Descriptions

### `_get_recognized_extensions(resource: Resource) virtual const`

Returns the list of extensions available for saving the resource object, provided it is recognized (see `_recognize`).

### `_recognize(resource: Resource) virtual const`

Returns whether the given resource object can be saved by this saver.

### `_recognize_path(resource: Resource, path: String) virtual const`

Returns `true` if this saver handles a given save path and `false` otherwise.
				If this method is not implemented, the default behavior returns whether the path's extension is within the ones provided by `_get_recognized_extensions`.

### `_save(resource: Resource, path: String, flags: int) virtual`

Saves the given resource object to a file at the target `path`. `flags` is a bitmask composed with `ResourceSaver.SaverFlags` constants.
				Returns `OK` on success, or an `Error` constant in case of failure.

### `_set_uid(path: String, uid: int) virtual`

Sets a new UID for the resource at the given `path`. Returns `OK` on success, or an `Error` constant in case of failure.

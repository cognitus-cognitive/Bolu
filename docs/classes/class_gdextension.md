# GDExtension

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A native library for GDExtension.**

## Description

The [GDExtension](class_gdextension.md) resource type represents a [shared library](https://en.wikipedia.org/wiki/Shared_library) which can expand the functionality of the engine. The [GDExtensionManager](class_gdextensionmanager.md) singleton is responsible for loading, reloading, and unloading [GDExtension](class_gdextension.md) resources.
		**Note:** GDExtension itself is not a scripting language and has no relation to [GDScript](class_gdscript.md) resources.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_minimum_library_initialization_level() const` |
| [bool](class_bool.md) | `is_library_open() const` |

## Enumerations & Constants

- [InitializationLevel] `INITIALIZATION_LEVEL_CORE = 0` — The library is initialized at the same time as the core features of the engine.
- [InitializationLevel] `INITIALIZATION_LEVEL_SERVERS = 1` — The library is initialized at the same time as the engine's servers (such as [RenderingServer](class_renderingserver.md) or [PhysicsServer3D](class_physicsserver3d.md)).
- [InitializationLevel] `INITIALIZATION_LEVEL_SCENE = 2` — The library is initialized at the same time as the engine's scene-related classes.
- [InitializationLevel] `INITIALIZATION_LEVEL_EDITOR = 3` — The library is initialized at the same time as the engine's editor classes. Only happens when loading the GDExtension in the editor.

## Method Descriptions

### `get_minimum_library_initialization_level() const`

Returns the lowest level required for this extension to be properly initialized (see the `InitializationLevel` enum).

### `is_library_open() const`

Returns `true` if this extension's library has been opened.

# NavigationServer3DManager

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**A singleton for managing [NavigationServer3D](class_navigationserver3d.md) implementations.**

## Description

[NavigationServer3DManager](class_navigationserver3dmanager.md) is the API for registering [NavigationServer3D](class_navigationserver3d.md) implementations and setting the default implementation.
		**Note:** It is not possible to switch servers at runtime. This class is only used on startup at the server initialization level.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `register_server(name: String, create_callback: Callable)` |
| `void` | `set_default_server(name: String, priority: int)` |

## Method Descriptions

### `register_server(name: String, create_callback: Callable)`

Registers a [NavigationServer3D](class_navigationserver3d.md) implementation by passing a `name` and a [Callable](class_callable.md) that returns a [NavigationServer3D](class_navigationserver3d.md) object.

### `set_default_server(name: String, priority: int)`

Sets the default [NavigationServer3D](class_navigationserver3d.md) implementation to the one identified by `name`, if `priority` is greater than the priority of the current default implementation.

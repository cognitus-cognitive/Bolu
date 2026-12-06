# PhysicsServer2DManager

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**A singleton for managing [PhysicsServer2D](class_physicsserver2d.md) implementations.**

## Description

[PhysicsServer2DManager](class_physicsserver2dmanager.md) is the API for registering [PhysicsServer2D](class_physicsserver2d.md) implementations and for setting the default implementation.
		**Note:** It is not possible to switch physics servers at runtime. This class is only used on startup at the server initialization level, by Bolu itself and possibly by GDExtensions.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `register_server(name: String, create_callback: Callable)` |
| `void` | `set_default_server(name: String, priority: int)` |

## Method Descriptions

### `register_server(name: String, create_callback: Callable)`

Register a [PhysicsServer2D](class_physicsserver2d.md) implementation by passing a `name` and a [Callable](class_callable.md) that returns a [PhysicsServer2D](class_physicsserver2d.md) object.

### `set_default_server(name: String, priority: int)`

Set the default [PhysicsServer2D](class_physicsserver2d.md) implementation to the one identified by `name`, if `priority` is greater than the priority of the current default implementation.

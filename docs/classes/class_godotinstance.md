# GodotInstance

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**Provides access to an embedded Bolu instance.**

## Description

GodotInstance represents a running Bolu instance that is controlled from an outside codebase, without a perpetual main loop. It is created by the C API `libgodot_create_godot_instance`. Only one may be created per process.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `focus_in()` |
| `void` | `focus_out()` |
| [bool](class_bool.md) | `is_started()` |
| [bool](class_bool.md) | `iteration()` |
| `void` | `pause()` |
| `void` | `resume()` |
| [bool](class_bool.md) | `start()` |

## Method Descriptions

### `focus_in()`

Notifies the instance that it is now in focus.

### `focus_out()`

Notifies the instance that it is now not in focus.

### `is_started()`

Returns `true` if this instance has been fully started.

### `iteration()`

Runs a single iteration of the main loop. Returns `true` if the engine is attempting to quit.

### `pause()`

Notifies the instance that it is going to be paused.

### `resume()`

Notifies the instance that it is being resumed.

### `start()`

Finishes this instance's startup sequence. Returns `true` on success.

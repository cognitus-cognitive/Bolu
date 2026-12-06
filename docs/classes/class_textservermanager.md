# TextServerManager

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**A singleton for managing [TextServer](class_textserver.md) implementations.**

## Description

[TextServerManager](class_textservermanager.md) is the API backend for loading, enumerating, and switching [TextServer](class_textserver.md)s.
		**Note:** Switching text server at runtime is possible, but will invalidate all fonts and text buffers. Make sure to unload all controls, fonts, and themes before doing so.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_interface(interface: TextServer)` |
| [TextServer](class_textserver.md) | `find_interface(name: String) const` |
| [TextServer](class_textserver.md) | `get_interface(idx: int) const` |
| [int](class_int.md) | `get_interface_count() const` |
| `Dictionary[]` | `get_interfaces() const` |
| [TextServer](class_textserver.md) | `get_primary_interface() const` |
| `void` | `remove_interface(interface: TextServer)` |
| `void` | `set_primary_interface(index: TextServer)` |

## Signals

- **`interface_added(interface_name: StringName)`** — Emitted when a new interface has been added.
- **`interface_removed(interface_name: StringName)`** — Emitted when an interface is removed.

## Method Descriptions

### `add_interface(interface: TextServer)`

Registers a [TextServer](class_textserver.md) interface.

### `find_interface(name: String) const`

Finds an interface by its `name`.

### `get_interface(idx: int) const`

Returns the interface registered at a given index.

### `get_interface_count() const`

Returns the number of interfaces currently registered.

### `get_interfaces() const`

Returns a list of available interfaces, with the index and name of each interface.

### `get_primary_interface() const`

Returns the primary [TextServer](class_textserver.md) interface currently in use.

### `remove_interface(interface: TextServer)`

Removes an interface. All fonts and shaped text caches should be freed before removing an interface.

### `set_primary_interface(index: TextServer)`

Sets the primary [TextServer](class_textserver.md) interface.

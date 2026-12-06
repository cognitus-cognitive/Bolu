# OpenXRIPBinding

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Defines a binding between an [OpenXRAction](class_openxraction.md) and an XR input or output.**

## Description

This binding resource binds an [OpenXRAction](class_openxraction.md) to an input or output. As most controllers have left hand and right versions that are handled by the same interaction profile we can specify multiple bindings. For instance an action "Fire" could be bound to both "/user/hand/left/input/trigger" and "/user/hand/right/input/trigger". This would require two binding entries.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [OpenXRAction](class_openxraction.md) | `action` | `—` |
| [Array](class_array.md) | `binding_modifiers` | `[]` |
| [String](class_string.md) | `binding_path` | `""` |
| [PackedStringArray](class_packedstringarray.md) | `paths` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_path(path: String)` |
| [OpenXRActionBindingModifier](class_openxractionbindingmodifier.md) | `get_binding_modifier(index: int) const` |
| [int](class_int.md) | `get_binding_modifier_count() const` |
| [int](class_int.md) | `get_path_count() const` |
| [bool](class_bool.md) | `has_path(path: String) const` |
| `void` | `remove_path(path: String)` |

## Property Descriptions

### `action` (`OpenXRAction`)

[OpenXRAction](class_openxraction.md) that is bound to `binding_path`.

### `binding_modifiers` (`Array`)

Binding modifiers for this binding.

### `binding_path` (`String`)

Binding path that defines the input or output bound to `action`.
			**Note:** Binding paths are suggestions, an XR runtime may choose to bind the action to a different input or output emulating this input or output.

### `paths` (`PackedStringArray`)

Paths that define the inputs or outputs bound on the device.

## Method Descriptions

### `add_path(path: String)`

Add an input/output path to this binding.

### `get_binding_modifier(index: int) const`

Get the [OpenXRBindingModifier](class_openxrbindingmodifier.md) at this index.

### `get_binding_modifier_count() const`

Get the number of binding modifiers for this binding.

### `get_path_count() const`

Get the number of input/output paths in this binding.

### `has_path(path: String) const`

Returns `true` if this input/output path is part of this binding.

### `remove_path(path: String)`

Removes this input/output path from this binding.

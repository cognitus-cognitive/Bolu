# OpenXRInteractionProfile

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Suggested bindings object for OpenXR.**

## Description

This object stores suggested bindings for an interaction profile. Interaction profiles define the metadata for a tracked XR device such as an XR controller.
		For more information see the [interaction profiles info in the OpenXR specification](https://www.khronos.org/registry/OpenXR/specs/1.0/html/xrspec.html#semantic-path-interaction-profiles).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Array](class_array.md) | `binding_modifiers` | `[]` |
| [Array](class_array.md) | `bindings` | `[]` |
| [String](class_string.md) | `interaction_profile_path` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [OpenXRIPBinding](class_openxripbinding.md) | `get_binding(index: int) const` |
| [int](class_int.md) | `get_binding_count() const` |
| [OpenXRIPBindingModifier](class_openxripbindingmodifier.md) | `get_binding_modifier(index: int) const` |
| [int](class_int.md) | `get_binding_modifier_count() const` |

## Property Descriptions

### `binding_modifiers` (`Array`)

Binding modifiers for this interaction profile.

### `bindings` (`Array`)

Action bindings for this interaction profile.

### `interaction_profile_path` (`String`)

The interaction profile path identifying the XR device.

## Method Descriptions

### `get_binding(index: int) const`

Retrieve the binding at this index.

### `get_binding_count() const`

Get the number of bindings in this interaction profile.

### `get_binding_modifier(index: int) const`

Get the [OpenXRBindingModifier](class_openxrbindingmodifier.md) at this index.

### `get_binding_modifier_count() const`

Get the number of binding modifiers in this interaction profile.

# OpenXRBindingModifier

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Binding modifier base class.**

## Description

Binding modifier base class. Subclasses implement various modifiers that alter how an OpenXR runtime processes inputs.

## Methods

| Return | Signature |
| :--- | :--- |
| [String](class_string.md) | `_get_description() virtual required const` |
| [PackedByteArray](class_packedbytearray.md) | `_get_ip_modification() virtual required` |

## Method Descriptions

### `_get_description() virtual required const`

Return the description of this class that is used for the title bar of the binding modifier editor.

### `_get_ip_modification() virtual required`

Returns the data that is sent to OpenXR when submitting the suggested interacting bindings this modifier is a part of.
				**Note:** This must be data compatible with an `XrBindingModificationBaseHeaderKHR` structure.

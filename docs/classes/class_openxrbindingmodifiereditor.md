# OpenXRBindingModifierEditor

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PanelContainer](class_panelcontainer.md)

**Binding modifier editor.**

## Description

This is the default binding modifier editor used in the OpenXR action map.

## Methods

| Return | Signature |
| :--- | :--- |
| [OpenXRBindingModifier](class_openxrbindingmodifier.md) | `get_binding_modifier() const` |
| `void` | `setup(action_map: OpenXRActionMap, binding_modifier: OpenXRBindingModifier)` |

## Signals

- **`binding_modifier_removed(binding_modifier_editor: Object)`** — Signal emitted when the user presses the delete binding modifier button for this modifier.

## Method Descriptions

### `get_binding_modifier() const`

Returns the [OpenXRBindingModifier](class_openxrbindingmodifier.md) currently being edited.

### `setup(action_map: OpenXRActionMap, binding_modifier: OpenXRBindingModifier)`

Setup this editor for the provided `action_map` and `binding_modifier`.

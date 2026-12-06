# OpenXRActionSet

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Collection of [OpenXRAction](class_openxraction.md) resources that make up an action set.**

## Description

Action sets in OpenXR define a collection of actions that can be activated in unison. This allows games to easily change between different states that require different inputs or need to reinterpret inputs. For instance we could have an action set that is active when a menu is open, an action set that is active when the player is freely walking around and an action set that is active when the player is controlling a vehicle.
		Action sets can contain the same action with the same name, if such action sets are active at the same time the action set with the highest priority defines which binding is active.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Array](class_array.md) | `actions` | `[]` |
| [String](class_string.md) | `localized_name` | `""` |
| [int](class_int.md) | `priority` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_action(action: OpenXRAction)` |
| [int](class_int.md) | `get_action_count() const` |
| `void` | `remove_action(action: OpenXRAction)` |

## Property Descriptions

### `actions` (`Array`)

Collection of actions for this action set.

### `localized_name` (`String`)

The localized name of this action set.

### `priority` (`int`)

The priority for this action set.

## Method Descriptions

### `add_action(action: OpenXRAction)`

Add an action to this action set.

### `get_action_count() const`

Retrieve the number of actions in our action set.

### `remove_action(action: OpenXRAction)`

Remove an action from this action set.

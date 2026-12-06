# OpenXRActionMap

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Collection of [OpenXRActionSet](class_openxractionset.md) and [OpenXRInteractionProfile](class_openxrinteractionprofile.md) resources for the OpenXR module.**

## Description

OpenXR uses an action system similar to Godots Input map system to bind inputs and outputs on various types of XR controllers to named actions. OpenXR specifies more detail on these inputs and outputs than Bolu supports.
		Another important distinction is that OpenXR offers no control over these bindings. The bindings we register are suggestions, it is up to the XR runtime to offer users the ability to change these bindings. This allows the XR runtime to fill in the gaps if new hardware becomes available.
		The action map therefore needs to be loaded at startup and can't be changed afterwards. This resource is a container for the entire action map.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Array](class_array.md) | `action_sets` | `[]` |
| [Array](class_array.md) | `interaction_profiles` | `[]` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_action_set(action_set: OpenXRActionSet)` |
| `void` | `add_interaction_profile(interaction_profile: OpenXRInteractionProfile)` |
| `void` | `create_default_action_sets()` |
| [OpenXRActionSet](class_openxractionset.md) | `find_action_set(name: String) const` |
| [OpenXRInteractionProfile](class_openxrinteractionprofile.md) | `find_interaction_profile(name: String) const` |
| [OpenXRActionSet](class_openxractionset.md) | `get_action_set(idx: int) const` |
| [int](class_int.md) | `get_action_set_count() const` |
| [OpenXRInteractionProfile](class_openxrinteractionprofile.md) | `get_interaction_profile(idx: int) const` |
| [int](class_int.md) | `get_interaction_profile_count() const` |
| `void` | `remove_action_set(action_set: OpenXRActionSet)` |
| `void` | `remove_interaction_profile(interaction_profile: OpenXRInteractionProfile)` |

## Property Descriptions

### `action_sets` (`Array`)

Collection of [OpenXRActionSet](class_openxractionset.md)s that are part of this action map.

### `interaction_profiles` (`Array`)

Collection of [OpenXRInteractionProfile](class_openxrinteractionprofile.md)s that are part of this action map.

## Method Descriptions

### `add_action_set(action_set: OpenXRActionSet)`

Add an action set.

### `add_interaction_profile(interaction_profile: OpenXRInteractionProfile)`

Add an interaction profile.

### `create_default_action_sets()`

Setup this action set with our default actions.

### `find_action_set(name: String) const`

Retrieve an action set by name.

### `find_interaction_profile(name: String) const`

Find an interaction profile by its name (path).

### `get_action_set(idx: int) const`

Retrieve the action set at this index.

### `get_action_set_count() const`

Retrieve the number of actions sets in our action map.

### `get_interaction_profile(idx: int) const`

Get the interaction profile at this index.

### `get_interaction_profile_count() const`

Retrieve the number of interaction profiles in our action map.

### `remove_action_set(action_set: OpenXRActionSet)`

Remove an action set.

### `remove_interaction_profile(interaction_profile: OpenXRInteractionProfile)`

Remove an interaction profile.

# IKModifier3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SkeletonModifier3D](class_skeletonmodifier3d.md)

**A node for inverse kinematics which may modify more than one bone.**

## Description

Base class of [SkeletonModifier3D](class_skeletonmodifier3d.md)s that has some joint lists and applies inverse kinematics. This class has some structs, enums, and helper methods which are useful to solve inverse kinematics.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `mutable_bone_axes` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `clear_settings()` |
| [int](class_int.md) | `get_setting_count() const` |
| `void` | `reset()` |
| `void` | `set_setting_count(count: int)` |

## Property Descriptions

### `mutable_bone_axes` (`bool`)

If `true`, the solver retrieves the bone axis from the bone pose every frame.
			If `false`, the solver retrieves the bone axis from the bone rest and caches it, which increases performance slightly, but position changes in the bone pose made before processing this [IKModifier3D](class_ikmodifier3d.md) are ignored.

## Method Descriptions

### `clear_settings()`

Clears all settings.

### `get_setting_count() const`

Returns the number of settings.

### `reset()`

Resets a state with respect to the current bone pose.

### `set_setting_count(count: int)`

Sets the number of settings.

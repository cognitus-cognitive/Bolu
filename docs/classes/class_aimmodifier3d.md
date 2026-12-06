# AimModifier3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [BoneConstraint3D](class_boneconstraint3d.md)

**The [AimModifier3D](class_aimmodifier3d.md) rotates a bone to look at a reference bone.**

## Description

This is a simple version of [LookAtModifier3D](class_lookatmodifier3d.md) that only allows bone to the reference without advanced options such as angle limitation or time-based interpolation.
		The feature is simplified, but instead it is implemented with smooth tracking without euler, see `set_use_euler`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `setting_count` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_forward_axis(index: int) const` |
| [int](class_int.md) | `get_primary_rotation_axis(index: int) const` |
| [bool](class_bool.md) | `is_relative(index: int) const` |
| [bool](class_bool.md) | `is_using_euler(index: int) const` |
| [bool](class_bool.md) | `is_using_secondary_rotation(index: int) const` |
| `void` | `set_forward_axis(index: int, axis: int)` |
| `void` | `set_primary_rotation_axis(index: int, axis: int)` |
| `void` | `set_relative(index: int, enabled: bool)` |
| `void` | `set_use_euler(index: int, enabled: bool)` |
| `void` | `set_use_secondary_rotation(index: int, enabled: bool)` |

## Property Descriptions

### `setting_count` (`int`)

The number of settings in the modifier.

## Method Descriptions

### `get_forward_axis(index: int) const`

Returns the forward axis of the bone.

### `get_primary_rotation_axis(index: int) const`

Returns the axis of the first rotation. It is enabled only if `is_using_euler` is `true`.

### `is_relative(index: int) const`

Returns `true` if the relative option is enabled in the setting at `index`.

### `is_using_euler(index: int) const`

Returns `true` if it provides rotation with using euler.

### `is_using_secondary_rotation(index: int) const`

Returns `true` if it provides rotation by two axes. It is enabled only if `is_using_euler` is `true`.

### `set_forward_axis(index: int, axis: int)`

Sets the forward axis of the bone.

### `set_primary_rotation_axis(index: int, axis: int)`

Sets the axis of the first rotation. It is enabled only if `is_using_euler` is `true`.

### `set_relative(index: int, enabled: bool)`

Sets relative option in the setting at `index` to `enabled`.
				If sets `enabled` to `true`, the rotation is applied relative to the pose.
				If sets `enabled` to `false`, the rotation is applied relative to the rest. It means to replace the current pose with the [AimModifier3D](class_aimmodifier3d.md)'s result.

### `set_use_euler(index: int, enabled: bool)`

If sets `enabled` to `true`, it provides rotation with using euler.
				If sets `enabled` to `false`, it provides rotation with using rotation by arc generated from the forward axis vector and the vector toward the reference.

### `set_use_secondary_rotation(index: int, enabled: bool)`

If sets `enabled` to `true`, it provides rotation by two axes. It is enabled only if `is_using_euler` is `true`.

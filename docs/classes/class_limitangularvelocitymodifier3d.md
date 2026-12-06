# LimitAngularVelocityModifier3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SkeletonModifier3D](class_skeletonmodifier3d.md)

**Limit bone rotation angular velocity.**

## Description

This modifier limits bone rotation angular velocity by comparing poses between previous and current frame.
		You can add bone chains by specifying their root and end bones, then add the bones between them to a list. Modifier processes either that list or the bones excluding those in the list depending on the option `exclude`.
		**Note:** Most methods in this class take an `index` parameter. This parameter specifies which setting list entry to return if the IK has multiple entries (e.g. `settings/<index>/root_bone_name`).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `chain_count` | `0` |
| [bool](class_bool.md) | `exclude` | `false` |
| [int](class_int.md) | `joint_count` | `0` |
| [float](class_float.md) | `max_angular_velocity` | `6.2831855` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `clear_chains()` |
| [int](class_int.md) | `get_end_bone(index: int) const` |
| [String](class_string.md) | `get_end_bone_name(index: int) const` |
| [int](class_int.md) | `get_root_bone(index: int) const` |
| [String](class_string.md) | `get_root_bone_name(index: int) const` |
| `void` | `reset()` |
| `void` | `set_end_bone(index: int, bone: int)` |
| `void` | `set_end_bone_name(index: int, bone_name: String)` |
| `void` | `set_root_bone(index: int, bone: int)` |
| `void` | `set_root_bone_name(index: int, bone_name: String)` |

## Property Descriptions

### `chain_count` (`int`)

The number of chains.

### `exclude` (`bool`)

If `true`, the modifier processes bones not included in the bone list.
			If `false`, the bones processed by the modifier are equal to the bone list.

### `joint_count` (`int`)

The number of joints in the list which created by chains dynamically.

### `max_angular_velocity` (`float`)

The maximum angular velocity per second.

## Method Descriptions

### `clear_chains()`

Clear all chains.

### `get_end_bone(index: int) const`

Returns the end bone index of the bone chain.

### `get_end_bone_name(index: int) const`

Returns the end bone name of the bone chain.

### `get_root_bone(index: int) const`

Returns the root bone index of the bone chain.

### `get_root_bone_name(index: int) const`

Returns the root bone name of the bone chain.

### `reset()`

Sets the reference pose for angle comparison to the current pose with the influence of constraints removed. This function is automatically triggered when joints change or upon activation.

### `set_end_bone(index: int, bone: int)`

Sets the end bone index of the bone chain.

### `set_end_bone_name(index: int, bone_name: String)`

Sets the end bone name of the bone chain.
				**Note:** End bone must be the root bone or a child of the root bone.

### `set_root_bone(index: int, bone: int)`

Sets the root bone index of the bone chain.

### `set_root_bone_name(index: int, bone_name: String)`

Sets the root bone name of the bone chain.

# BoneConstraint3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SkeletonModifier3D](class_skeletonmodifier3d.md)

**A node that may modify Skeleton3D's bone with associating the two bones.**

## Description

Base class of [SkeletonModifier3D](class_skeletonmodifier3d.md) that modifies the bone set in `set_apply_bone` based on the transform of the bone retrieved by `get_reference_bone`.
		**Note:** Most methods in this class take an `index` parameter. This parameter specifies which setting list entry to return if the IK has multiple entries (e.g. `settings/<index>/amount`).

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `clear_setting()` |
| [float](class_float.md) | `get_amount(index: int) const` |
| [int](class_int.md) | `get_apply_bone(index: int) const` |
| [String](class_string.md) | `get_apply_bone_name(index: int) const` |
| [int](class_int.md) | `get_reference_bone(index: int) const` |
| [String](class_string.md) | `get_reference_bone_name(index: int) const` |
| [NodePath](class_nodepath.md) | `get_reference_node(index: int) const` |
| [int](class_int.md) | `get_reference_type(index: int) const` |
| [int](class_int.md) | `get_setting_count() const` |
| `void` | `set_amount(index: int, amount: float)` |
| `void` | `set_apply_bone(index: int, bone: int)` |
| `void` | `set_apply_bone_name(index: int, bone_name: String)` |
| `void` | `set_reference_bone(index: int, bone: int)` |
| `void` | `set_reference_bone_name(index: int, bone_name: String)` |
| `void` | `set_reference_node(index: int, node: NodePath)` |
| `void` | `set_reference_type(index: int, type: int)` |
| `void` | `set_setting_count(count: int)` |

## Enumerations & Constants

- [ReferenceType] `REFERENCE_TYPE_BONE = 0` — The reference target is a bone. In this case, the reference target spaces is local space.
- [ReferenceType] `REFERENCE_TYPE_NODE = 1` — The reference target is a [Node3D](class_node3d.md). In this case, the reference target spaces is model space.
			In other words, the reference target's coordinates are treated as if it were placed directly under [Skeleton3D](class_skeleton3d.md) which parent of the [BoneConstraint3D](class_boneconstraint3d.md).

## Method Descriptions

### `clear_setting()`

Clear all settings.

### `get_amount(index: int) const`

Returns the apply amount of the setting at `index`.

### `get_apply_bone(index: int) const`

Returns the apply bone of the setting at `index`. This bone will be modified.

### `get_apply_bone_name(index: int) const`

Returns the apply bone name of the setting at `index`. This bone will be modified.

### `get_reference_bone(index: int) const`

Returns the reference bone of the setting at `index`.
				This bone will be only referenced and not modified by this modifier.

### `get_reference_bone_name(index: int) const`

Returns the reference bone name of the setting at `index`.
				This bone will be only referenced and not modified by this modifier.

### `get_reference_node(index: int) const`

Returns the reference node path of the setting at `index`.
				This node will be only referenced and not modified by this modifier.

### `get_reference_type(index: int) const`

Returns the reference target type of the setting at `index`. See also `ReferenceType`.

### `get_setting_count() const`

Returns the number of settings in the modifier.

### `set_amount(index: int, amount: float)`

Sets the apply amount of the setting at `index` to `amount`.

### `set_apply_bone(index: int, bone: int)`

Sets the apply bone of the setting at `index` to `bone`. This bone will be modified.

### `set_apply_bone_name(index: int, bone_name: String)`

Sets the apply bone of the setting at `index` to `bone_name`. This bone will be modified.

### `set_reference_bone(index: int, bone: int)`

Sets the reference bone of the setting at `index` to `bone`.
				This bone will be only referenced and not modified by this modifier.

### `set_reference_bone_name(index: int, bone_name: String)`

Sets the reference bone of the setting at `index` to `bone_name`.
				This bone will be only referenced and not modified by this modifier.

### `set_reference_node(index: int, node: NodePath)`

Sets the reference node path of the setting at `index` to `node`.
				This node will be only referenced and not modified by this modifier.

### `set_reference_type(index: int, type: int)`

Sets the reference target type of the setting at `index` to `type`. See also `ReferenceType`.

### `set_setting_count(count: int)`

Sets the number of settings in the modifier.

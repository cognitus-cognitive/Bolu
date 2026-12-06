# SkeletonModifier3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**A node that may modify a Skeleton3D's bones.**

## Description

[SkeletonModifier3D](class_skeletonmodifier3d.md) retrieves a target [Skeleton3D](class_skeleton3d.md) by having a [Skeleton3D](class_skeleton3d.md) parent.
		If there is an [AnimationMixer](class_animationmixer.md), a modification always performs after playback process of the [AnimationMixer](class_animationmixer.md).
		This node should be used to implement custom IK solvers, constraints, or skeleton physics.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `active` | `true` |
| [float](class_float.md) | `influence` | `1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_process_modification() virtual` |
| `void` | `_process_modification_with_delta(delta: float) virtual` |
| `void` | `_skeleton_changed(old_skeleton: Skeleton3D, new_skeleton: Skeleton3D) virtual` |
| `void` | `_validate_bone_names() virtual` |
| [Skeleton3D](class_skeleton3d.md) | `get_skeleton() const` |

## Signals

- **`modification_processed()`** — Notifies when the modification have been finished.
				**Note:** If you want to get the modified bone pose by the modifier, you must use `Skeleton3D.get_bone_pose` or `Skeleton3D.get_bone_global_pose` at the moment this signal is fired.

## Enumerations & Constants

- [BoneAxis] `BONE_AXIS_PLUS_X = 0` — Enumerated value for the +X axis.
- [BoneAxis] `BONE_AXIS_MINUS_X = 1` — Enumerated value for the -X axis.
- [BoneAxis] `BONE_AXIS_PLUS_Y = 2` — Enumerated value for the +Y axis.
- [BoneAxis] `BONE_AXIS_MINUS_Y = 3` — Enumerated value for the -Y axis.
- [BoneAxis] `BONE_AXIS_PLUS_Z = 4` — Enumerated value for the +Z axis.
- [BoneAxis] `BONE_AXIS_MINUS_Z = 5` — Enumerated value for the -Z axis.
- [BoneDirection] `BONE_DIRECTION_PLUS_X = 0` — Enumerated value for the +X axis.
- [BoneDirection] `BONE_DIRECTION_MINUS_X = 1` — Enumerated value for the -X axis.
- [BoneDirection] `BONE_DIRECTION_PLUS_Y = 2` — Enumerated value for the +Y axis.
- [BoneDirection] `BONE_DIRECTION_MINUS_Y = 3` — Enumerated value for the -Y axis.
- [BoneDirection] `BONE_DIRECTION_PLUS_Z = 4` — Enumerated value for the +Z axis.
- [BoneDirection] `BONE_DIRECTION_MINUS_Z = 5` — Enumerated value for the -Z axis.
- [BoneDirection] `BONE_DIRECTION_FROM_PARENT = 6` — Enumerated value for the axis from a parent bone to the child bone.
- [SecondaryDirection] `SECONDARY_DIRECTION_NONE = 0` — Enumerated value for the case when the axis is undefined.
- [SecondaryDirection] `SECONDARY_DIRECTION_PLUS_X = 1` — Enumerated value for the +X axis.
- [SecondaryDirection] `SECONDARY_DIRECTION_MINUS_X = 2` — Enumerated value for the -X axis.
- [SecondaryDirection] `SECONDARY_DIRECTION_PLUS_Y = 3` — Enumerated value for the +Y axis.
- [SecondaryDirection] `SECONDARY_DIRECTION_MINUS_Y = 4` — Enumerated value for the -Y axis.
- [SecondaryDirection] `SECONDARY_DIRECTION_PLUS_Z = 5` — Enumerated value for the +Z axis.
- [SecondaryDirection] `SECONDARY_DIRECTION_MINUS_Z = 6` — Enumerated value for the -Z axis.
- [SecondaryDirection] `SECONDARY_DIRECTION_CUSTOM = 7` — Enumerated value for an optional axis.
- [RotationAxis] `ROTATION_AXIS_X = 0` — Enumerated value for the rotation of the X axis.
- [RotationAxis] `ROTATION_AXIS_Y = 1` — Enumerated value for the rotation of the Y axis.
- [RotationAxis] `ROTATION_AXIS_Z = 2` — Enumerated value for the rotation of the Z axis.
- [RotationAxis] `ROTATION_AXIS_ALL = 3` — Enumerated value for the unconstrained rotation.
- [RotationAxis] `ROTATION_AXIS_CUSTOM = 4` — Enumerated value for an optional rotation axis.

## Property Descriptions

### `active` (`bool`)

If `true`, the [SkeletonModifier3D](class_skeletonmodifier3d.md) will be processing.

### `influence` (`float`)

Sets the influence of the modification.
			**Note:** This value is used by [Skeleton3D](class_skeleton3d.md) to blend, so the [SkeletonModifier3D](class_skeletonmodifier3d.md) should always apply only 100% of the result without interpolation.

## Method Descriptions

### `_process_modification() virtual`

Override this virtual method to implement a custom skeleton modifier. You should do things like get the [Skeleton3D](class_skeleton3d.md)'s current pose and apply the pose here.
				`_process_modification` must not apply `influence` to bone poses because the [Skeleton3D](class_skeleton3d.md) automatically applies influence to all bone poses set by the modifier.

### `_process_modification_with_delta(delta: float) virtual`

Override this virtual method to implement a custom skeleton modifier. You should do things like get the [Skeleton3D](class_skeleton3d.md)'s current pose and apply the pose here.
				`_process_modification_with_delta` must not apply `influence` to bone poses because the [Skeleton3D](class_skeleton3d.md) automatically applies influence to all bone poses set by the modifier.
				`delta` is passed from parent [Skeleton3D](class_skeleton3d.md). See also `Skeleton3D.advance`.
				**Note:** This method may be called outside `Node._process` and `Node._physics_process` with `delta` is `0.0`, since the modification should be processed immediately after initialization of the [Skeleton3D](class_skeleton3d.md).

### `_skeleton_changed(old_skeleton: Skeleton3D, new_skeleton: Skeleton3D) virtual`

Called when the skeleton is changed.

### `_validate_bone_names() virtual`

Called when bone names and indices need to be validated, such as when entering the scene tree or changing skeleton.

### `get_skeleton() const`

Returns the parent [Skeleton3D](class_skeleton3d.md) node if it exists. Otherwise, returns `null`.

# IterateIK3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [ChainIK3D](class_chainik3d.md)

**A [SkeletonModifier3D](class_skeletonmodifier3d.md) to approach the goal by repeating small rotations.**

## Description

Base class of [SkeletonModifier3D](class_skeletonmodifier3d.md) to approach the goal by repeating small rotations.
		Each bone chain (setting) has one effector, which is processed in order of the setting list. You can set some limitations for each joint.
		**Note:** All the methods in this class take an `index` parameter. This parameter specifies which setting list entry to return if the IK has multiple entries (e.g. `settings/<index>/target_node`).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `angular_delta_limit` | `0.034906585` |
| [bool](class_bool.md) | `deterministic` | `false` |
| [int](class_int.md) | `max_iterations` | `4` |
| [float](class_float.md) | `min_distance` | `0.001` |
| [int](class_int.md) | `setting_count` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [JointLimitation3D](class_jointlimitation3d.md) | `get_joint_limitation(index: int, joint: int) const` |
| [int](class_int.md) | `get_joint_limitation_right_axis(index: int, joint: int) const` |
| [Vector3](class_vector3.md) | `get_joint_limitation_right_axis_vector(index: int, joint: int) const` |
| [Quaternion](class_quaternion.md) | `get_joint_limitation_rotation_offset(index: int, joint: int) const` |
| [int](class_int.md) | `get_joint_rotation_axis(index: int, joint: int) const` |
| [Vector3](class_vector3.md) | `get_joint_rotation_axis_vector(index: int, joint: int) const` |
| [NodePath](class_nodepath.md) | `get_target_node(index: int) const` |
| `void` | `set_joint_limitation(index: int, joint: int, limitation: JointLimitation3D)` |
| `void` | `set_joint_limitation_right_axis(index: int, joint: int, direction: int)` |
| `void` | `set_joint_limitation_right_axis_vector(index: int, joint: int, vector: Vector3)` |
| `void` | `set_joint_limitation_rotation_offset(index: int, joint: int, offset: Quaternion)` |
| `void` | `set_joint_rotation_axis(index: int, joint: int, axis: int)` |
| `void` | `set_joint_rotation_axis_vector(index: int, joint: int, axis_vector: Vector3)` |
| `void` | `set_target_node(index: int, target_node: NodePath)` |

## Property Descriptions

### `angular_delta_limit` (`float`)

The maximum amount each bone can rotate in a single iteration.
			**Note:** This limitation is applied during each iteration. For example, if `max_iterations` is `4` and `angular_delta_limit` is `5` degrees, the maximum rotation possible in a single frame is `20` degrees.

### `deterministic` (`bool`)

If `false`, the result is calculated from the previous frame's [IterateIK3D](class_iterateik3d.md) result as the initial state.
			If `true`, the previous frame's [IterateIK3D](class_iterateik3d.md) result is discarded. At this point, the new result is calculated from the bone pose excluding the [IterateIK3D](class_iterateik3d.md) as the initial state. This means the result will be always equal as long as the target position and the previous bone pose are the same. However, if `angular_delta_limit` and `max_iterations` are set too small, the end bone of the chain will never reach the target.

### `max_iterations` (`int`)

The number of iteration loops used by the IK solver to produce more accurate results.

### `min_distance` (`float`)

The minimum distance between the end bone and the target. If the distance is below this value, the IK solver stops any further iterations.

### `setting_count` (`int`)

The number of settings.

## Method Descriptions

### `get_joint_limitation(index: int, joint: int) const`

Returns the joint limitation at `joint` in the bone chain's joint list.

### `get_joint_limitation_right_axis(index: int, joint: int) const`

Returns the joint limitation right axis at `joint` in the bone chain's joint list.

### `get_joint_limitation_right_axis_vector(index: int, joint: int) const`

Returns the joint limitation right axis vector at `joint` in the bone chain's joint list.
				If `get_joint_limitation_right_axis` is `SkeletonModifier3D.SECONDARY_DIRECTION_NONE`, this method returns `Vector3(0, 0, 0)`.

### `get_joint_limitation_rotation_offset(index: int, joint: int) const`

Returns the joint limitation rotation offset at `joint` in the bone chain's joint list.
				Rotation is done in the local space which is constructed by the bone direction (in general parent to child) as the +Y axis and `get_joint_limitation_right_axis_vector` as the +X axis.
				If the +X and +Y axes are not orthogonal, the +X axis is implicitly modified to make it orthogonal.
				Also, if the length of `get_joint_limitation_right_axis_vector` is zero, the space is created by rotating the reference pose using the shortest arc that rotates the +Y axis of the reference pose to match the bone direction.
				In here, the reference pose is the bone pose immediately before processing IK.

### `get_joint_rotation_axis(index: int, joint: int) const`

Returns the rotation axis at `joint` in the bone chain's joint list.

### `get_joint_rotation_axis_vector(index: int, joint: int) const`

Returns the rotation axis vector for the specified joint in the bone chain. This vector represents the axis around which the joint can rotate. It is determined based on the rotation axis set for the joint.
				If `get_joint_rotation_axis` is `SkeletonModifier3D.ROTATION_AXIS_ALL`, this method returns `Vector3(0, 0, 0)`.

### `get_target_node(index: int) const`

Returns the target node that the end bone is trying to reach.

### `set_joint_limitation(index: int, joint: int, limitation: JointLimitation3D)`

Sets the joint limitation at `joint` in the bone chain's joint list.

### `set_joint_limitation_right_axis(index: int, joint: int, direction: int)`

Sets the joint limitation right axis at `joint` in the bone chain's joint list.

### `set_joint_limitation_right_axis_vector(index: int, joint: int, vector: Vector3)`

Sets the optional joint limitation right axis vector at `joint` in the bone chain's joint list.

### `set_joint_limitation_rotation_offset(index: int, joint: int, offset: Quaternion)`

Sets the joint limitation rotation offset at `joint` in the bone chain's joint list.
				Rotation is done in the local space which is constructed by the bone direction (in general parent to child) as the +Y axis and `get_joint_limitation_right_axis_vector` as the +X axis.
				If the +X and +Y axes are not orthogonal, the +X axis is implicitly modified to make it orthogonal.
				Also, if the length of `get_joint_limitation_right_axis_vector` is zero, the space is created by rotating the reference pose using the shortest arc that rotates the +Y axis of the reference pose to match the bone direction.
				In here, the reference pose is the bone pose immediately before processing IK.

### `set_joint_rotation_axis(index: int, joint: int, axis: int)`

Sets the rotation axis at `joint` in the bone chain's joint list.
				The axes are based on the reference pose's space, if `axis` is `SkeletonModifier3D.ROTATION_AXIS_CUSTOM`, you can specify any axis.
				In here, the reference pose is the bone pose immediately before processing IK.
				**Note:** The rotation axis and the forward vector shouldn't be colinear to avoid unintended rotation since [ChainIK3D](class_chainik3d.md) does not factor in twisting forces.

### `set_joint_rotation_axis_vector(index: int, joint: int, axis_vector: Vector3)`

Sets the rotation axis vector for the specified joint in the bone chain.
				This vector is normalized by an internal process and represents the axis around which the bone chain can rotate.
				If the vector length is `0`, it is considered synonymous with `SkeletonModifier3D.ROTATION_AXIS_ALL`.

### `set_target_node(index: int, target_node: NodePath)`

Sets the target node that the end bone is trying to reach.

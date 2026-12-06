# SkeletonIK3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SkeletonModifier3D](class_skeletonmodifier3d.md)

**A node used to rotate all bones of a [Skeleton3D](class_skeleton3d.md) bone chain a way that places the end bone at a desired 3D position.**

## Description

SkeletonIK3D is used to rotate all bones of a [Skeleton3D](class_skeleton3d.md) bone chain a way that places the end bone at a desired 3D position. A typical scenario for IK in games is to place a character's feet on the ground or a character's hands on a currently held object. SkeletonIK uses FabrikInverseKinematic internally to solve the bone chain and applies the results to the [Skeleton3D](class_skeleton3d.md) `bones_global_pose_override` property for all affected bones in the chain. If fully applied, this overwrites any bone transform from [Animation](class_animation.md)s or bone custom poses set by users. The applied amount can be controlled with the `SkeletonModifier3D.influence` property.
		
# Apply IK effect automatically on every new frame (not the current)
		skeleton_ik_node.start()

		# Apply IK effect only on the current frame
		skeleton_ik_node.start(true)

		# Stop IK effect and reset bones_global_pose_override on Skeleton
		skeleton_ik_node.stop()

		# Apply full IK effect
		skeleton_ik_node.set_influence(1.0)

		# Apply half IK effect
		skeleton_ik_node.set_influence(0.5)

		# Apply zero IK effect (a value at or below 0.01 also removes bones_global_pose_override on Skeleton)
		skeleton_ik_node.set_influence(0.0)

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `interpolation` | `—` |
| [Vector3](class_vector3.md) | `magnet` | `Vector3(0, 0, 0)` |
| [int](class_int.md) | `max_iterations` | `10` |
| [float](class_float.md) | `min_distance` | `0.01` |
| [bool](class_bool.md) | `override_tip_basis` | `true` |
| [StringName](class_stringname.md) | `root_bone` | `&""` |
| [Transform3D](class_transform3d.md) | `target` | `Transform3D(1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0)` |
| [NodePath](class_nodepath.md) | `target_node` | `NodePath("")` |
| [StringName](class_stringname.md) | `tip_bone` | `&""` |
| [bool](class_bool.md) | `use_magnet` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Skeleton3D](class_skeleton3d.md) | `get_parent_skeleton() const` |
| [bool](class_bool.md) | `is_running()` |
| `void` | `start(one_time: bool = false)` |
| `void` | `stop()` |

## Property Descriptions

### `interpolation` (`float`)

Interpolation value for how much the IK results are applied to the current skeleton bone chain. A value of `1.0` will overwrite all skeleton bone transforms completely while a value of `0.0` will visually disable the SkeletonIK.

### `magnet` (`Vector3`)

Secondary target position (first is `target` property or `target_node`) for the IK chain. Use magnet position (pole target) to control the bending of the IK chain. Only works if the bone chain has more than 2 bones. The middle chain bone position will be linearly interpolated with the magnet position.

### `max_iterations` (`int`)

Number of iteration loops used by the IK solver to produce more accurate (and elegant) bone chain results.

### `min_distance` (`float`)

The minimum distance between bone and goal target. If the distance is below this value, the IK solver stops further iterations.

### `override_tip_basis` (`bool`)

If `true` overwrites the rotation of the tip bone with the rotation of the `target` (or `target_node` if defined).

### `root_bone` (`StringName`)

The name of the current root bone, the first bone in the IK chain.

### `target` (`Transform3D`)

First target of the IK chain where the tip bone is placed and, if `override_tip_basis` is `true`, how the tip bone is rotated. If a `target_node` path is available the nodes transform is used instead and this property is ignored.

### `target_node` (`NodePath`)

Target node [NodePath](class_nodepath.md) for the IK chain. If available, the node's current [Transform3D](class_transform3d.md) is used instead of the `target` property.

### `tip_bone` (`StringName`)

The name of the current tip bone, the last bone in the IK chain placed at the `target` transform (or `target_node` if defined).

### `use_magnet` (`bool`)

If `true`, instructs the IK solver to consider the secondary magnet target (pole target) when calculating the bone chain. Use the magnet position (pole target) to control the bending of the IK chain.

## Method Descriptions

### `get_parent_skeleton() const`

Returns the parent [Skeleton3D](class_skeleton3d.md) node that was present when SkeletonIK entered the scene tree. Returns `null` if the parent node was not a [Skeleton3D](class_skeleton3d.md) node when SkeletonIK3D entered the scene tree.

### `is_running()`

Returns `true` if SkeletonIK is applying IK effects on continues frames to the [Skeleton3D](class_skeleton3d.md) bones. Returns `false` if SkeletonIK is stopped or `start` was used with the `one_time` parameter set to `true`.

### `start(one_time: bool = false)`

Starts applying IK effects on each frame to the [Skeleton3D](class_skeleton3d.md) bones but will only take effect starting on the next frame. If `one_time` is `true`, this will take effect immediately but also reset on the next frame.

### `stop()`

Stops applying IK effects on each frame to the [Skeleton3D](class_skeleton3d.md) bones and also calls `Skeleton3D.clear_bones_global_pose_override` to remove existing overrides on all bones.

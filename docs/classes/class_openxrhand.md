# OpenXRHand

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**Node supporting hand and finger tracking in OpenXR.**

## Description

This node enables OpenXR's hand tracking functionality. The node should be a child node of an [XROrigin3D](class_xrorigin3d.md) node, tracking will update its position to the player's tracked hand Palm joint location (the center of the middle finger's metacarpal bone). This node also updates the skeleton of a properly skinned hand or avatar model.
		If the skeleton is a hand (one of the hand bones is the root node of the skeleton), then the skeleton will be placed relative to the hand palm location and the hand mesh and skeleton should be children of the OpenXRHand node.
		If the hand bones are part of a full skeleton, then the root of the hand will keep its location with the assumption that IK is used to position the hand and arm.
		By default the skeleton hand bones are repositioned to match the size of the tracked hand. To preserve the modeled bone sizes change `bone_update` to apply rotation only.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `bone_update` | `0` |
| [int](class_int.md) | `hand` | `0` |
| [NodePath](class_nodepath.md) | `hand_skeleton` | `NodePath("")` |
| [int](class_int.md) | `motion_range` | `0` |
| [int](class_int.md) | `skeleton_rig` | `0` |

## Enumerations & Constants

- [Hands] `HAND_LEFT = 0` — Tracking the player's left hand.
- [Hands] `HAND_RIGHT = 1` — Tracking the player's right hand.
- [Hands] `HAND_MAX = 2` — Maximum supported hands.
- [MotionRange] `MOTION_RANGE_UNOBSTRUCTED = 0` — When player grips, hand skeleton will form a full fist.
- [MotionRange] `MOTION_RANGE_CONFORM_TO_CONTROLLER = 1` — When player grips, hand skeleton conforms to the controller the player is holding.
- [MotionRange] `MOTION_RANGE_MAX = 2` — Maximum supported motion ranges.
- [SkeletonRig] `SKELETON_RIG_OPENXR = 0` — An OpenXR compliant skeleton.
- [SkeletonRig] `SKELETON_RIG_HUMANOID = 1` — A [SkeletonProfileHumanoid](class_skeletonprofilehumanoid.md) compliant skeleton.
- [SkeletonRig] `SKELETON_RIG_MAX = 2` — Maximum supported hands.
- [BoneUpdate] `BONE_UPDATE_FULL = 0` — The skeletons bones are fully updated (both position and rotation) to match the tracked bones.
- [BoneUpdate] `BONE_UPDATE_ROTATION_ONLY = 1` — The skeletons bones are only rotated to align with the tracked bones, preserving bone length.
- [BoneUpdate] `BONE_UPDATE_MAX = 2` — Maximum supported bone update mode.

## Property Descriptions

### `bone_update` (`int`)

Specify the type of updates to perform on the bone.

### `hand` (`int`)

Specifies whether this node tracks the left or right hand of the player.

### `hand_skeleton` (`NodePath`)

Set a [Skeleton3D](class_skeleton3d.md) node for which the pose positions will be updated.

### `motion_range` (`int`)

Set the motion range (if supported) limiting the hand motion.

### `skeleton_rig` (`int`)

Set the type of skeleton rig the `hand_skeleton` is compliant with.

# XRHandModifier3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SkeletonModifier3D](class_skeletonmodifier3d.md)

**A node for driving hand meshes from [XRHandTracker](class_xrhandtracker.md) data.**

## Description

This node uses hand tracking data from an [XRHandTracker](class_xrhandtracker.md) to pose the skeleton of a hand mesh.
		Positioning of hands is performed by creating an [XRNode3D](class_xrnode3d.md) ancestor of the hand mesh driven by the same [XRHandTracker](class_xrhandtracker.md).
		The hand tracking position-data is scaled by `Skeleton3D.motion_scale` when applied to the skeleton, which can be used to adjust the tracked hand to match the scale of the hand model.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `bone_update` | `0` |
| [StringName](class_stringname.md) | `hand_tracker` | `&"/user/hand_tracker/left"` |

## Enumerations & Constants

- [BoneUpdate] `BONE_UPDATE_FULL = 0` — The skeleton's bones are fully updated (both position and rotation) to match the tracked bones.
- [BoneUpdate] `BONE_UPDATE_ROTATION_ONLY = 1` — The skeleton's bones are only rotated to align with the tracked bones, preserving bone length.
- [BoneUpdate] `BONE_UPDATE_MAX = 2` — Represents the size of the `BoneUpdate` enum.

## Property Descriptions

### `bone_update` (`int`)

Specifies the type of updates to perform on the bones.

### `hand_tracker` (`StringName`)

The name of the [XRHandTracker](class_xrhandtracker.md) registered with [XRServer](class_xrserver.md) to obtain the hand tracking data from.

# XRBodyModifier3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SkeletonModifier3D](class_skeletonmodifier3d.md)

**A node for driving body meshes from [XRBodyTracker](class_xrbodytracker.md) data.**

## Description

This node uses body tracking data from an [XRBodyTracker](class_xrbodytracker.md) to pose the skeleton of a body mesh.
		Positioning of the body is performed by creating an [XRNode3D](class_xrnode3d.md) ancestor of the body mesh driven by the same [XRBodyTracker](class_xrbodytracker.md).
		The body tracking position-data is scaled by `Skeleton3D.motion_scale` when applied to the skeleton, which can be used to adjust the tracked body to match the scale of the body model.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [StringName](class_stringname.md) | `body_tracker` | `&"/user/body_tracker"` |
| [int](class_int.md) | `body_update` | `7` |
| [int](class_int.md) | `bone_update` | `0` |

## Enumerations & Constants

- [BodyUpdate] `BODY_UPDATE_UPPER_BODY = 1` — The skeleton's upper body joints are updated.
- [BodyUpdate] `BODY_UPDATE_LOWER_BODY = 2` — The skeleton's lower body joints are updated.
- [BodyUpdate] `BODY_UPDATE_HANDS = 4` — The skeleton's hand joints are updated.
- [BoneUpdate] `BONE_UPDATE_FULL = 0` — The skeleton's bones are fully updated (both position and rotation) to match the tracked bones.
- [BoneUpdate] `BONE_UPDATE_ROTATION_ONLY = 1` — The skeleton's bones are only rotated to align with the tracked bones, preserving bone length.
- [BoneUpdate] `BONE_UPDATE_MAX = 2` — Represents the size of the `BoneUpdate` enum.

## Property Descriptions

### `body_tracker` (`StringName`)

The name of the [XRBodyTracker](class_xrbodytracker.md) registered with [XRServer](class_xrserver.md) to obtain the body tracking data from.

### `body_update` (`int`)

Specifies the body parts to update.

### `bone_update` (`int`)

Specifies the type of updates to perform on the bones.

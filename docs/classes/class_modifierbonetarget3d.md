# ModifierBoneTarget3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SkeletonModifier3D](class_skeletonmodifier3d.md)

**А node that dynamically copies the 3D transform of a bone in its parent [Skeleton3D](class_skeleton3d.md).**

## Description

This node selects a bone in a [Skeleton3D](class_skeleton3d.md) and attaches to it. This means that the [ModifierBoneTarget3D](class_modifierbonetarget3d.md) node will dynamically copy the 3D transform of the selected bone.
		The functionality is similar to [BoneAttachment3D](class_boneattachment3d.md), but this node adopts the [SkeletonModifier3D](class_skeletonmodifier3d.md) cycle and is intended to be used as another [SkeletonModifier3D](class_skeletonmodifier3d.md)'s target.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `bone` | `-1` |
| [String](class_string.md) | `bone_name` | `""` |

## Property Descriptions

### `bone` (`int`)

The index of the attached bone.

### `bone_name` (`String`)

The name of the attached bone.

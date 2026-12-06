# BoneAttachment3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**А node that dynamically copies or overrides the 3D transform of a bone in its parent [Skeleton3D](class_skeleton3d.md).**

## Description

This node selects a bone in a [Skeleton3D](class_skeleton3d.md) and attaches to it. This means that the [BoneAttachment3D](class_boneattachment3d.md) node will either dynamically copy or override the 3D transform of the selected bone.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `bone_idx` | `-1` |
| [String](class_string.md) | `bone_name` | `""` |
| [NodePath](class_nodepath.md) | `external_skeleton` | `—` |
| [bool](class_bool.md) | `override_pose` | `false` |
| [int](class_int.md) | `physics_interpolation_mode` | `2` |
| [bool](class_bool.md) | `use_external_skeleton` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Skeleton3D](class_skeleton3d.md) | `get_skeleton()` |
| `void` | `on_skeleton_update()` |

## Property Descriptions

### `bone_idx` (`int`)

The index of the attached bone.

### `bone_name` (`String`)

The name of the attached bone.

### `external_skeleton` (`NodePath`)

The [NodePath](class_nodepath.md) to the external [Skeleton3D](class_skeleton3d.md) node.

### `override_pose` (`bool`)

Whether the [BoneAttachment3D](class_boneattachment3d.md) node will override the bone pose of the bone it is attached to. When set to `true`, the [BoneAttachment3D](class_boneattachment3d.md) node can change the pose of the bone. When set to `false`, the [BoneAttachment3D](class_boneattachment3d.md) will always be set to the bone's transform.
			**Note:** This override performs interruptively in the skeleton update process using signals due to the old design. It may cause unintended behavior when used at the same time with [SkeletonModifier3D](class_skeletonmodifier3d.md).

### `use_external_skeleton` (`bool`)

Whether the [BoneAttachment3D](class_boneattachment3d.md) node will use an external [Skeleton3D](class_skeleton3d.md) node rather than attempting to use its parent node as the [Skeleton3D](class_skeleton3d.md). When set to `true`, the [BoneAttachment3D](class_boneattachment3d.md) node will use the external [Skeleton3D](class_skeleton3d.md) node set in `external_skeleton`.

## Method Descriptions

### `get_skeleton()`

Returns the parent or external [Skeleton3D](class_skeleton3d.md) node if it exists, otherwise returns `null`.

### `on_skeleton_update()`

A function that is called automatically when the [Skeleton3D](class_skeleton3d.md) is updated. This function is where the [BoneAttachment3D](class_boneattachment3d.md) node updates its position so it is correctly bound when it is *not* set to override the bone pose.

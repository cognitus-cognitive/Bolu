# SkeletonModification2DTwoBoneIK

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SkeletonModification2D](class_skeletonmodification2d.md)

**A modification that rotates two bones using the law of cosines to reach the target.**

## Description

This [SkeletonModification2D](class_skeletonmodification2d.md) uses an algorithm typically called TwoBoneIK. This algorithm works by leveraging the law of cosines and the lengths of the bones to figure out what rotation the bones currently have, and what rotation they need to make a complete triangle, where the first bone, the second bone, and the target form the three vertices of the triangle. Because the algorithm works by making a triangle, it can only operate on two bones.
		TwoBoneIK is great for arms, legs, and really any joints that can be represented by just two bones that bend to reach a target. This solver is more lightweight than [SkeletonModification2DFABRIK](class_skeletonmodification2dfabrik.md), but gives similar, natural looking results.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `flip_bend_direction` | `false` |
| [float](class_float.md) | `target_maximum_distance` | `0.0` |
| [float](class_float.md) | `target_minimum_distance` | `0.0` |
| [NodePath](class_nodepath.md) | `target_nodepath` | `NodePath("")` |

## Methods

| Return | Signature |
| :--- | :--- |
| [NodePath](class_nodepath.md) | `get_joint_one_bone2d_node() const` |
| [int](class_int.md) | `get_joint_one_bone_idx() const` |
| [NodePath](class_nodepath.md) | `get_joint_two_bone2d_node() const` |
| [int](class_int.md) | `get_joint_two_bone_idx() const` |
| `void` | `set_joint_one_bone2d_node(bone2d_node: NodePath)` |
| `void` | `set_joint_one_bone_idx(bone_idx: int)` |
| `void` | `set_joint_two_bone2d_node(bone2d_node: NodePath)` |
| `void` | `set_joint_two_bone_idx(bone_idx: int)` |

## Property Descriptions

### `flip_bend_direction` (`bool`)

If `true`, the bones in the modification will bend outward as opposed to inwards when contracting. If `false`, the bones will bend inwards when contracting.

### `target_maximum_distance` (`float`)

The maximum distance the target can be at. If the target is farther than this distance, the modification will solve as if it's at this maximum distance. When set to `0`, the modification will solve without distance constraints.

### `target_minimum_distance` (`float`)

The minimum distance the target can be at. If the target is closer than this distance, the modification will solve as if it's at this minimum distance. When set to `0`, the modification will solve without distance constraints.

### `target_nodepath` (`NodePath`)

The NodePath to the node that is the target for the TwoBoneIK modification. This node is what the modification will use when bending the [Bone2D](class_bone2d.md) nodes.

## Method Descriptions

### `get_joint_one_bone2d_node() const`

Returns the [Bone2D](class_bone2d.md) node that is being used as the first bone in the TwoBoneIK modification.

### `get_joint_one_bone_idx() const`

Returns the index of the [Bone2D](class_bone2d.md) node that is being used as the first bone in the TwoBoneIK modification.

### `get_joint_two_bone2d_node() const`

Returns the [Bone2D](class_bone2d.md) node that is being used as the second bone in the TwoBoneIK modification.

### `get_joint_two_bone_idx() const`

Returns the index of the [Bone2D](class_bone2d.md) node that is being used as the second bone in the TwoBoneIK modification.

### `set_joint_one_bone2d_node(bone2d_node: NodePath)`

Sets the [Bone2D](class_bone2d.md) node that is being used as the first bone in the TwoBoneIK modification.

### `set_joint_one_bone_idx(bone_idx: int)`

Sets the index of the [Bone2D](class_bone2d.md) node that is being used as the first bone in the TwoBoneIK modification.

### `set_joint_two_bone2d_node(bone2d_node: NodePath)`

Sets the [Bone2D](class_bone2d.md) node that is being used as the second bone in the TwoBoneIK modification.

### `set_joint_two_bone_idx(bone_idx: int)`

Sets the index of the [Bone2D](class_bone2d.md) node that is being used as the second bone in the TwoBoneIK modification.

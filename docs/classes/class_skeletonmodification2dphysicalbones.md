# SkeletonModification2DPhysicalBones

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SkeletonModification2D](class_skeletonmodification2d.md)

**A modification that applies the transforms of [PhysicalBone2D](class_physicalbone2d.md) nodes to [Bone2D](class_bone2d.md) nodes.**

## Description

This modification takes the transforms of [PhysicalBone2D](class_physicalbone2d.md) nodes and applies them to [Bone2D](class_bone2d.md) nodes. This allows the [Bone2D](class_bone2d.md) nodes to react to physics thanks to the linked [PhysicalBone2D](class_physicalbone2d.md) nodes.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `physical_bone_chain_length` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `fetch_physical_bones()` |
| [NodePath](class_nodepath.md) | `get_physical_bone_node(joint_idx: int) const` |
| `void` | `set_physical_bone_node(joint_idx: int, physicalbone2d_node: NodePath)` |
| `void` | `start_simulation(bones: StringName[] = [])` |
| `void` | `stop_simulation(bones: StringName[] = [])` |

## Property Descriptions

### `physical_bone_chain_length` (`int`)

The number of [PhysicalBone2D](class_physicalbone2d.md) nodes linked in this modification.

## Method Descriptions

### `fetch_physical_bones()`

Empties the list of [PhysicalBone2D](class_physicalbone2d.md) nodes and populates it with all [PhysicalBone2D](class_physicalbone2d.md) nodes that are children of the [Skeleton2D](class_skeleton2d.md).

### `get_physical_bone_node(joint_idx: int) const`

Returns the [PhysicalBone2D](class_physicalbone2d.md) node at `joint_idx`.

### `set_physical_bone_node(joint_idx: int, physicalbone2d_node: NodePath)`

Sets the [PhysicalBone2D](class_physicalbone2d.md) node at `joint_idx`.
				**Note:** This is just the index used for this modification, not the bone index used in the [Skeleton2D](class_skeleton2d.md).

### `start_simulation(bones: StringName[] = [])`

Tell the [PhysicalBone2D](class_physicalbone2d.md) nodes to start simulating and interacting with the physics world.
				Optionally, an array of bone names can be passed to this function, and that will cause only [PhysicalBone2D](class_physicalbone2d.md) nodes with those names to start simulating.

### `stop_simulation(bones: StringName[] = [])`

Tell the [PhysicalBone2D](class_physicalbone2d.md) nodes to stop simulating and interacting with the physics world.
				Optionally, an array of bone names can be passed to this function, and that will cause only [PhysicalBone2D](class_physicalbone2d.md) nodes with those names to stop simulating.

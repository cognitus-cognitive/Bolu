# PhysicalBone2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RigidBody2D](class_rigidbody2d.md)

**A [RigidBody2D](class_rigidbody2d.md)-derived node used to make [Bone2D](class_bone2d.md)s in a [Skeleton2D](class_skeleton2d.md) react to physics.**

## Description

The [PhysicalBone2D](class_physicalbone2d.md) node is a [RigidBody2D](class_rigidbody2d.md)-based node that can be used to make [Bone2D](class_bone2d.md)s in a [Skeleton2D](class_skeleton2d.md) react to physics.
		**Note:** To make the [Bone2D](class_bone2d.md)s visually follow the [PhysicalBone2D](class_physicalbone2d.md) node, use a [SkeletonModification2DPhysicalBones](class_skeletonmodification2dphysicalbones.md) modification on the [Skeleton2D](class_skeleton2d.md) parent.
		**Note:** The [PhysicalBone2D](class_physicalbone2d.md) node does not automatically create a [Joint2D](class_joint2d.md) node to keep [PhysicalBone2D](class_physicalbone2d.md) nodes together. They must be created manually. For most cases, you want to use a [PinJoint2D](class_pinjoint2d.md) node. The [PhysicalBone2D](class_physicalbone2d.md) node will automatically configure the [Joint2D](class_joint2d.md) node once it's been added as a child node.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `auto_configure_joint` | `true` |
| [int](class_int.md) | `bone2d_index` | `-1` |
| [NodePath](class_nodepath.md) | `bone2d_nodepath` | `NodePath("")` |
| [bool](class_bool.md) | `follow_bone_when_simulating` | `false` |
| [bool](class_bool.md) | `simulate_physics` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Joint2D](class_joint2d.md) | `get_joint() const` |
| [bool](class_bool.md) | `is_simulating_physics() const` |

## Property Descriptions

### `auto_configure_joint` (`bool`)

If `true`, the [PhysicalBone2D](class_physicalbone2d.md) will automatically configure the first [Joint2D](class_joint2d.md) child node. The automatic configuration is limited to setting up the node properties and positioning the [Joint2D](class_joint2d.md).

### `bone2d_index` (`int`)

The index of the [Bone2D](class_bone2d.md) that this [PhysicalBone2D](class_physicalbone2d.md) should simulate.

### `bone2d_nodepath` (`NodePath`)

The [NodePath](class_nodepath.md) to the [Bone2D](class_bone2d.md) that this [PhysicalBone2D](class_physicalbone2d.md) should simulate.

### `follow_bone_when_simulating` (`bool`)

If `true`, the [PhysicalBone2D](class_physicalbone2d.md) will keep the transform of the bone it is bound to when simulating physics.

### `simulate_physics` (`bool`)

If `true`, the [PhysicalBone2D](class_physicalbone2d.md) will start simulating using physics. If `false`, the [PhysicalBone2D](class_physicalbone2d.md) will follow the transform of the [Bone2D](class_bone2d.md) node.
			**Note:** To have the [Bone2D](class_bone2d.md)s visually follow the [PhysicalBone2D](class_physicalbone2d.md), use a [SkeletonModification2DPhysicalBones](class_skeletonmodification2dphysicalbones.md) modification on the [Skeleton2D](class_skeleton2d.md) node with the [Bone2D](class_bone2d.md) nodes.

## Method Descriptions

### `get_joint() const`

Returns the first [Joint2D](class_joint2d.md) child node, if one exists. This is mainly a helper function to make it easier to get the [Joint2D](class_joint2d.md) that the [PhysicalBone2D](class_physicalbone2d.md) is autoconfiguring.

### `is_simulating_physics() const`

Returns a boolean that indicates whether the [PhysicalBone2D](class_physicalbone2d.md) is running and simulating using the Bolu 2D physics engine. When `true`, the PhysicalBone2D node is using physics.

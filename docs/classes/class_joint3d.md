# Joint3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**Abstract base class for all 3D physics joints.**

## Description

Abstract base class for all joints in 3D physics. 3D joints bind together two physics bodies (`node_a` and `node_b`) and apply a constraint. If only one body is defined, it is attached to a fixed [StaticBody3D](class_staticbody3d.md) without collision shapes.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `exclude_nodes_from_collision` | `true` |
| [NodePath](class_nodepath.md) | `node_a` | `NodePath("")` |
| [NodePath](class_nodepath.md) | `node_b` | `NodePath("")` |
| [int](class_int.md) | `solver_priority` | `1` |

## Methods

| Return | Signature |
| :--- | :--- |
| [RID](class_rid.md) | `get_rid() const` |

## Property Descriptions

### `exclude_nodes_from_collision` (`bool`)

If `true`, the two bodies bound together do not collide with each other.

### `node_a` (`NodePath`)

Path to the first node (A) attached to the joint. The node must inherit [PhysicsBody3D](class_physicsbody3d.md).
			If left empty and `node_b` is set, the body is attached to a fixed [StaticBody3D](class_staticbody3d.md) without collision shapes.

### `node_b` (`NodePath`)

Path to the second node (B) attached to the joint. The node must inherit [PhysicsBody3D](class_physicsbody3d.md).
			If left empty and `node_a` is set, the body is attached to a fixed [StaticBody3D](class_staticbody3d.md) without collision shapes.

### `solver_priority` (`int`)

The priority used to define which solver is executed first for multiple joints. The lower the value, the higher the priority.
			**Note:** Only supported when using GodotPhysics3D. This property is ignored when using Jolt Physics.

## Method Descriptions

### `get_rid() const`

Returns the joint's internal [RID](class_rid.md) from the [PhysicsServer3D](class_physicsserver3d.md).

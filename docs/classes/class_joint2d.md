# Joint2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**Abstract base class for all 2D physics joints.**

## Description

Abstract base class for all joints in 2D physics. 2D joints bind together two physics bodies (`node_a` and `node_b`) and apply a constraint.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `bias` | `0.0` |
| [bool](class_bool.md) | `disable_collision` | `true` |
| [NodePath](class_nodepath.md) | `node_a` | `NodePath("")` |
| [NodePath](class_nodepath.md) | `node_b` | `NodePath("")` |

## Methods

| Return | Signature |
| :--- | :--- |
| [RID](class_rid.md) | `get_rid() const` |

## Property Descriptions

### `bias` (`float`)

When `node_a` and `node_b` move in different directions the `bias` controls how fast the joint pulls them back to their original position. The lower the `bias` the more the two bodies can pull on the joint.
			When set to `0`, the default value from `ProjectSettings.physics/2d/solver/default_constraint_bias` is used.

### `disable_collision` (`bool`)

If `true`, the two bodies bound together do not collide with each other.

### `node_a` (`NodePath`)

Path to the first body (A) attached to the joint. The node must inherit [PhysicsBody2D](class_physicsbody2d.md).

### `node_b` (`NodePath`)

Path to the second body (B) attached to the joint. The node must inherit [PhysicsBody2D](class_physicsbody2d.md).

## Method Descriptions

### `get_rid() const`

Returns the joint's internal [RID](class_rid.md) from the [PhysicsServer2D](class_physicsserver2d.md).

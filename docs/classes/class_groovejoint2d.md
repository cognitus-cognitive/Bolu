# GrooveJoint2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Joint2D](class_joint2d.md)

**A physics joint that restricts the movement of two 2D physics bodies to a fixed axis.**

## Description

A physics joint that restricts the movement of two 2D physics bodies to a fixed axis. For example, a [StaticBody2D](class_staticbody2d.md) representing a piston base can be attached to a [RigidBody2D](class_rigidbody2d.md) representing the piston head, moving up and down.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `initial_offset` | `25.0` |
| [float](class_float.md) | `length` | `50.0` |

## Property Descriptions

### `initial_offset` (`float`)

The body B's initial anchor position defined by the joint's origin and a local offset `initial_offset` along the joint's Y axis (along the groove).

### `length` (`float`)

The groove's length. The groove is from the joint's origin towards `length` along the joint's local Y axis.

# CylinderShape3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Shape3D](class_shape3d.md)

**A 3D cylinder shape used for physics collision.**

## Description

A 3D cylinder shape, intended for use in physics. Usually used to provide a shape for a [CollisionShape3D](class_collisionshape3d.md).
		**Note:** There are several known bugs with cylinder collision shapes. Using [CapsuleShape3D](class_capsuleshape3d.md) or [BoxShape3D](class_boxshape3d.md) instead is recommended.
		**Performance:** [CylinderShape3D](class_cylindershape3d.md) is fast to check collisions against, but it is slower than [CapsuleShape3D](class_capsuleshape3d.md), [BoxShape3D](class_boxshape3d.md), and [SphereShape3D](class_sphereshape3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `height` | `2.0` |
| [float](class_float.md) | `radius` | `0.5` |

## Property Descriptions

### `height` (`float`)

The cylinder's height.

### `radius` (`float`)

The cylinder's radius.

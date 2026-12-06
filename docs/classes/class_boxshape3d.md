# BoxShape3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Shape3D](class_shape3d.md)

**A 3D box shape used for physics collision.**

## Description

A 3D box shape, intended for use in physics. Usually used to provide a shape for a [CollisionShape3D](class_collisionshape3d.md).
		**Performance:** [BoxShape3D](class_boxshape3d.md) is fast to check collisions against. It is faster than [CapsuleShape3D](class_capsuleshape3d.md) and [CylinderShape3D](class_cylindershape3d.md), but slower than [SphereShape3D](class_sphereshape3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector3](class_vector3.md) | `size` | `Vector3(1, 1, 1)` |

## Property Descriptions

### `size` (`Vector3`)

The box's width, height and depth.

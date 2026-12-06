# SphereShape3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Shape3D](class_shape3d.md)

**A 3D sphere shape used for physics collision.**

## Description

A 3D sphere shape, intended for use in physics. Usually used to provide a shape for a [CollisionShape3D](class_collisionshape3d.md).
		**Performance:** [SphereShape3D](class_sphereshape3d.md) is fast to check collisions against. It is faster than [BoxShape3D](class_boxshape3d.md), [CapsuleShape3D](class_capsuleshape3d.md), and [CylinderShape3D](class_cylindershape3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `radius` | `0.5` |

## Property Descriptions

### `radius` (`float`)

The sphere's radius. The shape's diameter is double the radius.

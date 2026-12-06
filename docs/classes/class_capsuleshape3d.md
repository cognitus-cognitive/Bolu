# CapsuleShape3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Shape3D](class_shape3d.md)

**A 3D capsule shape used for physics collision.**

## Description

A 3D capsule shape, intended for use in physics. Usually used to provide a shape for a [CollisionShape3D](class_collisionshape3d.md).
		**Performance:** [CapsuleShape3D](class_capsuleshape3d.md) is fast to check collisions against. It is faster than [CylinderShape3D](class_cylindershape3d.md), but slower than [SphereShape3D](class_sphereshape3d.md) and [BoxShape3D](class_boxshape3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `height` | `2.0` |
| [float](class_float.md) | `mid_height` | `—` |
| [float](class_float.md) | `radius` | `0.5` |

## Property Descriptions

### `height` (`float`)

The capsule's full height, including the hemispheres.
			**Note:** The `height` of a capsule must be at least twice its `radius`. Otherwise, the capsule becomes a sphere. If the `height` is less than twice the `radius`, the properties adjust to a valid value.

### `mid_height` (`float`)

The capsule's height, excluding the hemispheres. This is the height of the central cylindrical part in the middle of the capsule, and is the distance between the centers of the two hemispheres. This is a wrapper for `height`.

### `radius` (`float`)

The capsule's radius.
			**Note:** The `radius` of a capsule cannot be greater than half of its `height`. Otherwise, the capsule becomes a sphere. If the `radius` is greater than half of the `height`, the properties adjust to a valid value.

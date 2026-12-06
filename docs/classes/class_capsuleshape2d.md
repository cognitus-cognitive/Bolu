# CapsuleShape2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Shape2D](class_shape2d.md)

**A 2D capsule shape used for physics collision.**

## Description

A 2D capsule shape, intended for use in physics. Usually used to provide a shape for a [CollisionShape2D](class_collisionshape2d.md).
		**Performance:** [CapsuleShape2D](class_capsuleshape2d.md) is fast to check collisions against, but it is slower than [RectangleShape2D](class_rectangleshape2d.md) and [CircleShape2D](class_circleshape2d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `height` | `30.0` |
| [float](class_float.md) | `mid_height` | `—` |
| [float](class_float.md) | `radius` | `10.0` |

## Property Descriptions

### `height` (`float`)

The capsule's full height, including the semicircles.
			**Note:** The `height` of a capsule must be at least twice its `radius`. Otherwise, the capsule becomes a circle. If the `height` is less than twice the `radius`, the properties adjust to a valid value.

### `mid_height` (`float`)

The capsule's height, excluding the semicircles. This is the height of the central rectangular part in the middle of the capsule, and is the distance between the centers of the two semicircles. This is a wrapper for `height`.

### `radius` (`float`)

The capsule's radius.
			**Note:** The `radius` of a capsule cannot be greater than half of its `height`. Otherwise, the capsule becomes a circle. If the `radius` is greater than half of the `height`, the properties adjust to a valid value.

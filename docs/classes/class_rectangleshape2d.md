# RectangleShape2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Shape2D](class_shape2d.md)

**A 2D rectangle shape used for physics collision.**

## Description

A 2D rectangle shape, intended for use in physics. Usually used to provide a shape for a [CollisionShape2D](class_collisionshape2d.md).
		**Performance:** [RectangleShape2D](class_rectangleshape2d.md) is fast to check collisions against. It is faster than [CapsuleShape2D](class_capsuleshape2d.md), but slower than [CircleShape2D](class_circleshape2d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector2](class_vector2.md) | `size` | `Vector2(20, 20)` |

## Property Descriptions

### `size` (`Vector2`)

The rectangle's width and height.

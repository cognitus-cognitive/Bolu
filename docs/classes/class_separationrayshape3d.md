# SeparationRayShape3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Shape3D](class_shape3d.md)

**A 3D ray shape used for physics collision that tries to separate itself from any collider.**

## Description

A 3D ray shape, intended for use in physics. Usually used to provide a shape for a [CollisionShape3D](class_collisionshape3d.md). When a [SeparationRayShape3D](class_separationrayshape3d.md) collides with an object, it tries to separate itself from it by moving its endpoint to the collision point. For example, a [SeparationRayShape3D](class_separationrayshape3d.md) next to a character can allow it to instantly move up when touching stairs.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `length` | `1.0` |
| [bool](class_bool.md) | `slide_on_slope` | `false` |

## Property Descriptions

### `length` (`float`)

The ray's length.

### `slide_on_slope` (`bool`)

If `false` (default), the shape always separates and returns a normal along its own direction.
			If `true`, the shape can return the correct normal and separate in any direction, allowing sliding motion on slopes.

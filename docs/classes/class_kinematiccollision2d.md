# KinematicCollision2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Holds collision data from the movement of a [PhysicsBody2D](class_physicsbody2d.md).**

## Description

Holds collision data from the movement of a [PhysicsBody2D](class_physicsbody2d.md), usually from `PhysicsBody2D.move_and_collide`. When a [PhysicsBody2D](class_physicsbody2d.md) is moved, it stops if it detects a collision with another body. If a collision is detected, a [KinematicCollision2D](class_kinematiccollision2d.md) object is returned.
		The collision data includes the colliding object, the remaining motion, and the collision position. This data can be used to determine a custom response to the collision.

## Methods

| Return | Signature |
| :--- | :--- |
| [float](class_float.md) | `get_angle(up_direction: Vector2 = Vector2(0, -1)) const` |
| [Object](class_object.md) | `get_collider() const` |
| [int](class_int.md) | `get_collider_id() const` |
| [RID](class_rid.md) | `get_collider_rid() const` |
| [Object](class_object.md) | `get_collider_shape() const` |
| [int](class_int.md) | `get_collider_shape_index() const` |
| [Vector2](class_vector2.md) | `get_collider_velocity() const` |
| [float](class_float.md) | `get_depth() const` |
| [Object](class_object.md) | `get_local_shape() const` |
| [Vector2](class_vector2.md) | `get_normal() const` |
| [Vector2](class_vector2.md) | `get_position() const` |
| [Vector2](class_vector2.md) | `get_remainder() const` |
| [Vector2](class_vector2.md) | `get_travel() const` |

## Method Descriptions

### `get_angle(up_direction: Vector2 = Vector2(0, -1)) const`

Returns the collision angle according to `up_direction`, which is `Vector2.UP` by default. This value is always positive.

### `get_collider() const`

Returns the colliding body's attached [Object](class_object.md).

### `get_collider_id() const`

Returns the unique instance ID of the colliding body's attached [Object](class_object.md). See `Object.get_instance_id`.

### `get_collider_rid() const`

Returns the colliding body's [RID](class_rid.md) used by the [PhysicsServer2D](class_physicsserver2d.md).

### `get_collider_shape() const`

Returns the colliding body's shape.

### `get_collider_shape_index() const`

Returns the colliding body's shape index. See [CollisionObject2D](class_collisionobject2d.md).

### `get_collider_velocity() const`

Returns the colliding body's velocity.

### `get_depth() const`

Returns the colliding body's length of overlap along the collision normal.

### `get_local_shape() const`

Returns the moving object's colliding shape.

### `get_normal() const`

Returns the colliding body's shape's normal at the point of collision.

### `get_position() const`

Returns the point of collision in global coordinates.

### `get_remainder() const`

Returns the moving object's remaining movement vector.

### `get_travel() const`

Returns the moving object's travel before collision.

# PhysicsTestMotionResult2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Describes the motion and collision result from `PhysicsServer2D.body_test_motion`.**

## Description

Describes the motion and collision result from `PhysicsServer2D.body_test_motion`.

## Methods

| Return | Signature |
| :--- | :--- |
| [Object](class_object.md) | `get_collider() const` |
| [int](class_int.md) | `get_collider_id() const` |
| [RID](class_rid.md) | `get_collider_rid() const` |
| [int](class_int.md) | `get_collider_shape() const` |
| [Vector2](class_vector2.md) | `get_collider_velocity() const` |
| [float](class_float.md) | `get_collision_depth() const` |
| [int](class_int.md) | `get_collision_local_shape() const` |
| [Vector2](class_vector2.md) | `get_collision_normal() const` |
| [Vector2](class_vector2.md) | `get_collision_point() const` |
| [float](class_float.md) | `get_collision_safe_fraction() const` |
| [float](class_float.md) | `get_collision_unsafe_fraction() const` |
| [Vector2](class_vector2.md) | `get_remainder() const` |
| [Vector2](class_vector2.md) | `get_travel() const` |

## Method Descriptions

### `get_collider() const`

Returns the colliding body's attached [Object](class_object.md), if a collision occurred.

### `get_collider_id() const`

Returns the unique instance ID of the colliding body's attached [Object](class_object.md), if a collision occurred. See `Object.get_instance_id`.

### `get_collider_rid() const`

Returns the colliding body's [RID](class_rid.md) used by the [PhysicsServer2D](class_physicsserver2d.md), if a collision occurred.

### `get_collider_shape() const`

Returns the colliding body's shape index, if a collision occurred. See [CollisionObject2D](class_collisionobject2d.md).

### `get_collider_velocity() const`

Returns the colliding body's velocity, if a collision occurred.

### `get_collision_depth() const`

Returns the length of overlap along the collision normal, if a collision occurred.

### `get_collision_local_shape() const`

Returns the moving object's colliding shape, if a collision occurred.

### `get_collision_normal() const`

Returns the colliding body's shape's normal at the point of collision, if a collision occurred.

### `get_collision_point() const`

Returns the point of collision in global coordinates, if a collision occurred.

### `get_collision_safe_fraction() const`

Returns the maximum fraction of the motion that can occur without a collision, between `0` and `1`.

### `get_collision_unsafe_fraction() const`

Returns the minimum fraction of the motion needed to collide, if a collision occurred, between `0` and `1`.

### `get_remainder() const`

Returns the moving object's remaining movement vector.

### `get_travel() const`

Returns the moving object's travel before collision.

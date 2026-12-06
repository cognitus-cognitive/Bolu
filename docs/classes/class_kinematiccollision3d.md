# KinematicCollision3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Holds collision data from the movement of a [PhysicsBody3D](class_physicsbody3d.md).**

## Description

Holds collision data from the movement of a [PhysicsBody3D](class_physicsbody3d.md), usually from `PhysicsBody3D.move_and_collide`. When a [PhysicsBody3D](class_physicsbody3d.md) is moved, it stops if it detects a collision with another body. If a collision is detected, a [KinematicCollision3D](class_kinematiccollision3d.md) object is returned.
		The collision data includes the colliding object, the remaining motion, and the collision position. This data can be used to determine a custom response to the collision.

## Methods

| Return | Signature |
| :--- | :--- |
| [float](class_float.md) | `get_angle(collision_index: int = 0, up_direction: Vector3 = Vector3(0, 1, 0)) const` |
| [Object](class_object.md) | `get_collider(collision_index: int = 0) const` |
| [int](class_int.md) | `get_collider_id(collision_index: int = 0) const` |
| [RID](class_rid.md) | `get_collider_rid(collision_index: int = 0) const` |
| [Object](class_object.md) | `get_collider_shape(collision_index: int = 0) const` |
| [int](class_int.md) | `get_collider_shape_index(collision_index: int = 0) const` |
| [Vector3](class_vector3.md) | `get_collider_velocity(collision_index: int = 0) const` |
| [int](class_int.md) | `get_collision_count() const` |
| [float](class_float.md) | `get_depth() const` |
| [Object](class_object.md) | `get_local_shape(collision_index: int = 0) const` |
| [Vector3](class_vector3.md) | `get_normal(collision_index: int = 0) const` |
| [Vector3](class_vector3.md) | `get_position(collision_index: int = 0) const` |
| [Vector3](class_vector3.md) | `get_remainder() const` |
| [Vector3](class_vector3.md) | `get_travel() const` |

## Method Descriptions

### `get_angle(collision_index: int = 0, up_direction: Vector3 = Vector3(0, 1, 0)) const`

Returns the collision angle according to `up_direction`, which is `Vector3.UP` by default. This value is always positive.

### `get_collider(collision_index: int = 0) const`

Returns the colliding body's attached [Object](class_object.md) given a collision index (the deepest collision by default).

### `get_collider_id(collision_index: int = 0) const`

Returns the unique instance ID of the colliding body's attached [Object](class_object.md) given a collision index (the deepest collision by default). See `Object.get_instance_id`.

### `get_collider_rid(collision_index: int = 0) const`

Returns the colliding body's [RID](class_rid.md) used by the [PhysicsServer3D](class_physicsserver3d.md) given a collision index (the deepest collision by default).

### `get_collider_shape(collision_index: int = 0) const`

Returns the colliding body's shape given a collision index (the deepest collision by default).

### `get_collider_shape_index(collision_index: int = 0) const`

Returns the colliding body's shape index given a collision index (the deepest collision by default). See [CollisionObject3D](class_collisionobject3d.md).

### `get_collider_velocity(collision_index: int = 0) const`

Returns the colliding body's velocity given a collision index (the deepest collision by default).

### `get_collision_count() const`

Returns the number of detected collisions.

### `get_depth() const`

Returns the colliding body's length of overlap along the collision normal.

### `get_local_shape(collision_index: int = 0) const`

Returns the moving object's colliding shape given a collision index (the deepest collision by default).

### `get_normal(collision_index: int = 0) const`

Returns the colliding body's shape's normal at the point of collision given a collision index (the deepest collision by default).

### `get_position(collision_index: int = 0) const`

Returns the point of collision in global coordinates given a collision index (the deepest collision by default).

### `get_remainder() const`

Returns the moving object's remaining movement vector.

### `get_travel() const`

Returns the moving object's travel before collision.

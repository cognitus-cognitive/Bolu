# PhysicsTestMotionResult3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Describes the motion and collision result from `PhysicsServer3D.body_test_motion`.**

## Description

Describes the motion and collision result from `PhysicsServer3D.body_test_motion`.

## Methods

| Return | Signature |
| :--- | :--- |
| [Object](class_object.md) | `get_collider(collision_index: int = 0) const` |
| [int](class_int.md) | `get_collider_id(collision_index: int = 0) const` |
| [RID](class_rid.md) | `get_collider_rid(collision_index: int = 0) const` |
| [int](class_int.md) | `get_collider_shape(collision_index: int = 0) const` |
| [Vector3](class_vector3.md) | `get_collider_velocity(collision_index: int = 0) const` |
| [int](class_int.md) | `get_collision_count() const` |
| [float](class_float.md) | `get_collision_depth(collision_index: int = 0) const` |
| [int](class_int.md) | `get_collision_local_shape(collision_index: int = 0) const` |
| [Vector3](class_vector3.md) | `get_collision_normal(collision_index: int = 0) const` |
| [Vector3](class_vector3.md) | `get_collision_point(collision_index: int = 0) const` |
| [float](class_float.md) | `get_collision_safe_fraction() const` |
| [float](class_float.md) | `get_collision_unsafe_fraction() const` |
| [Vector3](class_vector3.md) | `get_remainder() const` |
| [Vector3](class_vector3.md) | `get_travel() const` |

## Method Descriptions

### `get_collider(collision_index: int = 0) const`

Returns the colliding body's attached [Object](class_object.md) given a collision index (the deepest collision by default), if a collision occurred.

### `get_collider_id(collision_index: int = 0) const`

Returns the unique instance ID of the colliding body's attached [Object](class_object.md) given a collision index (the deepest collision by default), if a collision occurred. See `Object.get_instance_id`.

### `get_collider_rid(collision_index: int = 0) const`

Returns the colliding body's [RID](class_rid.md) used by the [PhysicsServer3D](class_physicsserver3d.md) given a collision index (the deepest collision by default), if a collision occurred.

### `get_collider_shape(collision_index: int = 0) const`

Returns the colliding body's shape index given a collision index (the deepest collision by default), if a collision occurred. See [CollisionObject3D](class_collisionobject3d.md).

### `get_collider_velocity(collision_index: int = 0) const`

Returns the colliding body's velocity given a collision index (the deepest collision by default), if a collision occurred.

### `get_collision_count() const`

Returns the number of detected collisions.

### `get_collision_depth(collision_index: int = 0) const`

Returns the length of overlap along the collision normal given a collision index (the deepest collision by default), if a collision occurred.

### `get_collision_local_shape(collision_index: int = 0) const`

Returns the moving object's colliding shape given a collision index (the deepest collision by default), if a collision occurred.

### `get_collision_normal(collision_index: int = 0) const`

Returns the colliding body's shape's normal at the point of collision given a collision index (the deepest collision by default), if a collision occurred.

### `get_collision_point(collision_index: int = 0) const`

Returns the point of collision in global coordinates given a collision index (the deepest collision by default), if a collision occurred.

### `get_collision_safe_fraction() const`

Returns the maximum fraction of the motion that can occur without a collision, between `0` and `1`.

### `get_collision_unsafe_fraction() const`

Returns the minimum fraction of the motion needed to collide, if a collision occurred, between `0` and `1`.

### `get_remainder() const`

Returns the moving object's remaining movement vector.

### `get_travel() const`

Returns the moving object's travel before collision.

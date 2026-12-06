# PhysicsPointQueryParameters2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Provides parameters for `PhysicsDirectSpaceState2D.intersect_point`.**

## Description

By changing various properties of this object, such as the point position, you can configure the parameters for `PhysicsDirectSpaceState2D.intersect_point`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `canvas_instance_id` | `0` |
| [bool](class_bool.md) | `collide_with_areas` | `false` |
| [bool](class_bool.md) | `collide_with_bodies` | `true` |
| [int](class_int.md) | `collision_mask` | `4294967295` |
| `RID[]` | `exclude` | `[]` |
| [Vector2](class_vector2.md) | `position` | `Vector2(0, 0)` |

## Property Descriptions

### `canvas_instance_id` (`int`)

If different from `0`, restricts the query to a specific canvas layer specified by its instance ID. See `Object.get_instance_id`.
			If `0`, restricts the query to the Viewport's default canvas layer.

### `collide_with_areas` (`bool`)

If `true`, the query will take [Area2D](class_area2d.md)s into account.

### `collide_with_bodies` (`bool`)

If `true`, the query will take [PhysicsBody2D](class_physicsbody2d.md)s into account.

### `collision_mask` (`int`)

The physics layers the query will detect (as a bitmask). By default, all collision layers are detected. See [Collision layers and masks](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/physics/physics_introduction.html#collision-layers-and-masks) in the documentation for more information.

### `exclude` (`RID[]`)

The list of object [RID](class_rid.md)s that will be excluded from collisions. Use `CollisionObject2D.get_rid` to get the [RID](class_rid.md) associated with a [CollisionObject2D](class_collisionobject2d.md)-derived node.
			**Note:** The returned array is copied and any changes to it will not update the original property value. To update the value you need to modify the returned array, and then assign it to the property again.

### `position` (`Vector2`)

The position being queried for, in global coordinates.

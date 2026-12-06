# PhysicsRayQueryParameters2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Provides parameters for `PhysicsDirectSpaceState2D.intersect_ray`.**

## Description

By changing various properties of this object, such as the ray position, you can configure the parameters for `PhysicsDirectSpaceState2D.intersect_ray`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `collide_with_areas` | `false` |
| [bool](class_bool.md) | `collide_with_bodies` | `true` |
| [int](class_int.md) | `collision_mask` | `4294967295` |
| `RID[]` | `exclude` | `[]` |
| [Vector2](class_vector2.md) | `from` | `Vector2(0, 0)` |
| [bool](class_bool.md) | `hit_from_inside` | `false` |
| [Vector2](class_vector2.md) | `to` | `Vector2(0, 0)` |

## Methods

| Return | Signature |
| :--- | :--- |
| [PhysicsRayQueryParameters2D](class_physicsrayqueryparameters2d.md) | `create(from: Vector2, to: Vector2, collision_mask: int = 4294967295, exclude: RID[] = []) static` |

## Property Descriptions

### `collide_with_areas` (`bool`)

If `true`, the query will take [Area2D](class_area2d.md)s into account.

### `collide_with_bodies` (`bool`)

If `true`, the query will take [PhysicsBody2D](class_physicsbody2d.md)s into account.

### `collision_mask` (`int`)

The physics layers the query will detect (as a bitmask). By default, all collision layers are detected. See [Collision layers and masks](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/physics/physics_introduction.html#collision-layers-and-masks) in the documentation for more information.

### `exclude` (`RID[]`)

The list of object [RID](class_rid.md)s that will be excluded from collisions. Use `CollisionObject2D.get_rid` to get the [RID](class_rid.md) associated with a [CollisionObject2D](class_collisionobject2d.md)-derived node.
			**Note:** The returned array is copied and any changes to it will not update the original property value. To update the value you need to modify the returned array, and then assign it to the property again.

### `from` (`Vector2`)

The starting point of the ray being queried for, in global coordinates.

### `hit_from_inside` (`bool`)

If `true`, the query will detect a hit when starting inside shapes. In this case the collision normal will be `Vector2(0, 0)`. Does not affect concave polygon shapes.

### `to` (`Vector2`)

The ending point of the ray being queried for, in global coordinates.

## Method Descriptions

### `create(from: Vector2, to: Vector2, collision_mask: int = 4294967295, exclude: RID[] = []) static`

Returns a new, pre-configured [PhysicsRayQueryParameters2D](class_physicsrayqueryparameters2d.md) object. Use it to quickly create query parameters using the most common options.
				
var query = PhysicsRayQueryParameters2D.create(global_position, global_position + Vector2(0, 100))
				var collision = get_world_2d().direct_space_state.intersect_ray(query)

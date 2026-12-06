# PhysicsPointQueryParameters3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Provides parameters for `PhysicsDirectSpaceState3D.intersect_point`.**

## Description

By changing various properties of this object, such as the point position, you can configure the parameters for `PhysicsDirectSpaceState3D.intersect_point`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `collide_with_areas` | `false` |
| [bool](class_bool.md) | `collide_with_bodies` | `true` |
| [int](class_int.md) | `collision_mask` | `4294967295` |
| `RID[]` | `exclude` | `[]` |
| [Vector3](class_vector3.md) | `position` | `Vector3(0, 0, 0)` |

## Property Descriptions

### `collide_with_areas` (`bool`)

If `true`, the query will take [Area3D](class_area3d.md)s into account.

### `collide_with_bodies` (`bool`)

If `true`, the query will take [PhysicsBody3D](class_physicsbody3d.md)s into account.

### `collision_mask` (`int`)

The physics layers the query will detect (as a bitmask). By default, all collision layers are detected. See [Collision layers and masks](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/physics/physics_introduction.html#collision-layers-and-masks) in the documentation for more information.

### `exclude` (`RID[]`)

The list of object [RID](class_rid.md)s that will be excluded from collisions. Use `CollisionObject3D.get_rid` to get the [RID](class_rid.md) associated with a [CollisionObject3D](class_collisionobject3d.md)-derived node.
			**Note:** The returned array is copied and any changes to it will not update the original property value. To update the value you need to modify the returned array, and then assign it to the property again.

### `position` (`Vector3`)

The position being queried for, in global coordinates.

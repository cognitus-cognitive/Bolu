# PhysicsShapeQueryParameters2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Provides parameters for [PhysicsDirectSpaceState2D](class_physicsdirectspacestate2d.md)'s methods.**

## Description

By changing various properties of this object, such as the shape, you can configure the parameters for [PhysicsDirectSpaceState2D](class_physicsdirectspacestate2d.md)'s methods.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `collide_with_areas` | `false` |
| [bool](class_bool.md) | `collide_with_bodies` | `true` |
| [int](class_int.md) | `collision_mask` | `4294967295` |
| `RID[]` | `exclude` | `[]` |
| [float](class_float.md) | `margin` | `0.0` |
| [Vector2](class_vector2.md) | `motion` | `Vector2(0, 0)` |
| [Resource](class_resource.md) | `shape` | `—` |
| [RID](class_rid.md) | `shape_rid` | `RID()` |
| [Transform2D](class_transform2d.md) | `transform` | `Transform2D(1, 0, 0, 1, 0, 0)` |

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

### `margin` (`float`)

The collision margin for the shape.

### `motion` (`Vector2`)

The motion of the shape being queried for.

### `shape` (`Resource`)

The [Shape2D](class_shape2d.md) that will be used for collision/intersection queries. This stores the actual reference which avoids the shape to be released while being used for queries, so always prefer using this over `shape_rid`.

### `shape_rid` (`RID`)

The queried shape's [RID](class_rid.md) that will be used for collision/intersection queries. Use this over `shape` if you want to optimize for performance using the Servers API:
			

```gdscript
var shape_rid = PhysicsServer2D.circle_shape_create()
			var radius = 64
			PhysicsServer2D.shape_set_data(shape_rid, radius)

			var params = PhysicsShapeQueryParameters2D.new()
			params.shape_rid = shape_rid

			# Execute physics queries here...

			# Release the shape when done with physics queries.
			PhysicsServer2D.free_rid(shape_rid)
```

			
```csharp
RID shapeRid = PhysicsServer2D.CircleShapeCreate();
			int radius = 64;
			PhysicsServer2D.ShapeSetData(shapeRid, radius);

			var params = new PhysicsShapeQueryParameters2D();
			params.ShapeRid = shapeRid;

			// Execute physics queries here...

			// Release the shape when done with physics queries.
			PhysicsServer2D.FreeRid(shapeRid);
```

### `transform` (`Transform2D`)

The queried shape's transform matrix.

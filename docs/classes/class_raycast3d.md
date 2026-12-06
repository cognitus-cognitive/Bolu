# RayCast3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**A ray in 3D space, used to find the first collision object it intersects.**

## Description

A raycast represents a ray from its origin to its `target_position` that finds the closest object along its path, if it intersects any.
		[RayCast3D](class_raycast3d.md) can ignore some objects by adding them to an exception list, by making its detection reporting ignore [Area3D](class_area3d.md)s (`collide_with_areas`) or [PhysicsBody3D](class_physicsbody3d.md)s (`collide_with_bodies`), or by configuring physics layers.
		[RayCast3D](class_raycast3d.md) calculates intersection every physics frame, and it holds the result until the next physics frame. For an immediate raycast, or if you want to configure a [RayCast3D](class_raycast3d.md) multiple times within the same physics frame, use `force_raycast_update`.
		To sweep over a region of 3D space, you can approximate the region with multiple [RayCast3D](class_raycast3d.md)s or use [ShapeCast3D](class_shapecast3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `collide_with_areas` | `false` |
| [bool](class_bool.md) | `collide_with_bodies` | `true` |
| [int](class_int.md) | `collision_mask` | `1` |
| [Color](class_color.md) | `debug_shape_custom_color` | `Color(0, 0, 0, 1)` |
| [int](class_int.md) | `debug_shape_thickness` | `2` |
| [bool](class_bool.md) | `enabled` | `true` |
| [bool](class_bool.md) | `exclude_parent` | `true` |
| [bool](class_bool.md) | `hit_back_faces` | `true` |
| [bool](class_bool.md) | `hit_from_inside` | `false` |
| [Vector3](class_vector3.md) | `target_position` | `Vector3(0, -1, 0)` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_exception(node: CollisionObject3D)` |
| `void` | `add_exception_rid(rid: RID)` |
| `void` | `clear_exceptions()` |
| `void` | `force_raycast_update()` |
| [Object](class_object.md) | `get_collider() const` |
| [RID](class_rid.md) | `get_collider_rid() const` |
| [int](class_int.md) | `get_collider_shape() const` |
| [int](class_int.md) | `get_collision_face_index() const` |
| [bool](class_bool.md) | `get_collision_mask_value(layer_number: int) const` |
| [Vector3](class_vector3.md) | `get_collision_normal() const` |
| [Vector3](class_vector3.md) | `get_collision_point() const` |
| [bool](class_bool.md) | `is_colliding() const` |
| `void` | `remove_exception(node: CollisionObject3D)` |
| `void` | `remove_exception_rid(rid: RID)` |
| `void` | `set_collision_mask_value(layer_number: int, value: bool)` |

## Property Descriptions

### `collide_with_areas` (`bool`)

If `true`, collisions with [Area3D](class_area3d.md)s will be reported.

### `collide_with_bodies` (`bool`)

If `true`, collisions with [PhysicsBody3D](class_physicsbody3d.md)s will be reported.

### `collision_mask` (`int`)

The ray's collision mask. Only objects in at least one collision layer enabled in the mask will be detected. See [Collision layers and masks](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/physics/physics_introduction.html#collision-layers-and-masks) in the documentation for more information.

### `debug_shape_custom_color` (`Color`)

The custom color to use to draw the shape in the editor and at run-time if **Visible Collision Shapes** is enabled in the **Debug** menu. This color will be highlighted at run-time if the [RayCast3D](class_raycast3d.md) is colliding with something.
			If set to `Color(0.0, 0.0, 0.0)` (by default), the color set in `ProjectSettings.debug/shapes/collision/shape_color` is used.

### `debug_shape_thickness` (`int`)

If set to `1`, a line is used as the debug shape. Otherwise, a truncated pyramid is drawn to represent the [RayCast3D](class_raycast3d.md). Requires **Visible Collision Shapes** to be enabled in the **Debug** menu for the debug shape to be visible at run-time.

### `enabled` (`bool`)

If `true`, collisions will be reported.

### `exclude_parent` (`bool`)

If `true`, this raycast will not report collisions with its parent node. This property only has an effect if the parent node is a [CollisionObject3D](class_collisionobject3d.md). See also `Node.get_parent` and `add_exception`.

### `hit_back_faces` (`bool`)

If `true`, the ray will hit back faces with concave polygon shapes with back face enabled or heightmap shapes.

### `hit_from_inside` (`bool`)

If `true`, the ray will detect a hit when starting inside shapes. In this case the collision normal will be `Vector3(0, 0, 0)`. Does not affect shapes with no volume like concave polygon or heightmap.

### `target_position` (`Vector3`)

The ray's destination point, relative to this raycast's `Node3D.position`.

## Method Descriptions

### `add_exception(node: CollisionObject3D)`

Adds a collision exception so the ray does not report collisions with the specified `node`.

### `add_exception_rid(rid: RID)`

Adds a collision exception so the ray does not report collisions with the specified [RID](class_rid.md).

### `clear_exceptions()`

Removes all collision exceptions for this ray.

### `force_raycast_update()`

Updates the collision information for the ray immediately, without waiting for the next `_physics_process` call. Use this method, for example, when the ray or its parent has changed state.
				**Note:** `enabled` does not need to be `true` for this to work.

### `get_collider() const`

Returns the first object that the ray intersects, or `null` if no object is intersecting the ray (i.e. `is_colliding` returns `false`).
				**Note:** This object is not guaranteed to be a [CollisionObject3D](class_collisionobject3d.md). For example, if the ray intersects a [CSGShape3D](class_csgshape3d.md) or a [GridMap](class_gridmap.md), the method will return a [CSGShape3D](class_csgshape3d.md) or [GridMap](class_gridmap.md) instance.

### `get_collider_rid() const`

Returns the [RID](class_rid.md) of the first object that the ray intersects, or an empty [RID](class_rid.md) if no object is intersecting the ray (i.e. `is_colliding` returns `false`).

### `get_collider_shape() const`

Returns the shape ID of the first object that the ray intersects, or `0` if no object is intersecting the ray (i.e. `is_colliding` returns `false`).
				To get the intersected shape node, for a [CollisionObject3D](class_collisionobject3d.md) target, use:
				

```gdscript
var target = get_collider() # A CollisionObject3D.
				var shape_id = get_collider_shape() # The shape index in the collider.
				var owner_id = target.shape_find_owner(shape_id) # The owner ID in the collider.
				var shape = target.shape_owner_get_owner(owner_id)
```

				
```csharp
var target = (CollisionObject3D)GetCollider(); // A CollisionObject3D.
				var shapeId = GetColliderShape(); // The shape index in the collider.
				var ownerId = target.ShapeFindOwner(shapeId); // The owner ID in the collider.
				var shape = target.ShapeOwnerGetOwner(ownerId);
```

### `get_collision_face_index() const`

Returns the collision object's face index at the collision point, or `-1` if the shape intersecting the ray is not a [ConcavePolygonShape3D](class_concavepolygonshape3d.md).

### `get_collision_mask_value(layer_number: int) const`

Returns whether or not the specified layer of the `collision_mask` is enabled, given a `layer_number` between 1 and 32.

### `get_collision_normal() const`

Returns the normal of the intersecting object's shape at the collision point, or `Vector3(0, 0, 0)` if the ray starts inside the shape and `hit_from_inside` is `true`.
				**Note:** Check that `is_colliding` returns `true` before calling this method to ensure the returned normal is valid and up-to-date.

### `get_collision_point() const`

Returns the collision point at which the ray intersects the closest object, in the global coordinate system. If `hit_from_inside` is `true` and the ray starts inside of a collision shape, this function will return the origin point of the ray.
				**Note:** Check that `is_colliding` returns `true` before calling this method to ensure the returned point is valid and up-to-date.

### `is_colliding() const`

Returns whether any object is intersecting with the ray's vector (considering the vector length).

### `remove_exception(node: CollisionObject3D)`

Removes a collision exception so the ray can report collisions with the specified `node`.

### `remove_exception_rid(rid: RID)`

Removes a collision exception so the ray can report collisions with the specified [RID](class_rid.md).

### `set_collision_mask_value(layer_number: int, value: bool)`

Based on `value`, enables or disables the specified layer in the `collision_mask`, given a `layer_number` between 1 and 32.

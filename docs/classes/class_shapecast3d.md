# ShapeCast3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**A 3D shape that sweeps a region of space to detect [CollisionObject3D](class_collisionobject3d.md)s.**

## Description

Shape casting allows to detect collision objects by sweeping its `shape` along the cast direction determined by `target_position`. This is similar to [RayCast3D](class_raycast3d.md), but it allows for sweeping a region of space, rather than just a straight line. [ShapeCast3D](class_shapecast3d.md) can detect multiple collision objects. It is useful for things like wide laser beams or snapping a simple shape to a floor.
		Immediate collision overlaps can be done with the `target_position` set to `Vector3(0, 0, 0)` and by calling `force_shapecast_update` within the same physics frame. This helps to overcome some limitations of [Area3D](class_area3d.md) when used as an instantaneous detection area, as collision information isn't immediately available to it.
		**Note:** Shape casting is more computationally expensive than ray casting.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `collide_with_areas` | `false` |
| [bool](class_bool.md) | `collide_with_bodies` | `true` |
| [int](class_int.md) | `collision_mask` | `1` |
| [Array](class_array.md) | `collision_result` | `[]` |
| [Color](class_color.md) | `debug_shape_custom_color` | `Color(0, 0, 0, 1)` |
| [bool](class_bool.md) | `enabled` | `true` |
| [bool](class_bool.md) | `exclude_parent` | `true` |
| [float](class_float.md) | `margin` | `0.0` |
| [int](class_int.md) | `max_results` | `32` |
| [Shape3D](class_shape3d.md) | `shape` | `—` |
| [Vector3](class_vector3.md) | `target_position` | `Vector3(0, -1, 0)` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_exception(node: CollisionObject3D)` |
| `void` | `add_exception_rid(rid: RID)` |
| `void` | `clear_exceptions()` |
| `void` | `force_shapecast_update()` |
| [float](class_float.md) | `get_closest_collision_safe_fraction() const` |
| [float](class_float.md) | `get_closest_collision_unsafe_fraction() const` |
| [Object](class_object.md) | `get_collider(index: int) const` |
| [RID](class_rid.md) | `get_collider_rid(index: int) const` |
| [int](class_int.md) | `get_collider_shape(index: int) const` |
| [int](class_int.md) | `get_collision_count() const` |
| [bool](class_bool.md) | `get_collision_mask_value(layer_number: int) const` |
| [Vector3](class_vector3.md) | `get_collision_normal(index: int) const` |
| [Vector3](class_vector3.md) | `get_collision_point(index: int) const` |
| [bool](class_bool.md) | `is_colliding() const` |
| `void` | `remove_exception(node: CollisionObject3D)` |
| `void` | `remove_exception_rid(rid: RID)` |
| `void` | `resource_changed(resource: Resource)` |
| `void` | `set_collision_mask_value(layer_number: int, value: bool)` |

## Property Descriptions

### `collide_with_areas` (`bool`)

If `true`, collisions with [Area3D](class_area3d.md)s will be reported.

### `collide_with_bodies` (`bool`)

If `true`, collisions with [PhysicsBody3D](class_physicsbody3d.md)s will be reported.

### `collision_mask` (`int`)

The shape's collision mask. Only objects in at least one collision layer enabled in the mask will be detected. See [Collision layers and masks](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/physics/physics_introduction.html#collision-layers-and-masks) in the documentation for more information.

### `collision_result` (`Array`)

Returns the complete collision information from the collision sweep. The data returned is the same as in the `PhysicsDirectSpaceState3D.get_rest_info` method.

### `debug_shape_custom_color` (`Color`)

The custom color to use to draw the shape in the editor and at run-time if **Visible Collision Shapes** is enabled in the **Debug** menu. This color will be highlighted at run-time if the [ShapeCast3D](class_shapecast3d.md) is colliding with something.
			If set to `Color(0.0, 0.0, 0.0)` (by default), the color set in `ProjectSettings.debug/shapes/collision/shape_color` is used.

### `enabled` (`bool`)

If `true`, collisions will be reported.

### `exclude_parent` (`bool`)

If `true`, the parent node will be excluded from collision detection.

### `margin` (`float`)

The collision margin for the shape. A larger margin helps detecting collisions more consistently, at the cost of precision.

### `max_results` (`int`)

The number of intersections can be limited with this parameter, to reduce the processing time.

### `shape` (`Shape3D`)

The shape to be used for collision queries.

### `target_position` (`Vector3`)

The shape's destination point, relative to this node's `Node3D.position`.

## Method Descriptions

### `add_exception(node: CollisionObject3D)`

Adds a collision exception so the shape does not report collisions with the specified node.

### `add_exception_rid(rid: RID)`

Adds a collision exception so the shape does not report collisions with the specified [RID](class_rid.md).

### `clear_exceptions()`

Removes all collision exceptions for this shape.

### `force_shapecast_update()`

Updates the collision information for the shape immediately, without waiting for the next `_physics_process` call. Use this method, for example, when the shape or its parent has changed state.
				**Note:** Setting `enabled` to `true` is not required for this to work.

### `get_closest_collision_safe_fraction() const`

Returns the fraction from this cast's origin to its `target_position` of how far the shape can move without triggering a collision, as a value between `0.0` and `1.0`.

### `get_closest_collision_unsafe_fraction() const`

Returns the fraction from this cast's origin to its `target_position` of how far the shape must move to trigger a collision, as a value between `0.0` and `1.0`.
				In ideal conditions this would be the same as `get_closest_collision_safe_fraction`, however shape casting is calculated in discrete steps, so the precise point of collision can occur between two calculated positions.

### `get_collider(index: int) const`

Returns the collided [Object](class_object.md) of one of the multiple collisions at `index`, or `null` if no object is intersecting the shape (i.e. `is_colliding` returns `false`).

### `get_collider_rid(index: int) const`

Returns the [RID](class_rid.md) of the collided object of one of the multiple collisions at `index`.

### `get_collider_shape(index: int) const`

Returns the shape ID of the colliding shape of one of the multiple collisions at `index`, or `0` if no object is intersecting the shape (i.e. `is_colliding` returns `false`).

### `get_collision_count() const`

The number of collisions detected at the point of impact. Use this to iterate over multiple collisions as provided by `get_collider`, `get_collider_shape`, `get_collision_point`, and `get_collision_normal` methods.

### `get_collision_mask_value(layer_number: int) const`

Returns whether or not the specified layer of the `collision_mask` is enabled, given a `layer_number` between 1 and 32.

### `get_collision_normal(index: int) const`

Returns the normal of one of the multiple collisions at `index` of the intersecting object.

### `get_collision_point(index: int) const`

Returns the collision point of one of the multiple collisions at `index` where the shape intersects the colliding object.
				**Note:** This point is in the **global** coordinate system.

### `is_colliding() const`

Returns whether any object is intersecting with the shape's vector (considering the vector length).

### `remove_exception(node: CollisionObject3D)`

Removes a collision exception so the shape does report collisions with the specified node.

### `remove_exception_rid(rid: RID)`

Removes a collision exception so the shape does report collisions with the specified [RID](class_rid.md).

### `resource_changed(resource: Resource)`

This method does nothing.

### `set_collision_mask_value(layer_number: int, value: bool)`

Based on `value`, enables or disables the specified layer in the `collision_mask`, given a `layer_number` between 1 and 32.

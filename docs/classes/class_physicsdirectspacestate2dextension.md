# PhysicsDirectSpaceState2DExtension

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PhysicsDirectSpaceState2D](class_physicsdirectspacestate2d.md)

**Provides virtual methods that can be overridden to create custom [PhysicsDirectSpaceState2D](class_physicsdirectspacestate2d.md) implementations.**

## Description

This class extends [PhysicsDirectSpaceState2D](class_physicsdirectspacestate2d.md) by providing additional virtual methods that can be overridden. When these methods are overridden, they will be called instead of the internal methods of the physics server.
		Intended for use with GDExtension to create custom implementations of [PhysicsDirectSpaceState2D](class_physicsdirectspacestate2d.md).

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `_cast_motion(shape_rid: RID, transform: Transform2D, motion: Vector2, margin: float, collision_mask: int, collide_with_bodies: bool, collide_with_areas: bool, r_closest_safe: float*, r_closest_unsafe: float*) virtual required` |
| [bool](class_bool.md) | `_collide_shape(shape_rid: RID, transform: Transform2D, motion: Vector2, margin: float, collision_mask: int, collide_with_bodies: bool, collide_with_areas: bool, r_results: void*, max_results: int, r_result_count: int32_t*) virtual required` |
| [int](class_int.md) | `_intersect_point(position: Vector2, canvas_instance_id: int, collision_mask: int, collide_with_bodies: bool, collide_with_areas: bool, r_results: PhysicsServer2DExtensionShapeResult*, max_results: int) virtual required` |
| [bool](class_bool.md) | `_intersect_ray(from: Vector2, to: Vector2, collision_mask: int, collide_with_bodies: bool, collide_with_areas: bool, hit_from_inside: bool, r_result: PhysicsServer2DExtensionRayResult*) virtual required` |
| [int](class_int.md) | `_intersect_shape(shape_rid: RID, transform: Transform2D, motion: Vector2, margin: float, collision_mask: int, collide_with_bodies: bool, collide_with_areas: bool, r_result: PhysicsServer2DExtensionShapeResult*, max_results: int) virtual required` |
| [bool](class_bool.md) | `_rest_info(shape_rid: RID, transform: Transform2D, motion: Vector2, margin: float, collision_mask: int, collide_with_bodies: bool, collide_with_areas: bool, r_rest_info: PhysicsServer2DExtensionShapeRestInfo*) virtual required` |
| [bool](class_bool.md) | `is_body_excluded_from_query(body: RID) const` |

## Method Descriptions

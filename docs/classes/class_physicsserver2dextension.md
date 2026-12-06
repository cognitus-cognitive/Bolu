# PhysicsServer2DExtension

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PhysicsServer2D](class_physicsserver2d.md)

**Provides virtual methods that can be overridden to create custom [PhysicsServer2D](class_physicsserver2d.md) implementations.**

## Description

This class extends [PhysicsServer2D](class_physicsserver2d.md) by providing additional virtual methods that can be overridden. When these methods are overridden, they will be called instead of the internal methods of the physics server.
		Intended for use with GDExtension to create custom implementations of [PhysicsServer2D](class_physicsserver2d.md).

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_area_add_shape(area: RID, shape: RID, transform: Transform2D, disabled: bool) virtual required` |
| `void` | `_area_attach_canvas_instance_id(area: RID, id: int) virtual required` |
| `void` | `_area_attach_object_instance_id(area: RID, id: int) virtual required` |
| `void` | `_area_clear_shapes(area: RID) virtual required` |
| [RID](class_rid.md) | `_area_create() virtual required` |
| [int](class_int.md) | `_area_get_canvas_instance_id(area: RID) virtual required const` |
| [int](class_int.md) | `_area_get_collision_layer(area: RID) virtual required const` |
| [int](class_int.md) | `_area_get_collision_mask(area: RID) virtual required const` |
| [int](class_int.md) | `_area_get_object_instance_id(area: RID) virtual required const` |
| [Variant](class_variant.md) | `_area_get_param(area: RID, param: int) virtual required const` |
| [RID](class_rid.md) | `_area_get_shape(area: RID, shape_idx: int) virtual required const` |
| [int](class_int.md) | `_area_get_shape_count(area: RID) virtual required const` |
| [Transform2D](class_transform2d.md) | `_area_get_shape_transform(area: RID, shape_idx: int) virtual required const` |
| [RID](class_rid.md) | `_area_get_space(area: RID) virtual required const` |
| [Transform2D](class_transform2d.md) | `_area_get_transform(area: RID) virtual required const` |
| `void` | `_area_remove_shape(area: RID, shape_idx: int) virtual required` |
| `void` | `_area_set_area_monitor_callback(area: RID, callback: Callable) virtual required` |
| `void` | `_area_set_collision_layer(area: RID, layer: int) virtual required` |
| `void` | `_area_set_collision_mask(area: RID, mask: int) virtual required` |
| `void` | `_area_set_monitor_callback(area: RID, callback: Callable) virtual required` |
| `void` | `_area_set_monitorable(area: RID, monitorable: bool) virtual required` |
| `void` | `_area_set_param(area: RID, param: int, value: Variant) virtual required` |
| `void` | `_area_set_pickable(area: RID, pickable: bool) virtual required` |
| `void` | `_area_set_shape(area: RID, shape_idx: int, shape: RID) virtual required` |
| `void` | `_area_set_shape_disabled(area: RID, shape_idx: int, disabled: bool) virtual required` |
| `void` | `_area_set_shape_transform(area: RID, shape_idx: int, transform: Transform2D) virtual required` |
| `void` | `_area_set_space(area: RID, space: RID) virtual required` |
| `void` | `_area_set_transform(area: RID, transform: Transform2D) virtual required` |
| `void` | `_body_add_collision_exception(body: RID, excepted_body: RID) virtual required` |
| `void` | `_body_add_constant_central_force(body: RID, force: Vector2) virtual required` |
| `void` | `_body_add_constant_force(body: RID, force: Vector2, position: Vector2) virtual required` |
| `void` | `_body_add_constant_torque(body: RID, torque: float) virtual required` |
| `void` | `_body_add_shape(body: RID, shape: RID, transform: Transform2D, disabled: bool) virtual required` |
| `void` | `_body_apply_central_force(body: RID, force: Vector2) virtual required` |
| `void` | `_body_apply_central_impulse(body: RID, impulse: Vector2) virtual required` |
| `void` | `_body_apply_force(body: RID, force: Vector2, position: Vector2) virtual required` |
| `void` | `_body_apply_impulse(body: RID, impulse: Vector2, position: Vector2) virtual required` |
| `void` | `_body_apply_torque(body: RID, torque: float) virtual required` |
| `void` | `_body_apply_torque_impulse(body: RID, impulse: float) virtual required` |
| `void` | `_body_attach_canvas_instance_id(body: RID, id: int) virtual required` |
| `void` | `_body_attach_object_instance_id(body: RID, id: int) virtual required` |
| `void` | `_body_clear_shapes(body: RID) virtual required` |
| [bool](class_bool.md) | `_body_collide_shape(body: RID, body_shape: int, shape: RID, shape_xform: Transform2D, motion: Vector2, r_results: void*, result_max: int, r_result_count: int32_t*) virtual required` |
| [RID](class_rid.md) | `_body_create() virtual required` |
| [int](class_int.md) | `_body_get_canvas_instance_id(body: RID) virtual required const` |
| `RID[]` | `_body_get_collision_exceptions(body: RID) virtual required const` |
| [int](class_int.md) | `_body_get_collision_layer(body: RID) virtual required const` |
| [int](class_int.md) | `_body_get_collision_mask(body: RID) virtual required const` |
| [float](class_float.md) | `_body_get_collision_priority(body: RID) virtual required const` |
| [Vector2](class_vector2.md) | `_body_get_constant_force(body: RID) virtual required const` |
| [float](class_float.md) | `_body_get_constant_torque(body: RID) virtual required const` |
| [float](class_float.md) | `_body_get_contacts_reported_depth_threshold(body: RID) virtual required const` |
| [int](class_int.md) | `_body_get_continuous_collision_detection_mode(body: RID) virtual required const` |
| [PhysicsDirectBodyState2D](class_physicsdirectbodystate2d.md) | `_body_get_direct_state(body: RID) virtual required` |
| [int](class_int.md) | `_body_get_max_contacts_reported(body: RID) virtual required const` |
| [int](class_int.md) | `_body_get_mode(body: RID) virtual required const` |
| [int](class_int.md) | `_body_get_object_instance_id(body: RID) virtual required const` |
| [Variant](class_variant.md) | `_body_get_param(body: RID, param: int) virtual required const` |
| [RID](class_rid.md) | `_body_get_shape(body: RID, shape_idx: int) virtual required const` |
| [int](class_int.md) | `_body_get_shape_count(body: RID) virtual required const` |
| [Transform2D](class_transform2d.md) | `_body_get_shape_transform(body: RID, shape_idx: int) virtual required const` |
| [RID](class_rid.md) | `_body_get_space(body: RID) virtual required const` |
| [Variant](class_variant.md) | `_body_get_state(body: RID, state: int) virtual required const` |
| [bool](class_bool.md) | `_body_is_omitting_force_integration(body: RID) virtual required const` |
| `void` | `_body_remove_collision_exception(body: RID, excepted_body: RID) virtual required` |
| `void` | `_body_remove_shape(body: RID, shape_idx: int) virtual required` |
| `void` | `_body_reset_mass_properties(body: RID) virtual required` |
| `void` | `_body_set_axis_velocity(body: RID, axis_velocity: Vector2) virtual required` |
| `void` | `_body_set_collision_layer(body: RID, layer: int) virtual required` |
| `void` | `_body_set_collision_mask(body: RID, mask: int) virtual required` |
| `void` | `_body_set_collision_priority(body: RID, priority: float) virtual required` |
| `void` | `_body_set_constant_force(body: RID, force: Vector2) virtual required` |
| `void` | `_body_set_constant_torque(body: RID, torque: float) virtual required` |
| `void` | `_body_set_contacts_reported_depth_threshold(body: RID, threshold: float) virtual required` |
| `void` | `_body_set_continuous_collision_detection_mode(body: RID, mode: int) virtual required` |
| `void` | `_body_set_force_integration_callback(body: RID, callable: Callable, userdata: Variant) virtual required` |
| `void` | `_body_set_max_contacts_reported(body: RID, amount: int) virtual required` |
| `void` | `_body_set_mode(body: RID, mode: int) virtual required` |
| `void` | `_body_set_omit_force_integration(body: RID, enable: bool) virtual required` |
| `void` | `_body_set_param(body: RID, param: int, value: Variant) virtual required` |
| `void` | `_body_set_pickable(body: RID, pickable: bool) virtual required` |
| `void` | `_body_set_shape(body: RID, shape_idx: int, shape: RID) virtual required` |
| `void` | `_body_set_shape_as_one_way_collision(body: RID, shape_idx: int, enable: bool, margin: float, direction: Vector2) virtual required` |
| `void` | `_body_set_shape_disabled(body: RID, shape_idx: int, disabled: bool) virtual required` |
| `void` | `_body_set_shape_transform(body: RID, shape_idx: int, transform: Transform2D) virtual required` |
| `void` | `_body_set_space(body: RID, space: RID) virtual required` |
| `void` | `_body_set_state(body: RID, state: int, value: Variant) virtual required` |
| `void` | `_body_set_state_sync_callback(body: RID, callable: Callable) virtual required` |
| [bool](class_bool.md) | `_body_test_motion(body: RID, from: Transform2D, motion: Vector2, margin: float, collide_separation_ray: bool, recovery_as_collision: bool, r_result: PhysicsServer2DExtensionMotionResult*) virtual required const` |
| [RID](class_rid.md) | `_capsule_shape_create() virtual required` |
| [RID](class_rid.md) | `_circle_shape_create() virtual required` |
| [RID](class_rid.md) | `_concave_polygon_shape_create() virtual required` |
| [RID](class_rid.md) | `_convex_polygon_shape_create() virtual required` |
| [float](class_float.md) | `_damped_spring_joint_get_param(joint: RID, param: int) virtual required const` |
| `void` | `_damped_spring_joint_set_param(joint: RID, param: int, value: float) virtual required` |
| `void` | `_end_sync() virtual required` |
| `void` | `_finish() virtual required` |
| `void` | `_flush_queries() virtual required` |
| `void` | `_free_rid(rid: RID) virtual required` |
| [int](class_int.md) | `_get_process_info(process_info: int) virtual required` |
| `void` | `_init() virtual required` |
| [bool](class_bool.md) | `_is_flushing_queries() virtual required const` |
| `void` | `_joint_clear(joint: RID) virtual required` |
| [RID](class_rid.md) | `_joint_create() virtual required` |
| `void` | `_joint_disable_collisions_between_bodies(joint: RID, disable: bool) virtual required` |
| [float](class_float.md) | `_joint_get_param(joint: RID, param: int) virtual required const` |
| [int](class_int.md) | `_joint_get_type(joint: RID) virtual required const` |
| [bool](class_bool.md) | `_joint_is_disabled_collisions_between_bodies(joint: RID) virtual required const` |
| `void` | `_joint_make_damped_spring(joint: RID, anchor_a: Vector2, anchor_b: Vector2, body_a: RID, body_b: RID) virtual required` |
| `void` | `_joint_make_groove(joint: RID, a_groove1: Vector2, a_groove2: Vector2, b_anchor: Vector2, body_a: RID, body_b: RID) virtual required` |
| `void` | `_joint_make_pin(joint: RID, anchor: Vector2, body_a: RID, body_b: RID) virtual required` |
| `void` | `_joint_set_param(joint: RID, param: int, value: float) virtual required` |
| [bool](class_bool.md) | `_pin_joint_get_flag(joint: RID, flag: int) virtual required const` |
| [float](class_float.md) | `_pin_joint_get_param(joint: RID, param: int) virtual required const` |
| `void` | `_pin_joint_set_flag(joint: RID, flag: int, enabled: bool) virtual required` |
| `void` | `_pin_joint_set_param(joint: RID, param: int, value: float) virtual required` |
| [RID](class_rid.md) | `_rectangle_shape_create() virtual required` |
| [RID](class_rid.md) | `_segment_shape_create() virtual required` |
| [RID](class_rid.md) | `_separation_ray_shape_create() virtual required` |
| `void` | `_set_active(active: bool) virtual required` |
| [bool](class_bool.md) | `_shape_collide(shape_A: RID, xform_A: Transform2D, motion_A: Vector2, shape_B: RID, xform_B: Transform2D, motion_B: Vector2, r_results: void*, result_max: int, r_result_count: int32_t*) virtual required` |
| [float](class_float.md) | `_shape_get_custom_solver_bias(shape: RID) virtual required const` |
| [Variant](class_variant.md) | `_shape_get_data(shape: RID) virtual required const` |
| [int](class_int.md) | `_shape_get_type(shape: RID) virtual required const` |
| `void` | `_shape_set_custom_solver_bias(shape: RID, bias: float) virtual required` |
| `void` | `_shape_set_data(shape: RID, data: Variant) virtual required` |
| [RID](class_rid.md) | `_space_create() virtual required` |
| [int](class_int.md) | `_space_get_contact_count(space: RID) virtual required const` |
| [PackedVector2Array](class_packedvector2array.md) | `_space_get_contacts(space: RID) virtual required const` |
| [PhysicsDirectSpaceState2D](class_physicsdirectspacestate2d.md) | `_space_get_direct_state(space: RID) virtual required` |
| [float](class_float.md) | `_space_get_param(space: RID, param: int) virtual required const` |
| [bool](class_bool.md) | `_space_is_active(space: RID) virtual required const` |
| `void` | `_space_set_active(space: RID, active: bool) virtual required` |
| `void` | `_space_set_debug_contacts(space: RID, max_contacts: int) virtual required` |
| `void` | `_space_set_param(space: RID, param: int, value: float) virtual required` |
| `void` | `_step(step: float) virtual required` |
| `void` | `_sync() virtual required` |
| [RID](class_rid.md) | `_world_boundary_shape_create() virtual required` |
| [bool](class_bool.md) | `body_test_motion_is_excluding_body(body: RID) const` |
| [bool](class_bool.md) | `body_test_motion_is_excluding_object(object: int) const` |

## Method Descriptions

### `_area_add_shape(area: RID, shape: RID, transform: Transform2D, disabled: bool) virtual required`

Overridable version of `PhysicsServer2D.area_add_shape`.

### `_area_attach_canvas_instance_id(area: RID, id: int) virtual required`

Overridable version of `PhysicsServer2D.area_attach_canvas_instance_id`.

### `_area_attach_object_instance_id(area: RID, id: int) virtual required`

Overridable version of `PhysicsServer2D.area_attach_object_instance_id`.

### `_area_clear_shapes(area: RID) virtual required`

Overridable version of `PhysicsServer2D.area_clear_shapes`.

### `_area_create() virtual required`

Overridable version of `PhysicsServer2D.area_create`.

### `_area_get_canvas_instance_id(area: RID) virtual required const`

Overridable version of `PhysicsServer2D.area_get_canvas_instance_id`.

### `_area_get_collision_layer(area: RID) virtual required const`

Overridable version of `PhysicsServer2D.area_get_collision_layer`.

### `_area_get_collision_mask(area: RID) virtual required const`

Overridable version of `PhysicsServer2D.area_get_collision_mask`.

### `_area_get_object_instance_id(area: RID) virtual required const`

Overridable version of `PhysicsServer2D.area_get_object_instance_id`.

### `_area_get_param(area: RID, param: int) virtual required const`

Overridable version of `PhysicsServer2D.area_get_param`.

### `_area_get_shape(area: RID, shape_idx: int) virtual required const`

Overridable version of `PhysicsServer2D.area_get_shape`.

### `_area_get_shape_count(area: RID) virtual required const`

Overridable version of `PhysicsServer2D.area_get_shape_count`.

### `_area_get_shape_transform(area: RID, shape_idx: int) virtual required const`

Overridable version of `PhysicsServer2D.area_get_shape_transform`.

### `_area_get_space(area: RID) virtual required const`

Overridable version of `PhysicsServer2D.area_get_space`.

### `_area_get_transform(area: RID) virtual required const`

Overridable version of `PhysicsServer2D.area_get_transform`.

### `_area_remove_shape(area: RID, shape_idx: int) virtual required`

Overridable version of `PhysicsServer2D.area_remove_shape`.

### `_area_set_area_monitor_callback(area: RID, callback: Callable) virtual required`

Overridable version of `PhysicsServer2D.area_set_area_monitor_callback`.

### `_area_set_collision_layer(area: RID, layer: int) virtual required`

Overridable version of `PhysicsServer2D.area_set_collision_layer`.

### `_area_set_collision_mask(area: RID, mask: int) virtual required`

Overridable version of `PhysicsServer2D.area_set_collision_mask`.

### `_area_set_monitor_callback(area: RID, callback: Callable) virtual required`

Overridable version of `PhysicsServer2D.area_set_monitor_callback`.

### `_area_set_monitorable(area: RID, monitorable: bool) virtual required`

Overridable version of `PhysicsServer2D.area_set_monitorable`.

### `_area_set_param(area: RID, param: int, value: Variant) virtual required`

Overridable version of `PhysicsServer2D.area_set_param`.

### `_area_set_pickable(area: RID, pickable: bool) virtual required`

If set to `true`, allows the area with the given [RID](class_rid.md) to detect mouse inputs when the mouse cursor is hovering on it.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `area_set_pickable` method. Corresponds to `CollisionObject2D.input_pickable`.

### `_area_set_shape(area: RID, shape_idx: int, shape: RID) virtual required`

Overridable version of `PhysicsServer2D.area_set_shape`.

### `_area_set_shape_disabled(area: RID, shape_idx: int, disabled: bool) virtual required`

Overridable version of `PhysicsServer2D.area_set_shape_disabled`.

### `_area_set_shape_transform(area: RID, shape_idx: int, transform: Transform2D) virtual required`

Overridable version of `PhysicsServer2D.area_set_shape_transform`.

### `_area_set_space(area: RID, space: RID) virtual required`

Overridable version of `PhysicsServer2D.area_set_space`.

### `_area_set_transform(area: RID, transform: Transform2D) virtual required`

Overridable version of `PhysicsServer2D.area_set_transform`.

### `_body_add_collision_exception(body: RID, excepted_body: RID) virtual required`

Overridable version of `PhysicsServer2D.body_add_collision_exception`.

### `_body_add_constant_central_force(body: RID, force: Vector2) virtual required`

Overridable version of `PhysicsServer2D.body_add_constant_central_force`.

### `_body_add_constant_force(body: RID, force: Vector2, position: Vector2) virtual required`

Overridable version of `PhysicsServer2D.body_add_constant_force`.

### `_body_add_constant_torque(body: RID, torque: float) virtual required`

Overridable version of `PhysicsServer2D.body_add_constant_torque`.

### `_body_add_shape(body: RID, shape: RID, transform: Transform2D, disabled: bool) virtual required`

Overridable version of `PhysicsServer2D.body_add_shape`.

### `_body_apply_central_force(body: RID, force: Vector2) virtual required`

Overridable version of `PhysicsServer2D.body_apply_central_force`.

### `_body_apply_central_impulse(body: RID, impulse: Vector2) virtual required`

Overridable version of `PhysicsServer2D.body_apply_central_impulse`.

### `_body_apply_force(body: RID, force: Vector2, position: Vector2) virtual required`

Overridable version of `PhysicsServer2D.body_apply_force`.

### `_body_apply_impulse(body: RID, impulse: Vector2, position: Vector2) virtual required`

Overridable version of `PhysicsServer2D.body_apply_impulse`.

### `_body_apply_torque(body: RID, torque: float) virtual required`

Overridable version of `PhysicsServer2D.body_apply_torque`.

### `_body_apply_torque_impulse(body: RID, impulse: float) virtual required`

Overridable version of `PhysicsServer2D.body_apply_torque_impulse`.

### `_body_attach_canvas_instance_id(body: RID, id: int) virtual required`

Overridable version of `PhysicsServer2D.body_attach_canvas_instance_id`.

### `_body_attach_object_instance_id(body: RID, id: int) virtual required`

Overridable version of `PhysicsServer2D.body_attach_object_instance_id`.

### `_body_clear_shapes(body: RID) virtual required`

Overridable version of `PhysicsServer2D.body_clear_shapes`.

### `_body_collide_shape(body: RID, body_shape: int, shape: RID, shape_xform: Transform2D, motion: Vector2, r_results: void*, result_max: int, r_result_count: int32_t*) virtual required`

Given a `body`, a `shape`, and their respective parameters, this method should return `true` if a collision between the two would occur, with additional details passed in `r_results`.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `shape_collide` method. Corresponds to `PhysicsDirectSpaceState2D.collide_shape`.

### `_body_create() virtual required`

Overridable version of `PhysicsServer2D.body_create`.

### `_body_get_canvas_instance_id(body: RID) virtual required const`

Overridable version of `PhysicsServer2D.body_get_canvas_instance_id`.

### `_body_get_collision_exceptions(body: RID) virtual required const`

Returns the [RID](class_rid.md)s of all bodies added as collision exceptions for the given `body`. See also `_body_add_collision_exception` and `_body_remove_collision_exception`.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `body_get_collision_exceptions` method. Corresponds to `PhysicsBody2D.get_collision_exceptions`.

### `_body_get_collision_layer(body: RID) virtual required const`

Overridable version of `PhysicsServer2D.body_get_collision_layer`.

### `_body_get_collision_mask(body: RID) virtual required const`

Overridable version of `PhysicsServer2D.body_get_collision_mask`.

### `_body_get_collision_priority(body: RID) virtual required const`

Overridable version of `PhysicsServer2D.body_get_collision_priority`.

### `_body_get_constant_force(body: RID) virtual required const`

Overridable version of `PhysicsServer2D.body_get_constant_force`.

### `_body_get_constant_torque(body: RID) virtual required const`

Overridable version of `PhysicsServer2D.body_get_constant_torque`.

### `_body_get_contacts_reported_depth_threshold(body: RID) virtual required const`

Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `body_get_contacts_reported_depth_threshold` method.
				**Note:** This method is currently unused by Bolu's default physics implementation.

### `_body_get_continuous_collision_detection_mode(body: RID) virtual required const`

Overridable version of `PhysicsServer2D.body_get_continuous_collision_detection_mode`.

### `_body_get_direct_state(body: RID) virtual required`

Overridable version of `PhysicsServer2D.body_get_direct_state`.

### `_body_get_max_contacts_reported(body: RID) virtual required const`

Overridable version of `PhysicsServer2D.body_get_max_contacts_reported`.

### `_body_get_mode(body: RID) virtual required const`

Overridable version of `PhysicsServer2D.body_get_mode`.

### `_body_get_object_instance_id(body: RID) virtual required const`

Overridable version of `PhysicsServer2D.body_get_object_instance_id`.

### `_body_get_param(body: RID, param: int) virtual required const`

Overridable version of `PhysicsServer2D.body_get_param`.

### `_body_get_shape(body: RID, shape_idx: int) virtual required const`

Overridable version of `PhysicsServer2D.body_get_shape`.

### `_body_get_shape_count(body: RID) virtual required const`

Overridable version of `PhysicsServer2D.body_get_shape_count`.

### `_body_get_shape_transform(body: RID, shape_idx: int) virtual required const`

Overridable version of `PhysicsServer2D.body_get_shape_transform`.

### `_body_get_space(body: RID) virtual required const`

Overridable version of `PhysicsServer2D.body_get_space`.

### `_body_get_state(body: RID, state: int) virtual required const`

Overridable version of `PhysicsServer2D.body_get_state`.

### `_body_is_omitting_force_integration(body: RID) virtual required const`

Overridable version of `PhysicsServer2D.body_is_omitting_force_integration`.

### `_body_remove_collision_exception(body: RID, excepted_body: RID) virtual required`

Overridable version of `PhysicsServer2D.body_remove_collision_exception`.

### `_body_remove_shape(body: RID, shape_idx: int) virtual required`

Overridable version of `PhysicsServer2D.body_remove_shape`.

### `_body_reset_mass_properties(body: RID) virtual required`

Overridable version of `PhysicsServer2D.body_reset_mass_properties`.

### `_body_set_axis_velocity(body: RID, axis_velocity: Vector2) virtual required`

Overridable version of `PhysicsServer2D.body_set_axis_velocity`.

### `_body_set_collision_layer(body: RID, layer: int) virtual required`

Overridable version of `PhysicsServer2D.body_set_collision_layer`.

### `_body_set_collision_mask(body: RID, mask: int) virtual required`

Overridable version of `PhysicsServer2D.body_set_collision_mask`.

### `_body_set_collision_priority(body: RID, priority: float) virtual required`

Overridable version of `PhysicsServer2D.body_set_collision_priority`.

### `_body_set_constant_force(body: RID, force: Vector2) virtual required`

Overridable version of `PhysicsServer2D.body_set_constant_force`.

### `_body_set_constant_torque(body: RID, torque: float) virtual required`

Overridable version of `PhysicsServer2D.body_set_constant_torque`.

### `_body_set_contacts_reported_depth_threshold(body: RID, threshold: float) virtual required`

Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `body_set_contacts_reported_depth_threshold` method.
				**Note:** This method is currently unused by Bolu's default physics implementation.

### `_body_set_continuous_collision_detection_mode(body: RID, mode: int) virtual required`

Overridable version of `PhysicsServer2D.body_set_continuous_collision_detection_mode`.

### `_body_set_force_integration_callback(body: RID, callable: Callable, userdata: Variant) virtual required`

Overridable version of `PhysicsServer2D.body_set_force_integration_callback`.

### `_body_set_max_contacts_reported(body: RID, amount: int) virtual required`

Overridable version of `PhysicsServer2D.body_set_max_contacts_reported`.

### `_body_set_mode(body: RID, mode: int) virtual required`

Overridable version of `PhysicsServer2D.body_set_mode`.

### `_body_set_omit_force_integration(body: RID, enable: bool) virtual required`

Overridable version of `PhysicsServer2D.body_set_omit_force_integration`.

### `_body_set_param(body: RID, param: int, value: Variant) virtual required`

Overridable version of `PhysicsServer2D.body_set_param`.

### `_body_set_pickable(body: RID, pickable: bool) virtual required`

If set to `true`, allows the body with the given [RID](class_rid.md) to detect mouse inputs when the mouse cursor is hovering on it.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `body_set_pickable` method. Corresponds to `CollisionObject2D.input_pickable`.

### `_body_set_shape(body: RID, shape_idx: int, shape: RID) virtual required`

Overridable version of `PhysicsServer2D.body_set_shape`.

### `_body_set_shape_as_one_way_collision(body: RID, shape_idx: int, enable: bool, margin: float, direction: Vector2) virtual required`

Overridable version of `PhysicsServer2D.body_set_shape_as_one_way_collision`.

### `_body_set_shape_disabled(body: RID, shape_idx: int, disabled: bool) virtual required`

Overridable version of `PhysicsServer2D.body_set_shape_disabled`.

### `_body_set_shape_transform(body: RID, shape_idx: int, transform: Transform2D) virtual required`

Overridable version of `PhysicsServer2D.body_set_shape_transform`.

### `_body_set_space(body: RID, space: RID) virtual required`

Overridable version of `PhysicsServer2D.body_set_space`.

### `_body_set_state(body: RID, state: int, value: Variant) virtual required`

Overridable version of `PhysicsServer2D.body_set_state`.

### `_body_set_state_sync_callback(body: RID, callable: Callable) virtual required`

Assigns the `body` to call the given `callable` during the synchronization phase of the loop, before `_step` is called. See also `_sync`.
				Overridable version of `PhysicsServer2D.body_set_state_sync_callback`.

### `_body_test_motion(body: RID, from: Transform2D, motion: Vector2, margin: float, collide_separation_ray: bool, recovery_as_collision: bool, r_result: PhysicsServer2DExtensionMotionResult*) virtual required const`

Overridable version of `PhysicsServer2D.body_test_motion`. Unlike the exposed implementation, this method does not receive all of the arguments inside a [PhysicsTestMotionParameters2D](class_physicstestmotionparameters2d.md).

### `_capsule_shape_create() virtual required`

Overridable version of `PhysicsServer2D.capsule_shape_create`.

### `_circle_shape_create() virtual required`

Overridable version of `PhysicsServer2D.circle_shape_create`.

### `_concave_polygon_shape_create() virtual required`

Overridable version of `PhysicsServer2D.concave_polygon_shape_create`.

### `_convex_polygon_shape_create() virtual required`

Overridable version of `PhysicsServer2D.convex_polygon_shape_create`.

### `_damped_spring_joint_get_param(joint: RID, param: int) virtual required const`

Overridable version of `PhysicsServer2D.damped_spring_joint_get_param`.

### `_damped_spring_joint_set_param(joint: RID, param: int, value: float) virtual required`

Overridable version of `PhysicsServer2D.damped_spring_joint_set_param`.

### `_end_sync() virtual required`

Called to indicate that the physics server has stopped synchronizing. It is in the loop's iteration/physics phase, and can access physics objects even if running on a separate thread. See also `_sync`.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `end_sync` method.

### `_finish() virtual required`

Called when the main loop finalizes to shut down the physics server. See also `MainLoop._finalize` and `_init`.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `finish` method.

### `_flush_queries() virtual required`

Called every physics step before `_step` to process all remaining queries.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `flush_queries` method.

### `_free_rid(rid: RID) virtual required`

Overridable version of `PhysicsServer2D.free_rid`.

### `_get_process_info(process_info: int) virtual required`

Overridable version of `PhysicsServer2D.get_process_info`.

### `_init() virtual required`

Called when the main loop is initialized and creates a new instance of this physics server. See also `MainLoop._initialize` and `_finish`.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `init` method.

### `_is_flushing_queries() virtual required const`

Overridable method that should return `true` when the physics server is processing queries. See also `_flush_queries`.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `is_flushing_queries` method.

### `_joint_clear(joint: RID) virtual required`

Overridable version of `PhysicsServer2D.joint_clear`.

### `_joint_create() virtual required`

Overridable version of `PhysicsServer2D.joint_create`.

### `_joint_disable_collisions_between_bodies(joint: RID, disable: bool) virtual required`

Overridable version of `PhysicsServer2D.joint_disable_collisions_between_bodies`.

### `_joint_get_param(joint: RID, param: int) virtual required const`

Overridable version of `PhysicsServer2D.joint_get_param`.

### `_joint_get_type(joint: RID) virtual required const`

Overridable version of `PhysicsServer2D.joint_get_type`.

### `_joint_is_disabled_collisions_between_bodies(joint: RID) virtual required const`

Overridable version of `PhysicsServer2D.joint_is_disabled_collisions_between_bodies`.

### `_joint_make_damped_spring(joint: RID, anchor_a: Vector2, anchor_b: Vector2, body_a: RID, body_b: RID) virtual required`

Overridable version of `PhysicsServer2D.joint_make_damped_spring`.

### `_joint_make_groove(joint: RID, a_groove1: Vector2, a_groove2: Vector2, b_anchor: Vector2, body_a: RID, body_b: RID) virtual required`

Overridable version of `PhysicsServer2D.joint_make_groove`.

### `_joint_make_pin(joint: RID, anchor: Vector2, body_a: RID, body_b: RID) virtual required`

Overridable version of `PhysicsServer2D.joint_make_pin`.

### `_joint_set_param(joint: RID, param: int, value: float) virtual required`

Overridable version of `PhysicsServer2D.joint_set_param`.

### `_pin_joint_get_flag(joint: RID, flag: int) virtual required const`

Overridable version of `PhysicsServer2D.pin_joint_get_flag`.

### `_pin_joint_get_param(joint: RID, param: int) virtual required const`

Overridable version of `PhysicsServer2D.pin_joint_get_param`.

### `_pin_joint_set_flag(joint: RID, flag: int, enabled: bool) virtual required`

Overridable version of `PhysicsServer2D.pin_joint_set_flag`.

### `_pin_joint_set_param(joint: RID, param: int, value: float) virtual required`

Overridable version of `PhysicsServer2D.pin_joint_set_param`.

### `_rectangle_shape_create() virtual required`

Overridable version of `PhysicsServer2D.rectangle_shape_create`.

### `_segment_shape_create() virtual required`

Overridable version of `PhysicsServer2D.segment_shape_create`.

### `_separation_ray_shape_create() virtual required`

Overridable version of `PhysicsServer2D.separation_ray_shape_create`.

### `_set_active(active: bool) virtual required`

Overridable version of `PhysicsServer2D.set_active`.

### `_shape_collide(shape_A: RID, xform_A: Transform2D, motion_A: Vector2, shape_B: RID, xform_B: Transform2D, motion_B: Vector2, r_results: void*, result_max: int, r_result_count: int32_t*) virtual required`

Given two shapes and their parameters, should return `true` if a collision between the two would occur, with additional details passed in `r_results`.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `shape_collide` method. Corresponds to `PhysicsDirectSpaceState2D.collide_shape`.

### `_shape_get_custom_solver_bias(shape: RID) virtual required const`

Should return the custom solver bias of the given `shape`, which defines how much bodies are forced to separate on contact when this shape is involved.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `shape_get_custom_solver_bias` method. Corresponds to `Shape2D.custom_solver_bias`.

### `_shape_get_data(shape: RID) virtual required const`

Overridable version of `PhysicsServer2D.shape_get_data`.

### `_shape_get_type(shape: RID) virtual required const`

Overridable version of `PhysicsServer2D.shape_get_type`.

### `_shape_set_custom_solver_bias(shape: RID, bias: float) virtual required`

Should set the custom solver bias for the given `shape`. It defines how much bodies are forced to separate on contact.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `shape_get_custom_solver_bias` method. Corresponds to `Shape2D.custom_solver_bias`.

### `_shape_set_data(shape: RID, data: Variant) virtual required`

Overridable version of `PhysicsServer2D.shape_set_data`.

### `_space_create() virtual required`

Overridable version of `PhysicsServer2D.space_create`.

### `_space_get_contact_count(space: RID) virtual required const`

Should return how many contacts have occurred during the last physics step in the given `space`. See also `_space_get_contacts` and `_space_set_debug_contacts`.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `space_get_contact_count` method.

### `_space_get_contacts(space: RID) virtual required const`

Should return the positions of all contacts that have occurred during the last physics step in the given `space`. See also `_space_get_contact_count` and `_space_set_debug_contacts`.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `space_get_contacts` method.

### `_space_get_direct_state(space: RID) virtual required`

Overridable version of `PhysicsServer2D.space_get_direct_state`.

### `_space_get_param(space: RID, param: int) virtual required const`

Overridable version of `PhysicsServer2D.space_get_param`.

### `_space_is_active(space: RID) virtual required const`

Overridable version of `PhysicsServer2D.space_is_active`.

### `_space_set_active(space: RID, active: bool) virtual required`

Overridable version of `PhysicsServer2D.space_set_active`.

### `_space_set_debug_contacts(space: RID, max_contacts: int) virtual required`

Used internally to allow the given `space` to store contact points, up to `max_contacts`. This is automatically set for the main [World2D](class_world2d.md)'s space when `SceneTree.debug_collisions_hint` is `true`, or by checking "Visible Collision Shapes" in the editor. Only works in debug builds.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `space_set_debug_contacts` method.

### `_space_set_param(space: RID, param: int, value: float) virtual required`

Overridable version of `PhysicsServer2D.space_set_param`.

### `_step(step: float) virtual required`

Called every physics step to process the physics simulation. `step` is the time elapsed since the last physics step, in seconds. It is usually the same as the value returned by `Node.get_physics_process_delta_time`.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal [code skip-lint]step[/code] method.

### `_sync() virtual required`

Called to indicate that the physics server is synchronizing and cannot access physics states if running on a separate thread. See also `_end_sync`.
				Overridable version of [PhysicsServer2D](class_physicsserver2d.md)'s internal `sync` method.

### `_world_boundary_shape_create() virtual required`

Overridable version of `PhysicsServer2D.world_boundary_shape_create`.

### `body_test_motion_is_excluding_body(body: RID) const`

Returns `true` if the body with the given [RID](class_rid.md) is being excluded from `_body_test_motion`. See also `Object.get_instance_id`.

### `body_test_motion_is_excluding_object(object: int) const`

Returns `true` if the object with the given instance ID is being excluded from `_body_test_motion`. See also `Object.get_instance_id`.

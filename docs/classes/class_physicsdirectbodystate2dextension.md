# PhysicsDirectBodyState2DExtension

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PhysicsDirectBodyState2D](class_physicsdirectbodystate2d.md)

**Provides virtual methods that can be overridden to create custom [PhysicsDirectBodyState2D](class_physicsdirectbodystate2d.md) implementations.**

## Description

This class extends [PhysicsDirectBodyState2D](class_physicsdirectbodystate2d.md) by providing additional virtual methods that can be overridden. When these methods are overridden, they will be called instead of the internal methods of the physics server.
		Intended for use with GDExtension to create custom implementations of [PhysicsDirectBodyState2D](class_physicsdirectbodystate2d.md).

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_add_constant_central_force(force: Vector2) virtual required` |
| `void` | `_add_constant_force(force: Vector2, position: Vector2) virtual required` |
| `void` | `_add_constant_torque(torque: float) virtual required` |
| `void` | `_apply_central_force(force: Vector2) virtual required` |
| `void` | `_apply_central_impulse(impulse: Vector2) virtual required` |
| `void` | `_apply_force(force: Vector2, position: Vector2) virtual required` |
| `void` | `_apply_impulse(impulse: Vector2, position: Vector2) virtual required` |
| `void` | `_apply_torque(torque: float) virtual required` |
| `void` | `_apply_torque_impulse(impulse: float) virtual required` |
| [float](class_float.md) | `_get_angular_velocity() virtual required const` |
| [Vector2](class_vector2.md) | `_get_center_of_mass() virtual required const` |
| [Vector2](class_vector2.md) | `_get_center_of_mass_local() virtual required const` |
| [int](class_int.md) | `_get_collision_layer() virtual required const` |
| [int](class_int.md) | `_get_collision_mask() virtual required const` |
| [Vector2](class_vector2.md) | `_get_constant_force() virtual required const` |
| [float](class_float.md) | `_get_constant_torque() virtual required const` |
| [RID](class_rid.md) | `_get_contact_collider(contact_idx: int) virtual required const` |
| [int](class_int.md) | `_get_contact_collider_id(contact_idx: int) virtual required const` |
| [Object](class_object.md) | `_get_contact_collider_object(contact_idx: int) virtual required const` |
| [Vector2](class_vector2.md) | `_get_contact_collider_position(contact_idx: int) virtual required const` |
| [int](class_int.md) | `_get_contact_collider_shape(contact_idx: int) virtual required const` |
| [Vector2](class_vector2.md) | `_get_contact_collider_velocity_at_position(contact_idx: int) virtual required const` |
| [int](class_int.md) | `_get_contact_count() virtual required const` |
| [Vector2](class_vector2.md) | `_get_contact_impulse(contact_idx: int) virtual required const` |
| [Vector2](class_vector2.md) | `_get_contact_local_normal(contact_idx: int) virtual required const` |
| [Vector2](class_vector2.md) | `_get_contact_local_position(contact_idx: int) virtual required const` |
| [int](class_int.md) | `_get_contact_local_shape(contact_idx: int) virtual required const` |
| [Vector2](class_vector2.md) | `_get_contact_local_velocity_at_position(contact_idx: int) virtual required const` |
| [float](class_float.md) | `_get_inverse_inertia() virtual required const` |
| [float](class_float.md) | `_get_inverse_mass() virtual required const` |
| [Vector2](class_vector2.md) | `_get_linear_velocity() virtual required const` |
| [PhysicsDirectSpaceState2D](class_physicsdirectspacestate2d.md) | `_get_space_state() virtual required` |
| [float](class_float.md) | `_get_step() virtual required const` |
| [float](class_float.md) | `_get_total_angular_damp() virtual required const` |
| [Vector2](class_vector2.md) | `_get_total_gravity() virtual required const` |
| [float](class_float.md) | `_get_total_linear_damp() virtual required const` |
| [Transform2D](class_transform2d.md) | `_get_transform() virtual required const` |
| [Vector2](class_vector2.md) | `_get_velocity_at_local_position(local_position: Vector2) virtual required const` |
| `void` | `_integrate_forces() virtual required` |
| [bool](class_bool.md) | `_is_sleeping() virtual required const` |
| `void` | `_set_angular_velocity(velocity: float) virtual required` |
| `void` | `_set_collision_layer(layer: int) virtual required` |
| `void` | `_set_collision_mask(mask: int) virtual required` |
| `void` | `_set_constant_force(force: Vector2) virtual required` |
| `void` | `_set_constant_torque(torque: float) virtual required` |
| `void` | `_set_linear_velocity(velocity: Vector2) virtual required` |
| `void` | `_set_sleep_state(enabled: bool) virtual required` |
| `void` | `_set_transform(transform: Transform2D) virtual required` |

## Method Descriptions

### `_add_constant_central_force(force: Vector2) virtual required`

Overridable version of `PhysicsDirectBodyState2D.add_constant_central_force`.

### `_add_constant_force(force: Vector2, position: Vector2) virtual required`

Overridable version of `PhysicsDirectBodyState2D.add_constant_force`.

### `_add_constant_torque(torque: float) virtual required`

Overridable version of `PhysicsDirectBodyState2D.add_constant_torque`.

### `_apply_central_force(force: Vector2) virtual required`

Overridable version of `PhysicsDirectBodyState2D.apply_central_force`.

### `_apply_central_impulse(impulse: Vector2) virtual required`

Overridable version of `PhysicsDirectBodyState2D.apply_central_impulse`.

### `_apply_force(force: Vector2, position: Vector2) virtual required`

Overridable version of `PhysicsDirectBodyState2D.apply_force`.

### `_apply_impulse(impulse: Vector2, position: Vector2) virtual required`

Overridable version of `PhysicsDirectBodyState2D.apply_impulse`.

### `_apply_torque(torque: float) virtual required`

Overridable version of `PhysicsDirectBodyState2D.apply_torque`.

### `_apply_torque_impulse(impulse: float) virtual required`

Overridable version of `PhysicsDirectBodyState2D.apply_torque_impulse`.

### `_get_angular_velocity() virtual required const`

Implement to override the behavior of `PhysicsDirectBodyState2D.angular_velocity` and its respective getter.

### `_get_center_of_mass() virtual required const`

Implement to override the behavior of `PhysicsDirectBodyState2D.center_of_mass` and its respective getter.

### `_get_center_of_mass_local() virtual required const`

Implement to override the behavior of `PhysicsDirectBodyState2D.center_of_mass_local` and its respective getter.

### `_get_constant_force() virtual required const`

Overridable version of `PhysicsDirectBodyState2D.get_constant_force`.

### `_get_constant_torque() virtual required const`

Overridable version of `PhysicsDirectBodyState2D.get_constant_torque`.

### `_get_contact_collider(contact_idx: int) virtual required const`

Overridable version of `PhysicsDirectBodyState2D.get_contact_collider`.

### `_get_contact_collider_id(contact_idx: int) virtual required const`

Overridable version of `PhysicsDirectBodyState2D.get_contact_collider_id`.

### `_get_contact_collider_object(contact_idx: int) virtual required const`

Overridable version of `PhysicsDirectBodyState2D.get_contact_collider_object`.

### `_get_contact_collider_position(contact_idx: int) virtual required const`

Overridable version of `PhysicsDirectBodyState2D.get_contact_collider_position`.

### `_get_contact_collider_shape(contact_idx: int) virtual required const`

Overridable version of `PhysicsDirectBodyState2D.get_contact_collider_shape`.

### `_get_contact_collider_velocity_at_position(contact_idx: int) virtual required const`

Overridable version of `PhysicsDirectBodyState2D.get_contact_collider_velocity_at_position`.

### `_get_contact_count() virtual required const`

Overridable version of `PhysicsDirectBodyState2D.get_contact_count`.

### `_get_contact_impulse(contact_idx: int) virtual required const`

Overridable version of `PhysicsDirectBodyState2D.get_contact_impulse`.

### `_get_contact_local_normal(contact_idx: int) virtual required const`

Overridable version of `PhysicsDirectBodyState2D.get_contact_local_normal`.

### `_get_contact_local_position(contact_idx: int) virtual required const`

Overridable version of `PhysicsDirectBodyState2D.get_contact_local_position`.

### `_get_contact_local_shape(contact_idx: int) virtual required const`

Overridable version of `PhysicsDirectBodyState2D.get_contact_local_shape`.

### `_get_contact_local_velocity_at_position(contact_idx: int) virtual required const`

Overridable version of `PhysicsDirectBodyState2D.get_contact_local_velocity_at_position`.

### `_get_inverse_inertia() virtual required const`

Implement to override the behavior of `PhysicsDirectBodyState2D.inverse_inertia` and its respective getter.

### `_get_inverse_mass() virtual required const`

Implement to override the behavior of `PhysicsDirectBodyState2D.inverse_mass` and its respective getter.

### `_get_linear_velocity() virtual required const`

Implement to override the behavior of `PhysicsDirectBodyState2D.linear_velocity` and its respective getter.

### `_get_space_state() virtual required`

Overridable version of `PhysicsDirectBodyState2D.get_space_state`.

### `_get_step() virtual required const`

Implement to override the behavior of `PhysicsDirectBodyState2D.step` and its respective getter.

### `_get_total_angular_damp() virtual required const`

Implement to override the behavior of `PhysicsDirectBodyState2D.total_angular_damp` and its respective getter.

### `_get_total_gravity() virtual required const`

Implement to override the behavior of `PhysicsDirectBodyState2D.total_gravity` and its respective getter.

### `_get_total_linear_damp() virtual required const`

Implement to override the behavior of `PhysicsDirectBodyState2D.total_linear_damp` and its respective getter.

### `_get_transform() virtual required const`

Implement to override the behavior of `PhysicsDirectBodyState2D.transform` and its respective getter.

### `_get_velocity_at_local_position(local_position: Vector2) virtual required const`

Overridable version of `PhysicsDirectBodyState2D.get_velocity_at_local_position`.

### `_integrate_forces() virtual required`

Overridable version of `PhysicsDirectBodyState2D.integrate_forces`.

### `_is_sleeping() virtual required const`

Implement to override the behavior of `PhysicsDirectBodyState2D.sleeping` and its respective getter.

### `_set_angular_velocity(velocity: float) virtual required`

Implement to override the behavior of `PhysicsDirectBodyState2D.angular_velocity` and its respective setter.

### `_set_constant_force(force: Vector2) virtual required`

Overridable version of `PhysicsDirectBodyState2D.set_constant_force`.

### `_set_constant_torque(torque: float) virtual required`

Overridable version of `PhysicsDirectBodyState2D.set_constant_torque`.

### `_set_linear_velocity(velocity: Vector2) virtual required`

Implement to override the behavior of `PhysicsDirectBodyState2D.linear_velocity` and its respective setter.

### `_set_sleep_state(enabled: bool) virtual required`

Implement to override the behavior of `PhysicsDirectBodyState2D.sleeping` and its respective setter.

### `_set_transform(transform: Transform2D) virtual required`

Implement to override the behavior of `PhysicsDirectBodyState2D.transform` and its respective setter.

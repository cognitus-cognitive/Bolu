# PhysicsDirectBodyState3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**Provides direct access to a physics body in the [PhysicsServer3D](class_physicsserver3d.md).**

## Description

Provides direct access to a physics body in the [PhysicsServer3D](class_physicsserver3d.md), allowing safe changes to physics properties. This object is passed via the direct state callback of [RigidBody3D](class_rigidbody3d.md), and is intended for changing the direct state of that body. See `RigidBody3D._integrate_forces`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector3](class_vector3.md) | `angular_velocity` | `—` |
| [Vector3](class_vector3.md) | `center_of_mass` | `—` |
| [Vector3](class_vector3.md) | `center_of_mass_local` | `—` |
| [int](class_int.md) | `collision_layer` | `—` |
| [int](class_int.md) | `collision_mask` | `—` |
| [Vector3](class_vector3.md) | `inverse_inertia` | `—` |
| [Basis](class_basis.md) | `inverse_inertia_tensor` | `—` |
| [float](class_float.md) | `inverse_mass` | `—` |
| [Vector3](class_vector3.md) | `linear_velocity` | `—` |
| [Basis](class_basis.md) | `principal_inertia_axes` | `—` |
| [bool](class_bool.md) | `sleeping` | `—` |
| [float](class_float.md) | `step` | `—` |
| [float](class_float.md) | `total_angular_damp` | `—` |
| [Vector3](class_vector3.md) | `total_gravity` | `—` |
| [float](class_float.md) | `total_linear_damp` | `—` |
| [Transform3D](class_transform3d.md) | `transform` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_constant_central_force(force: Vector3 = Vector3(0, 0, 0))` |
| `void` | `add_constant_force(force: Vector3, position: Vector3 = Vector3(0, 0, 0))` |
| `void` | `add_constant_torque(torque: Vector3)` |
| `void` | `apply_central_force(force: Vector3 = Vector3(0, 0, 0))` |
| `void` | `apply_central_impulse(impulse: Vector3 = Vector3(0, 0, 0))` |
| `void` | `apply_force(force: Vector3, position: Vector3 = Vector3(0, 0, 0))` |
| `void` | `apply_impulse(impulse: Vector3, position: Vector3 = Vector3(0, 0, 0))` |
| `void` | `apply_torque(torque: Vector3)` |
| `void` | `apply_torque_impulse(impulse: Vector3)` |
| [Vector3](class_vector3.md) | `get_constant_force() const` |
| [Vector3](class_vector3.md) | `get_constant_torque() const` |
| [RID](class_rid.md) | `get_contact_collider(contact_idx: int) const` |
| [int](class_int.md) | `get_contact_collider_id(contact_idx: int) const` |
| [Object](class_object.md) | `get_contact_collider_object(contact_idx: int) const` |
| [Vector3](class_vector3.md) | `get_contact_collider_position(contact_idx: int) const` |
| [int](class_int.md) | `get_contact_collider_shape(contact_idx: int) const` |
| [Vector3](class_vector3.md) | `get_contact_collider_velocity_at_position(contact_idx: int) const` |
| [int](class_int.md) | `get_contact_count() const` |
| [Vector3](class_vector3.md) | `get_contact_impulse(contact_idx: int) const` |
| [Vector3](class_vector3.md) | `get_contact_local_normal(contact_idx: int) const` |
| [Vector3](class_vector3.md) | `get_contact_local_position(contact_idx: int) const` |
| [int](class_int.md) | `get_contact_local_shape(contact_idx: int) const` |
| [Vector3](class_vector3.md) | `get_contact_local_velocity_at_position(contact_idx: int) const` |
| [PhysicsDirectSpaceState3D](class_physicsdirectspacestate3d.md) | `get_space_state()` |
| [Vector3](class_vector3.md) | `get_velocity_at_local_position(local_position: Vector3) const` |
| `void` | `integrate_forces()` |
| `void` | `set_constant_force(force: Vector3)` |
| `void` | `set_constant_torque(torque: Vector3)` |

## Property Descriptions

### `angular_velocity` (`Vector3`)

The body's rotational velocity in *radians* per second.

### `center_of_mass` (`Vector3`)

The body's center of mass position relative to the body's center in the global coordinate system.

### `center_of_mass_local` (`Vector3`)

The body's center of mass position in the body's local coordinate system.

### `collision_layer` (`int`)

The body's collision layer.

### `collision_mask` (`int`)

The body's collision mask.

### `inverse_inertia` (`Vector3`)

The inverse of the inertia of the body.

### `inverse_inertia_tensor` (`Basis`)

The inverse of the inertia tensor of the body.

### `inverse_mass` (`float`)

The inverse of the mass of the body.

### `linear_velocity` (`Vector3`)

The body's linear velocity in units per second.

### `sleeping` (`bool`)

If `true`, this body is currently sleeping (not active).

### `step` (`float`)

The timestep (delta) used for the simulation.

### `total_angular_damp` (`float`)

The rate at which the body stops rotating, if there are not any other forces moving it.

### `total_gravity` (`Vector3`)

The total gravity vector being currently applied to this body.

### `total_linear_damp` (`float`)

The rate at which the body stops moving, if there are not any other forces moving it.

### `transform` (`Transform3D`)

The body's transformation matrix.

## Method Descriptions

### `add_constant_central_force(force: Vector3 = Vector3(0, 0, 0))`

Adds a constant directional force without affecting rotation that keeps being applied over time until cleared with `constant_force = Vector3(0, 0, 0)`.
				This is equivalent to using `add_constant_force` at the body's center of mass.

### `add_constant_force(force: Vector3, position: Vector3 = Vector3(0, 0, 0))`

Adds a constant positioned force to the body that keeps being applied over time until cleared with `constant_force = Vector3(0, 0, 0)`.
				`position` is the offset from the body origin in global coordinates.

### `add_constant_torque(torque: Vector3)`

Adds a constant rotational force without affecting position that keeps being applied over time until cleared with `constant_torque = Vector3(0, 0, 0)`.

### `apply_central_force(force: Vector3 = Vector3(0, 0, 0))`

Applies a directional force without affecting rotation. A force is time dependent and meant to be applied every physics update.
				This is equivalent to using `apply_force` at the body's center of mass.

### `apply_central_impulse(impulse: Vector3 = Vector3(0, 0, 0))`

Applies a directional impulse without affecting rotation.
				An impulse is time-independent! Applying an impulse every frame would result in a framerate-dependent force. For this reason, it should only be used when simulating one-time impacts (use the "_force" functions otherwise).
				This is equivalent to using `apply_impulse` at the body's center of mass.

### `apply_force(force: Vector3, position: Vector3 = Vector3(0, 0, 0))`

Applies a positioned force to the body. A force is time dependent and meant to be applied every physics update.
				`position` is the offset from the body origin in global coordinates.

### `apply_impulse(impulse: Vector3, position: Vector3 = Vector3(0, 0, 0))`

Applies a positioned impulse to the body.
				An impulse is time-independent! Applying an impulse every frame would result in a framerate-dependent force. For this reason, it should only be used when simulating one-time impacts (use the "_force" functions otherwise).
				`position` is the offset from the body origin in global coordinates.

### `apply_torque(torque: Vector3)`

Applies a rotational force without affecting position. A force is time dependent and meant to be applied every physics update.
				**Note:** `inverse_inertia` is required for this to work. To have `inverse_inertia`, an active [CollisionShape3D](class_collisionshape3d.md) must be a child of the node, or you can manually set `inverse_inertia`.

### `apply_torque_impulse(impulse: Vector3)`

Applies a rotational impulse to the body without affecting the position.
				An impulse is time-independent! Applying an impulse every frame would result in a framerate-dependent force. For this reason, it should only be used when simulating one-time impacts (use the "_force" functions otherwise).
				**Note:** `inverse_inertia` is required for this to work. To have `inverse_inertia`, an active [CollisionShape3D](class_collisionshape3d.md) must be a child of the node, or you can manually set `inverse_inertia`.

### `get_constant_force() const`

Returns the body's total constant positional forces applied during each physics update.
				See `add_constant_force` and `add_constant_central_force`.

### `get_constant_torque() const`

Returns the body's total constant rotational forces applied during each physics update.
				See `add_constant_torque`.

### `get_contact_collider(contact_idx: int) const`

Returns the collider's [RID](class_rid.md).

### `get_contact_collider_id(contact_idx: int) const`

Returns the collider's object id.

### `get_contact_collider_object(contact_idx: int) const`

Returns the collider object.

### `get_contact_collider_position(contact_idx: int) const`

Returns the position of the contact point on the collider in the global coordinate system.

### `get_contact_collider_shape(contact_idx: int) const`

Returns the collider's shape index.

### `get_contact_collider_velocity_at_position(contact_idx: int) const`

Returns the linear velocity vector at the collider's contact point.

### `get_contact_count() const`

Returns the number of contacts this body has with other bodies.
				**Note:** By default, this returns 0 unless bodies are configured to monitor contacts. See `RigidBody3D.contact_monitor`.

### `get_contact_impulse(contact_idx: int) const`

Impulse created by the contact.

### `get_contact_local_normal(contact_idx: int) const`

Returns the local normal at the contact point.

### `get_contact_local_position(contact_idx: int) const`

Returns the position of the contact point on the body in the global coordinate system.

### `get_contact_local_shape(contact_idx: int) const`

Returns the local shape index of the collision.

### `get_contact_local_velocity_at_position(contact_idx: int) const`

Returns the linear velocity vector at the body's contact point.

### `get_space_state()`

Returns the current state of the space, useful for queries.

### `get_velocity_at_local_position(local_position: Vector3) const`

Returns the body's velocity at the given relative position.
				`local_position` is the offset from the body origin in global coordinates.

### `integrate_forces()`

Updates the body's linear and angular velocity by applying gravity and damping for the equivalent of one physics tick.

### `set_constant_force(force: Vector3)`

Sets the body's total constant positional forces applied during each physics update.
				See `add_constant_force` and `add_constant_central_force`.

### `set_constant_torque(torque: Vector3)`

Sets the body's total constant rotational forces applied during each physics update.
				See `add_constant_torque`.

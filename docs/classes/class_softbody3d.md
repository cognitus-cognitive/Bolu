# SoftBody3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [MeshInstance3D](class_meshinstance3d.md)

**A deformable 3D physics mesh.**

## Description

A deformable 3D physics mesh. Used to create elastic or deformable objects such as cloth, rubber, or other flexible materials.
		Additionally, [SoftBody3D](class_softbody3d.md) is subject to wind forces defined in [Area3D](class_area3d.md) (see `Area3D.wind_source_path`, `Area3D.wind_force_magnitude`, and `Area3D.wind_attenuation_factor`).
		**Note:** It's recommended to use Jolt Physics when using [SoftBody3D](class_softbody3d.md) instead of the default GodotPhysics3D, as Jolt Physics' soft body implementation is faster and more reliable. You can switch the physics engine using the `ProjectSettings.physics/3d/physics_engine` project setting.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `collision_layer` | `1` |
| [int](class_int.md) | `collision_mask` | `1` |
| [float](class_float.md) | `damping_coefficient` | `0.01` |
| [int](class_int.md) | `disable_mode` | `0` |
| [float](class_float.md) | `drag_coefficient` | `0.0` |
| [float](class_float.md) | `linear_stiffness` | `0.5` |
| [NodePath](class_nodepath.md) | `parent_collision_ignore` | `NodePath("")` |
| [float](class_float.md) | `pressure_coefficient` | `0.0` |
| [bool](class_bool.md) | `ray_pickable` | `true` |
| [float](class_float.md) | `shrinking_factor` | `0.0` |
| [int](class_int.md) | `simulation_precision` | `5` |
| [float](class_float.md) | `total_mass` | `1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_collision_exception_with(body: Node)` |
| `void` | `apply_central_force(force: Vector3)` |
| `void` | `apply_central_impulse(impulse: Vector3)` |
| `void` | `apply_force(point_index: int, force: Vector3)` |
| `void` | `apply_impulse(point_index: int, impulse: Vector3)` |
| `PhysicsBody3D[]` | `get_collision_exceptions()` |
| [bool](class_bool.md) | `get_collision_layer_value(layer_number: int) const` |
| [bool](class_bool.md) | `get_collision_mask_value(layer_number: int) const` |
| [RID](class_rid.md) | `get_physics_rid() const` |
| [Vector3](class_vector3.md) | `get_point_transform(point_index: int)` |
| [bool](class_bool.md) | `is_point_pinned(point_index: int) const` |
| `void` | `remove_collision_exception_with(body: Node)` |
| `void` | `set_collision_layer_value(layer_number: int, value: bool)` |
| `void` | `set_collision_mask_value(layer_number: int, value: bool)` |
| `void` | `set_point_pinned(point_index: int, pinned: bool, attachment_path: NodePath = NodePath(""), insert_at: int = -1)` |

## Enumerations & Constants

- [DisableMode] `DISABLE_MODE_REMOVE = 0` — When `Node.process_mode` is set to `Node.PROCESS_MODE_DISABLED`, remove from the physics simulation to stop all physics interactions with this [SoftBody3D](class_softbody3d.md).
			Automatically re-added to the physics simulation when the [Node](class_node.md) is processed again.
- [DisableMode] `DISABLE_MODE_KEEP_ACTIVE = 1` — When `Node.process_mode` is set to `Node.PROCESS_MODE_DISABLED`, do not affect the physics simulation.

## Property Descriptions

### `collision_layer` (`int`)

The physics layers this SoftBody3D **is in**. Collision objects can exist in one or more of 32 different layers. See also `collision_mask`.
			**Note:** Object A can detect a contact with object B only if object B is in any of the layers that object A scans. See [Collision layers and masks](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/physics/physics_introduction.html#collision-layers-and-masks) in the documentation for more information.

### `collision_mask` (`int`)

The physics layers this SoftBody3D **scans**. Collision objects can scan one or more of 32 different layers. See also `collision_layer`.
			**Note:** Object A can detect a contact with object B only if object B is in any of the layers that object A scans. See [Collision layers and masks](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/physics/physics_introduction.html#collision-layers-and-masks) in the documentation for more information.

### `damping_coefficient` (`float`)

The body's damping coefficient. Higher values will slow down the body more noticeably when forces are applied.

### `disable_mode` (`int`)

Defines the behavior in physics when `Node.process_mode` is set to `Node.PROCESS_MODE_DISABLED`.

### `drag_coefficient` (`float`)

The body's drag coefficient. Higher values increase this body's air resistance.
			**Note:** This value is currently unused by Bolu's default physics implementation.

### `linear_stiffness` (`float`)

Higher values will result in a stiffer body, while lower values will increase the body's ability to bend. The value can be between `0.0` and `1.0` (inclusive).

### `parent_collision_ignore` (`NodePath`)

[NodePath](class_nodepath.md) to a [CollisionObject3D](class_collisionobject3d.md) this SoftBody3D should avoid clipping.

### `pressure_coefficient` (`float`)

The pressure coefficient of this soft body. Simulate pressure build-up from inside this body. Higher values increase the strength of this effect.

### `ray_pickable` (`bool`)

If `true`, the [SoftBody3D](class_softbody3d.md) will respond to [RayCast3D](class_raycast3d.md)s.

### `shrinking_factor` (`float`)

Scales the rest lengths of [SoftBody3D](class_softbody3d.md)'s edge constraints. Positive values shrink the mesh, while negative values expand it. For example, a value of `0.1` shortens the edges of the mesh by 10%, while `-0.1` expands the edges by 10%.
			**Note:** `shrinking_factor` is best used on surface meshes with pinned points.

### `simulation_precision` (`int`)

Increasing this value will improve the resulting simulation, but can affect performance. Use with care.

### `total_mass` (`float`)

The SoftBody3D's mass.

## Method Descriptions

### `add_collision_exception_with(body: Node)`

Adds a body to the list of bodies that this body can't collide with.

### `apply_central_force(force: Vector3)`

Distributes and applies a force to all points. A force is time dependent and meant to be applied every physics update.

### `apply_central_impulse(impulse: Vector3)`

Distributes and applies an impulse to all points.
				An impulse is time-independent! Applying an impulse every frame would result in a framerate-dependent force. For this reason, it should only be used when simulating one-time impacts (use the "_force" functions otherwise).

### `apply_force(point_index: int, force: Vector3)`

Applies a force to a point. A force is time dependent and meant to be applied every physics update.

### `apply_impulse(point_index: int, impulse: Vector3)`

Applies an impulse to a point.
				An impulse is time-independent! Applying an impulse every frame would result in a framerate-dependent force. For this reason, it should only be used when simulating one-time impacts (use the "_force" functions otherwise).

### `get_collision_exceptions()`

Returns an array of nodes that were added as collision exceptions for this body.

### `get_collision_layer_value(layer_number: int) const`

Returns whether or not the specified layer of the `collision_layer` is enabled, given a `layer_number` between 1 and 32.

### `get_collision_mask_value(layer_number: int) const`

Returns whether or not the specified layer of the `collision_mask` is enabled, given a `layer_number` between 1 and 32.

### `get_physics_rid() const`

Returns the internal [RID](class_rid.md) used by the [PhysicsServer3D](class_physicsserver3d.md) for this body.

### `get_point_transform(point_index: int)`

Returns local translation of a vertex in the surface array.

### `is_point_pinned(point_index: int) const`

Returns `true` if vertex is set to pinned.

### `remove_collision_exception_with(body: Node)`

Removes a body from the list of bodies that this body can't collide with.

### `set_collision_layer_value(layer_number: int, value: bool)`

Based on `value`, enables or disables the specified layer in the `collision_layer`, given a `layer_number` between 1 and 32.

### `set_collision_mask_value(layer_number: int, value: bool)`

Based on `value`, enables or disables the specified layer in the `collision_mask`, given a `layer_number` between 1 and 32.

### `set_point_pinned(point_index: int, pinned: bool, attachment_path: NodePath = NodePath(""), insert_at: int = -1)`

Sets the pinned state of a surface vertex. When set to `true`, the optional `attachment_path` can define a [Node3D](class_node3d.md) the pinned vertex will be attached to.

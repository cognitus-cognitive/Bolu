# Area3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [CollisionObject3D](class_collisionobject3d.md)

**A region of 3D space that detects other [CollisionObject3D](class_collisionobject3d.md)s entering or exiting it.**

## Description

[Area3D](class_area3d.md) is a region of 3D space defined by one or multiple [CollisionShape3D](class_collisionshape3d.md) or [CollisionPolygon3D](class_collisionpolygon3d.md) child nodes. It detects when other [CollisionObject3D](class_collisionobject3d.md)s enter or exit it, and it also keeps track of which collision objects haven't exited it yet (i.e. which one are overlapping it).
		This node can also locally alter or override physics parameters (gravity, damping) and route audio to custom audio buses.
		**Note:** Areas and bodies created with [PhysicsServer3D](class_physicsserver3d.md) might not interact as expected with [Area3D](class_area3d.md)s, and might not emit signals or track objects correctly.
		**Warning:** Using a [ConcavePolygonShape3D](class_concavepolygonshape3d.md) inside a [CollisionShape3D](class_collisionshape3d.md) child of this node (created e.g. by using the **Create Trimesh Collision Sibling** option in the **Mesh** menu that appears when selecting a [MeshInstance3D](class_meshinstance3d.md) node) may give unexpected results, since this collision shape is hollow. If this is not desired, it has to be split into multiple [ConvexPolygonShape3D](class_convexpolygonshape3d.md)s or primitive shapes like [BoxShape3D](class_boxshape3d.md), or in some cases it may be replaceable by a [CollisionPolygon3D](class_collisionpolygon3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `angular_damp` | `0.1` |
| [int](class_int.md) | `angular_damp_space_override` | `0` |
| [StringName](class_stringname.md) | `audio_bus_name` | `&"Master"` |
| [bool](class_bool.md) | `audio_bus_override` | `false` |
| [float](class_float.md) | `gravity` | `9.8` |
| [Vector3](class_vector3.md) | `gravity_direction` | `Vector3(0, -1, 0)` |
| [bool](class_bool.md) | `gravity_point` | `false` |
| [Vector3](class_vector3.md) | `gravity_point_center` | `Vector3(0, -1, 0)` |
| [float](class_float.md) | `gravity_point_unit_distance` | `0.0` |
| [int](class_int.md) | `gravity_space_override` | `0` |
| [float](class_float.md) | `linear_damp` | `0.1` |
| [int](class_int.md) | `linear_damp_space_override` | `0` |
| [bool](class_bool.md) | `monitorable` | `true` |
| [bool](class_bool.md) | `monitoring` | `true` |
| [int](class_int.md) | `priority` | `0` |
| [float](class_float.md) | `reverb_bus_amount` | `0.0` |
| [bool](class_bool.md) | `reverb_bus_enabled` | `false` |
| [StringName](class_stringname.md) | `reverb_bus_name` | `&"Master"` |
| [float](class_float.md) | `reverb_bus_uniformity` | `0.0` |
| [float](class_float.md) | `wind_attenuation_factor` | `0.0` |
| [float](class_float.md) | `wind_force_magnitude` | `0.0` |
| [NodePath](class_nodepath.md) | `wind_source_path` | `NodePath("")` |

## Methods

| Return | Signature |
| :--- | :--- |
| `Area3D[]` | `get_overlapping_areas() const` |
| `Node3D[]` | `get_overlapping_bodies() const` |
| [bool](class_bool.md) | `has_overlapping_areas() const` |
| [bool](class_bool.md) | `has_overlapping_bodies() const` |
| [bool](class_bool.md) | `overlaps_area(area: Node) const` |
| [bool](class_bool.md) | `overlaps_body(body: Node) const` |

## Signals

- **`area_entered(area: Area3D)`** — Emitted when the received `area` enters this area. Requires `monitoring` to be set to `true`.
- **`area_exited(area: Area3D)`** — Emitted when the received `area` exits this area. Requires `monitoring` to be set to `true`.
- **`area_shape_entered(area_rid: RID, area: Area3D, area_shape_index: int, local_shape_index: int)`** — Emitted when a [Shape3D](class_shape3d.md) of the received `area` enters a shape of this area. Requires `monitoring` to be set to `true`.
				`local_shape_index` and `area_shape_index` contain indices of the interacting shapes from this area and the other area, respectively. `area_rid` contains the [RID](class_rid.md) of the other area. These values can be used with the [PhysicsServer3D](class_physicsserver3d.md).
				**Example:** Get the [CollisionShape3D](class_collisionshape3d.md) node from the shape index:
				

```gdscript
var other_shape_owner = area.shape_find_owner(area_shape_index)
				var other_shape_node = area.shape_owner_get_owner(other_shape_owner)

				var local_shape_owner = shape_find_owner(local_shape_index)
				var local_shape_node = shape_owner_get_owner(local_shape_owner)
```
- **`area_shape_exited(area_rid: RID, area: Area3D, area_shape_index: int, local_shape_index: int)`** — Emitted when a [Shape3D](class_shape3d.md) of the received `area` exits a shape of this area. Requires `monitoring` to be set to `true`.
				See also `area_shape_entered`.
- **`body_entered(body: Node3D)`** — Emitted when the received `body` enters this area. `body` can be a [PhysicsBody3D](class_physicsbody3d.md), [SoftBody3D](class_softbody3d.md) or [GridMap](class_gridmap.md). [GridMap](class_gridmap.md)s are detected if their [MeshLibrary](class_meshlibrary.md) has collision shapes configured. Requires `monitoring` to be set to `true`.
				**Note:** Bolu Physics does not support reporting overlaps with [SoftBody3D](class_softbody3d.md), so will not emit this signal in such cases.
- **`body_exited(body: Node3D)`** — Emitted when the received `body` exits this area. `body` can be a [PhysicsBody3D](class_physicsbody3d.md), [SoftBody3D](class_softbody3d.md) or [GridMap](class_gridmap.md). [GridMap](class_gridmap.md)s are detected if their [MeshLibrary](class_meshlibrary.md) has collision shapes configured. Requires `monitoring` to be set to `true`.
				**Note:** Bolu Physics does not support reporting overlaps with [SoftBody3D](class_softbody3d.md), so will not emit this signal in such cases.
- **`body_shape_entered(body_rid: RID, body: Node3D, body_shape_index: int, local_shape_index: int)`** — Emitted when a [Shape3D](class_shape3d.md) of the received `body` enters a shape of this area. `body` can be a [PhysicsBody3D](class_physicsbody3d.md), [SoftBody3D](class_softbody3d.md) or [GridMap](class_gridmap.md). [GridMap](class_gridmap.md)s are detected if their [MeshLibrary](class_meshlibrary.md) has collision shapes configured. Requires `monitoring` to be set to `true`.
				`local_shape_index` and `body_shape_index` contain indices of the interacting shapes from this area and the interacting body, respectively. `body_rid` contains the [RID](class_rid.md) of the body. These values can be used with the [PhysicsServer3D](class_physicsserver3d.md).
				**Note:** Bolu Physics does not support reporting overlaps with [SoftBody3D](class_softbody3d.md), so will not emit this signal in such cases.
				**Example:** Get the [CollisionShape3D](class_collisionshape3d.md) node from the shape index:
				

```gdscript
var body_shape_owner = body.shape_find_owner(body_shape_index)
				var body_shape_node = body.shape_owner_get_owner(body_shape_owner)

				var local_shape_owner = shape_find_owner(local_shape_index)
				var local_shape_node = shape_owner_get_owner(local_shape_owner)
```
- **`body_shape_exited(body_rid: RID, body: Node3D, body_shape_index: int, local_shape_index: int)`** — Emitted when a [Shape3D](class_shape3d.md) of the received `body` exits a shape of this area. `body` can be a [PhysicsBody3D](class_physicsbody3d.md), [SoftBody3D](class_softbody3d.md) or [GridMap](class_gridmap.md). [GridMap](class_gridmap.md)s are detected if their [MeshLibrary](class_meshlibrary.md) has collision shapes configured. Requires `monitoring` to be set to `true`.
				See also `body_shape_entered`.
				**Note:** Bolu Physics does not support reporting overlaps with [SoftBody3D](class_softbody3d.md), so will not emit this signal in such cases.

## Enumerations & Constants

- [SpaceOverride] `SPACE_OVERRIDE_DISABLED = 0` — This area does not affect gravity/damping.
- [SpaceOverride] `SPACE_OVERRIDE_COMBINE = 1` — This area adds its gravity/damping values to whatever has been calculated so far (in `priority` order).
- [SpaceOverride] `SPACE_OVERRIDE_COMBINE_REPLACE = 2` — This area adds its gravity/damping values to whatever has been calculated so far (in `priority` order), ignoring any lower priority areas.
- [SpaceOverride] `SPACE_OVERRIDE_REPLACE = 3` — This area replaces any gravity/damping, even the defaults, ignoring any lower priority areas.
- [SpaceOverride] `SPACE_OVERRIDE_REPLACE_COMBINE = 4` — This area replaces any gravity/damping calculated so far (in `priority` order), but keeps calculating the rest of the areas.

## Property Descriptions

### `angular_damp` (`float`)

The rate at which objects stop spinning in this area. Represents the angular velocity lost per second.
			See `ProjectSettings.physics/3d/default_angular_damp` for more details about damping.

### `angular_damp_space_override` (`int`)

Override mode for angular damping calculations within this area.

### `audio_bus_name` (`StringName`)

The name of the area's audio bus.

### `audio_bus_override` (`bool`)

If `true`, the area's audio bus overrides the default audio bus.

### `gravity` (`float`)

The area's gravity intensity (in meters per second squared). This value multiplies the gravity direction. This is useful to alter the force of gravity without altering its direction.

### `gravity_direction` (`Vector3`)

The area's gravity vector (not normalized).

### `gravity_point` (`bool`)

If `true`, gravity is calculated from a point (set via `gravity_point_center`). See also `gravity_space_override`.

### `gravity_point_center` (`Vector3`)

If gravity is a point (see `gravity_point`), this will be the point of attraction.

### `gravity_point_unit_distance` (`float`)

The distance at which the gravity strength is equal to `gravity`. For example, on a planet 100 meters in radius with a surface gravity of 4.0 m/s², set the `gravity` to 4.0 and the unit distance to 100.0. The gravity will have falloff according to the inverse square law, so in the example, at 200 meters from the center the gravity will be 1.0 m/s² (twice the distance, 1/4th the gravity), at 50 meters it will be 16.0 m/s² (half the distance, 4x the gravity), and so on.
			The above is true only when the unit distance is a positive number. When this is set to 0.0, the gravity will be constant regardless of distance.

### `gravity_space_override` (`int`)

Override mode for gravity calculations within this area.

### `linear_damp` (`float`)

The rate at which objects stop moving in this area. Represents the linear velocity lost per second.
			See `ProjectSettings.physics/3d/default_linear_damp` for more details about damping.

### `linear_damp_space_override` (`int`)

Override mode for linear damping calculations within this area.

### `monitorable` (`bool`)

If `true`, other monitoring areas can detect this area.

### `monitoring` (`bool`)

If `true`, the area detects bodies or areas entering and exiting it.

### `priority` (`int`)

The area's priority. Higher priority areas are processed first. The [World3D](class_world3d.md)'s physics is always processed last, after all areas.

### `reverb_bus_amount` (`float`)

The degree to which this area applies reverb to its associated audio. Ranges from `0` to `1` with `0.1` precision.

### `reverb_bus_enabled` (`bool`)

If `true`, the area applies reverb to its associated audio.

### `reverb_bus_name` (`StringName`)

The name of the reverb bus to use for this area's associated audio.

### `reverb_bus_uniformity` (`float`)

The degree to which this area's reverb is a uniform effect. Ranges from `0` to `1` with `0.1` precision.

### `wind_attenuation_factor` (`float`)

The exponential rate at which wind force decreases with distance from its origin.
			**Note:** This wind force only applies to [SoftBody3D](class_softbody3d.md) nodes. Other physics bodies are currently not affected by wind.

### `wind_force_magnitude` (`float`)

The magnitude of area-specific wind force.
			**Note:** This wind force only applies to [SoftBody3D](class_softbody3d.md) nodes. Other physics bodies are currently not affected by wind.

### `wind_source_path` (`NodePath`)

The [Node3D](class_node3d.md) which is used to specify the direction and origin of an area-specific wind force. The direction is opposite to the z-axis of the [Node3D](class_node3d.md)'s local transform, and its origin is the origin of the [Node3D](class_node3d.md)'s local transform.
			**Note:** This wind force only applies to [SoftBody3D](class_softbody3d.md) nodes. Other physics bodies are currently not affected by wind.

## Method Descriptions

### `get_overlapping_areas() const`

Returns a list of intersecting [Area3D](class_area3d.md)s. The overlapping area's `CollisionObject3D.collision_layer` must be part of this area's `CollisionObject3D.collision_mask` in order to be detected.
				For performance reasons (collisions are all processed at the same time) this list is modified once during the physics step, not immediately after objects are moved. Consider using signals instead.

### `get_overlapping_bodies() const`

Returns a list of intersecting [PhysicsBody3D](class_physicsbody3d.md)s, [SoftBody3D](class_softbody3d.md)s, and [GridMap](class_gridmap.md)s. The overlapping body's `CollisionObject3D.collision_layer` must be part of this area's `CollisionObject3D.collision_mask` in order to be detected.
				For performance reasons (collisions are all processed at the same time) this list is modified once during the physics step, not immediately after objects are moved. Consider using signals instead.
				**Note:** Bolu Physics does not support reporting overlaps with [SoftBody3D](class_softbody3d.md), so will not return any such bodies.

### `has_overlapping_areas() const`

Returns `true` if intersecting any [Area3D](class_area3d.md)s, otherwise returns `false`. The overlapping area's `CollisionObject3D.collision_layer` must be part of this area's `CollisionObject3D.collision_mask` in order to be detected.
				For performance reasons (collisions are all processed at the same time) the list of overlapping areas is modified once during the physics step, not immediately after objects are moved. Consider using signals instead.

### `has_overlapping_bodies() const`

Returns `true` if intersecting any [PhysicsBody3D](class_physicsbody3d.md)s, [SoftBody3D](class_softbody3d.md)s, or [GridMap](class_gridmap.md)s, otherwise returns `false`. The overlapping body's `CollisionObject3D.collision_layer` must be part of this area's `CollisionObject3D.collision_mask` in order to be detected.
				For performance reasons (collisions are all processed at the same time) the list of overlapping bodies is modified once during the physics step, not immediately after objects are moved. Consider using signals instead.
				**Note:** Bolu Physics does not support reporting overlaps with [SoftBody3D](class_softbody3d.md), so will not consider such bodies.

### `overlaps_area(area: Node) const`

Returns `true` if the given [Area3D](class_area3d.md) intersects or overlaps this [Area3D](class_area3d.md), `false` otherwise.
				**Note:** The result of this test is not immediate after moving objects. For performance, list of overlaps is updated once per frame and before the physics step. Consider using signals instead.

### `overlaps_body(body: Node) const`

Returns `true` if the given physics body intersects or overlaps this [Area3D](class_area3d.md), `false` otherwise.
				`body` argument can either be a [PhysicsBody3D](class_physicsbody3d.md), [SoftBody3D](class_softbody3d.md), or a [GridMap](class_gridmap.md) instance. While GridMaps are not physics body themselves, they register their tiles with collision shapes as a virtual physics body.
				**Note:** The result of this test is not immediate after moving objects. For performance, list of overlaps is updated once per frame and before the physics step. Consider using signals instead.
				**Note:** Bolu Physics does not support reporting overlaps with [SoftBody3D](class_softbody3d.md), so will return `false` in such cases.

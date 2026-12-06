# Area2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [CollisionObject2D](class_collisionobject2d.md)

**A region of 2D space that detects other [CollisionObject2D](class_collisionobject2d.md)s entering or exiting it.**

## Description

[Area2D](class_area2d.md) is a region of 2D space defined by one or multiple [CollisionShape2D](class_collisionshape2d.md) or [CollisionPolygon2D](class_collisionpolygon2d.md) child nodes. It detects when other [CollisionObject2D](class_collisionobject2d.md)s enter or exit it, and it also keeps track of which collision objects haven't exited it yet (i.e. which one are overlapping it).
		This node can also locally alter or override physics parameters (gravity, damping) and route audio to custom audio buses.
		**Note:** Areas and bodies created with [PhysicsServer2D](class_physicsserver2d.md) might not interact as expected with [Area2D](class_area2d.md)s, and might not emit signals or track objects correctly.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `angular_damp` | `1.0` |
| [int](class_int.md) | `angular_damp_space_override` | `0` |
| [StringName](class_stringname.md) | `audio_bus_name` | `&"Master"` |
| [bool](class_bool.md) | `audio_bus_override` | `false` |
| [float](class_float.md) | `gravity` | `980.0` |
| [Vector2](class_vector2.md) | `gravity_direction` | `Vector2(0, 1)` |
| [bool](class_bool.md) | `gravity_point` | `false` |
| [Vector2](class_vector2.md) | `gravity_point_center` | `Vector2(0, 1)` |
| [float](class_float.md) | `gravity_point_unit_distance` | `0.0` |
| [int](class_int.md) | `gravity_space_override` | `0` |
| [float](class_float.md) | `linear_damp` | `0.1` |
| [int](class_int.md) | `linear_damp_space_override` | `0` |
| [bool](class_bool.md) | `monitorable` | `true` |
| [bool](class_bool.md) | `monitoring` | `true` |
| [int](class_int.md) | `priority` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `Area2D[]` | `get_overlapping_areas() const` |
| `Node2D[]` | `get_overlapping_bodies() const` |
| [bool](class_bool.md) | `has_overlapping_areas() const` |
| [bool](class_bool.md) | `has_overlapping_bodies() const` |
| [bool](class_bool.md) | `overlaps_area(area: Node) const` |
| [bool](class_bool.md) | `overlaps_body(body: Node) const` |

## Signals

- **`area_entered(area: Area2D)`** — Emitted when the received `area` enters this area. Requires `monitoring` to be set to `true`.
- **`area_exited(area: Area2D)`** — Emitted when the received `area` exits this area. Requires `monitoring` to be set to `true`.
- **`area_shape_entered(area_rid: RID, area: Area2D, area_shape_index: int, local_shape_index: int)`** — Emitted when a [Shape2D](class_shape2d.md) of the received `area` enters a shape of this area. Requires `monitoring` to be set to `true`.
				`local_shape_index` and `area_shape_index` contain indices of the interacting shapes from this area and the other area, respectively. `area_rid` contains the [RID](class_rid.md) of the other area. These values can be used with the [PhysicsServer2D](class_physicsserver2d.md).
				**Example:** Get the [CollisionShape2D](class_collisionshape2d.md) node from the shape index:
				

```gdscript
var other_shape_owner = area.shape_find_owner(area_shape_index)
				var other_shape_node = area.shape_owner_get_owner(other_shape_owner)

				var local_shape_owner = shape_find_owner(local_shape_index)
				var local_shape_node = shape_owner_get_owner(local_shape_owner)
```
- **`area_shape_exited(area_rid: RID, area: Area2D, area_shape_index: int, local_shape_index: int)`** — Emitted when a [Shape2D](class_shape2d.md) of the received `area` exits a shape of this area. Requires `monitoring` to be set to `true`.
				See also `area_shape_entered`.
- **`body_entered(body: Node2D)`** — Emitted when the received `body` enters this area. `body` can be a [PhysicsBody2D](class_physicsbody2d.md) or a [TileMap](class_tilemap.md). [TileMap](class_tilemap.md)s are detected if their [TileSet](class_tileset.md) has collision shapes configured. Requires `monitoring` to be set to `true`.
- **`body_exited(body: Node2D)`** — Emitted when the received `body` exits this area. `body` can be a [PhysicsBody2D](class_physicsbody2d.md) or a [TileMap](class_tilemap.md). [TileMap](class_tilemap.md)s are detected if their [TileSet](class_tileset.md) has collision shapes configured. Requires `monitoring` to be set to `true`.
- **`body_shape_entered(body_rid: RID, body: Node2D, body_shape_index: int, local_shape_index: int)`** — Emitted when a [Shape2D](class_shape2d.md) of the received `body` enters a shape of this area. `body` can be a [PhysicsBody2D](class_physicsbody2d.md) or a [TileMap](class_tilemap.md). [TileMap](class_tilemap.md)s are detected if their [TileSet](class_tileset.md) has collision shapes configured. Requires `monitoring` to be set to `true`.
				`local_shape_index` and `body_shape_index` contain indices of the interacting shapes from this area and the interacting body, respectively. `body_rid` contains the [RID](class_rid.md) of the body. These values can be used with the [PhysicsServer2D](class_physicsserver2d.md).
				**Example:** Get the [CollisionShape2D](class_collisionshape2d.md) node from the shape index:
				

```gdscript
var body_shape_owner = body.shape_find_owner(body_shape_index)
				var body_shape_node = body.shape_owner_get_owner(body_shape_owner)

				var local_shape_owner = shape_find_owner(local_shape_index)
				var local_shape_node = shape_owner_get_owner(local_shape_owner)
```
- **`body_shape_exited(body_rid: RID, body: Node2D, body_shape_index: int, local_shape_index: int)`** — Emitted when a [Shape2D](class_shape2d.md) of the received `body` exits a shape of this area. `body` can be a [PhysicsBody2D](class_physicsbody2d.md) or a [TileMap](class_tilemap.md). [TileMap](class_tilemap.md)s are detected if their [TileSet](class_tileset.md) has collision shapes configured. Requires `monitoring` to be set to `true`.
				See also `body_shape_entered`.

## Enumerations & Constants

- [SpaceOverride] `SPACE_OVERRIDE_DISABLED = 0` — This area does not affect gravity/damping.
- [SpaceOverride] `SPACE_OVERRIDE_COMBINE = 1` — This area adds its gravity/damping values to whatever has been calculated so far (in `priority` order).
- [SpaceOverride] `SPACE_OVERRIDE_COMBINE_REPLACE = 2` — This area adds its gravity/damping values to whatever has been calculated so far (in `priority` order), ignoring any lower priority areas.
- [SpaceOverride] `SPACE_OVERRIDE_REPLACE = 3` — This area replaces any gravity/damping, even the defaults, ignoring any lower priority areas.
- [SpaceOverride] `SPACE_OVERRIDE_REPLACE_COMBINE = 4` — This area replaces any gravity/damping calculated so far (in `priority` order), but keeps calculating the rest of the areas.

## Property Descriptions

### `angular_damp` (`float`)

The rate at which objects stop spinning in this area. Represents the angular velocity lost per second.
			See `ProjectSettings.physics/2d/default_angular_damp` for more details about damping.

### `angular_damp_space_override` (`int`)

Override mode for angular damping calculations within this area.

### `audio_bus_name` (`StringName`)

The name of the area's audio bus.

### `audio_bus_override` (`bool`)

If `true`, the area's audio bus overrides the default audio bus.

### `gravity` (`float`)

The area's gravity intensity (in pixels per second squared). This value multiplies the gravity direction. This is useful to alter the force of gravity without altering its direction.

### `gravity_direction` (`Vector2`)

The area's gravity vector (not normalized).

### `gravity_point` (`bool`)

If `true`, gravity is calculated from a point (set via `gravity_point_center`). See also `gravity_space_override`.

### `gravity_point_center` (`Vector2`)

If gravity is a point (see `gravity_point`), this will be the point of attraction.

### `gravity_point_unit_distance` (`float`)

The distance at which the gravity strength is equal to `gravity`. For example, on a planet 100 pixels in radius with a surface gravity of 4.0 px/s², set the `gravity` to 4.0 and the unit distance to 100.0. The gravity will have falloff according to the inverse square law, so in the example, at 200 pixels from the center the gravity will be 1.0 px/s² (twice the distance, 1/4th the gravity), at 50 pixels it will be 16.0 px/s² (half the distance, 4x the gravity), and so on.
			The above is true only when the unit distance is a positive number. When this is set to 0.0, the gravity will be constant regardless of distance.

### `gravity_space_override` (`int`)

Override mode for gravity calculations within this area.

### `linear_damp` (`float`)

The rate at which objects stop moving in this area. Represents the linear velocity lost per second.
			See `ProjectSettings.physics/2d/default_linear_damp` for more details about damping.

### `linear_damp_space_override` (`int`)

Override mode for linear damping calculations within this area.

### `monitorable` (`bool`)

If `true`, other monitoring areas can detect this area.

### `monitoring` (`bool`)

If `true`, the area detects bodies or areas entering and exiting it.

### `priority` (`int`)

The area's priority. Higher priority areas are processed first. The [World2D](class_world2d.md)'s physics is always processed last, after all areas.

## Method Descriptions

### `get_overlapping_areas() const`

Returns a list of intersecting [Area2D](class_area2d.md)s. The overlapping area's `CollisionObject2D.collision_layer` must be part of this area's `CollisionObject2D.collision_mask` in order to be detected.
				For performance reasons (collisions are all processed at the same time) this list is modified once during the physics step, not immediately after objects are moved. Consider using signals instead.

### `get_overlapping_bodies() const`

Returns a list of intersecting [PhysicsBody2D](class_physicsbody2d.md)s and [TileMap](class_tilemap.md)s. The overlapping body's `CollisionObject2D.collision_layer` must be part of this area's `CollisionObject2D.collision_mask` in order to be detected.
				For performance reasons (collisions are all processed at the same time) this list is modified once during the physics step, not immediately after objects are moved. Consider using signals instead.

### `has_overlapping_areas() const`

Returns `true` if intersecting any [Area2D](class_area2d.md)s, otherwise returns `false`. The overlapping area's `CollisionObject2D.collision_layer` must be part of this area's `CollisionObject2D.collision_mask` in order to be detected.
				For performance reasons (collisions are all processed at the same time) the list of overlapping areas is modified once during the physics step, not immediately after objects are moved. Consider using signals instead.

### `has_overlapping_bodies() const`

Returns `true` if intersecting any [PhysicsBody2D](class_physicsbody2d.md)s or [TileMap](class_tilemap.md)s, otherwise returns `false`. The overlapping body's `CollisionObject2D.collision_layer` must be part of this area's `CollisionObject2D.collision_mask` in order to be detected.
				For performance reasons (collisions are all processed at the same time) the list of overlapping bodies is modified once during the physics step, not immediately after objects are moved. Consider using signals instead.

### `overlaps_area(area: Node) const`

Returns `true` if the given [Area2D](class_area2d.md) intersects or overlaps this [Area2D](class_area2d.md), `false` otherwise.
				**Note:** The result of this test is not immediate after moving objects. For performance, the list of overlaps is updated once per frame and before the physics step. Consider using signals instead.

### `overlaps_body(body: Node) const`

Returns `true` if the given physics body intersects or overlaps this [Area2D](class_area2d.md), `false` otherwise.
				**Note:** The result of this test is not immediate after moving objects. For performance, list of overlaps is updated once per frame and before the physics step. Consider using signals instead.
				The `body` argument can either be a [PhysicsBody2D](class_physicsbody2d.md) or a [TileMap](class_tilemap.md) instance. While TileMaps are not physics bodies themselves, they register their tiles with collision shapes as a virtual physics body.

# CPUParticles3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [GeometryInstance3D](class_geometryinstance3d.md)

**A CPU-based 3D particle emitter.**

## Description

CPU-based 3D particle node used to create a variety of particle systems and effects.
		See also [GPUParticles3D](class_gpuparticles3d.md), which provides the same functionality with hardware acceleration, but may not run on older devices.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `amount` | `8` |
| [Curve](class_curve.md) | `angle_curve` | `—` |
| [float](class_float.md) | `angle_max` | `0.0` |
| [float](class_float.md) | `angle_min` | `0.0` |
| [Curve](class_curve.md) | `angular_velocity_curve` | `—` |
| [float](class_float.md) | `angular_velocity_max` | `0.0` |
| [float](class_float.md) | `angular_velocity_min` | `0.0` |
| [Curve](class_curve.md) | `anim_offset_curve` | `—` |
| [float](class_float.md) | `anim_offset_max` | `0.0` |
| [float](class_float.md) | `anim_offset_min` | `0.0` |
| [Curve](class_curve.md) | `anim_speed_curve` | `—` |
| [float](class_float.md) | `anim_speed_max` | `0.0` |
| [float](class_float.md) | `anim_speed_min` | `0.0` |
| [Color](class_color.md) | `color` | `Color(1, 1, 1, 1)` |
| [Gradient](class_gradient.md) | `color_initial_ramp` | `—` |
| [Gradient](class_gradient.md) | `color_ramp` | `—` |
| [Curve](class_curve.md) | `damping_curve` | `—` |
| [float](class_float.md) | `damping_max` | `0.0` |
| [float](class_float.md) | `damping_min` | `0.0` |
| [Vector3](class_vector3.md) | `direction` | `Vector3(1, 0, 0)` |
| [int](class_int.md) | `draw_order` | `0` |
| [Vector3](class_vector3.md) | `emission_box_extents` | `—` |
| [PackedColorArray](class_packedcolorarray.md) | `emission_colors` | `PackedColorArray()` |
| [PackedVector3Array](class_packedvector3array.md) | `emission_normals` | `—` |
| [PackedVector3Array](class_packedvector3array.md) | `emission_points` | `—` |
| [Vector3](class_vector3.md) | `emission_ring_axis` | `—` |
| [float](class_float.md) | `emission_ring_cone_angle` | `—` |
| [float](class_float.md) | `emission_ring_height` | `—` |
| [float](class_float.md) | `emission_ring_inner_radius` | `—` |
| [float](class_float.md) | `emission_ring_radius` | `—` |
| [int](class_int.md) | `emission_shape` | `0` |
| [float](class_float.md) | `emission_sphere_radius` | `—` |
| [bool](class_bool.md) | `emitting` | `true` |
| [float](class_float.md) | `explosiveness` | `0.0` |
| [int](class_int.md) | `fixed_fps` | `0` |
| [float](class_float.md) | `flatness` | `0.0` |
| [bool](class_bool.md) | `fract_delta` | `true` |
| [Vector3](class_vector3.md) | `gravity` | `Vector3(0, -9.8, 0)` |
| [Curve](class_curve.md) | `hue_variation_curve` | `—` |
| [float](class_float.md) | `hue_variation_max` | `0.0` |
| [float](class_float.md) | `hue_variation_min` | `0.0` |
| [float](class_float.md) | `initial_velocity_max` | `0.0` |
| [float](class_float.md) | `initial_velocity_min` | `0.0` |
| [float](class_float.md) | `lifetime` | `1.0` |
| [float](class_float.md) | `lifetime_randomness` | `0.0` |
| [Curve](class_curve.md) | `linear_accel_curve` | `—` |
| [float](class_float.md) | `linear_accel_max` | `0.0` |
| [float](class_float.md) | `linear_accel_min` | `0.0` |
| [bool](class_bool.md) | `local_coords` | `false` |
| [Mesh](class_mesh.md) | `mesh` | `—` |
| [bool](class_bool.md) | `one_shot` | `false` |
| [Curve](class_curve.md) | `orbit_velocity_curve` | `—` |
| [float](class_float.md) | `orbit_velocity_max` | `—` |
| [float](class_float.md) | `orbit_velocity_min` | `—` |
| [bool](class_bool.md) | `particle_flag_align_y` | `false` |
| [bool](class_bool.md) | `particle_flag_disable_z` | `false` |
| [bool](class_bool.md) | `particle_flag_rotate_y` | `false` |
| [float](class_float.md) | `preprocess` | `0.0` |
| [Curve](class_curve.md) | `radial_accel_curve` | `—` |
| [float](class_float.md) | `radial_accel_max` | `0.0` |
| [float](class_float.md) | `radial_accel_min` | `0.0` |
| [float](class_float.md) | `randomness` | `0.0` |
| [Curve](class_curve.md) | `scale_amount_curve` | `—` |
| [float](class_float.md) | `scale_amount_max` | `1.0` |
| [float](class_float.md) | `scale_amount_min` | `1.0` |
| [Curve](class_curve.md) | `scale_curve_x` | `—` |
| [Curve](class_curve.md) | `scale_curve_y` | `—` |
| [Curve](class_curve.md) | `scale_curve_z` | `—` |
| [int](class_int.md) | `seed` | `0` |
| [float](class_float.md) | `speed_scale` | `1.0` |
| [bool](class_bool.md) | `split_scale` | `false` |
| [float](class_float.md) | `spread` | `45.0` |
| [Curve](class_curve.md) | `tangential_accel_curve` | `—` |
| [float](class_float.md) | `tangential_accel_max` | `0.0` |
| [float](class_float.md) | `tangential_accel_min` | `0.0` |
| [bool](class_bool.md) | `use_fixed_seed` | `false` |
| [AABB](class_aabb.md) | `visibility_aabb` | `AABB(0, 0, 0, 0, 0, 0)` |

## Methods

| Return | Signature |
| :--- | :--- |
| [AABB](class_aabb.md) | `capture_aabb() const` |
| `void` | `convert_from_particles(particles: Node)` |
| [Curve](class_curve.md) | `get_param_curve(param: int) const` |
| [float](class_float.md) | `get_param_max(param: int) const` |
| [float](class_float.md) | `get_param_min(param: int) const` |
| [bool](class_bool.md) | `get_particle_flag(particle_flag: int) const` |
| `void` | `request_particles_process(process_time: float, process_time_residual: float = 0.0)` |
| `void` | `restart(keep_seed: bool = false)` |
| `void` | `set_param_curve(param: int, curve: Curve)` |
| `void` | `set_param_max(param: int, value: float)` |
| `void` | `set_param_min(param: int, value: float)` |
| `void` | `set_particle_flag(particle_flag: int, enable: bool)` |

## Signals

- **`finished()`** — Emitted when all active particles have finished processing. When `one_shot` is disabled, particles will process continuously, so this is never emitted.

## Enumerations & Constants

- [DrawOrder] `DRAW_ORDER_INDEX = 0` — Particles are drawn in the order emitted.
- [DrawOrder] `DRAW_ORDER_LIFETIME = 1` — Particles are drawn in order of remaining lifetime. In other words, the particle with the highest lifetime is drawn at the front.
- [DrawOrder] `DRAW_ORDER_VIEW_DEPTH = 2` — Particles are drawn in order of depth.
- [Parameter] `PARAM_INITIAL_LINEAR_VELOCITY = 0` — Use with `set_param_min`, `set_param_max`, and `set_param_curve` to set initial velocity properties.
- [Parameter] `PARAM_ANGULAR_VELOCITY = 1` — Use with `set_param_min`, `set_param_max`, and `set_param_curve` to set angular velocity properties.
- [Parameter] `PARAM_ORBIT_VELOCITY = 2` — Use with `set_param_min`, `set_param_max`, and `set_param_curve` to set orbital velocity properties.
- [Parameter] `PARAM_LINEAR_ACCEL = 3` — Use with `set_param_min`, `set_param_max`, and `set_param_curve` to set linear acceleration properties.
- [Parameter] `PARAM_RADIAL_ACCEL = 4` — Use with `set_param_min`, `set_param_max`, and `set_param_curve` to set radial acceleration properties.
- [Parameter] `PARAM_TANGENTIAL_ACCEL = 5` — Use with `set_param_min`, `set_param_max`, and `set_param_curve` to set tangential acceleration properties.
- [Parameter] `PARAM_DAMPING = 6` — Use with `set_param_min`, `set_param_max`, and `set_param_curve` to set damping properties.
- [Parameter] `PARAM_ANGLE = 7` — Use with `set_param_min`, `set_param_max`, and `set_param_curve` to set angle properties.
- [Parameter] `PARAM_SCALE = 8` — Use with `set_param_min`, `set_param_max`, and `set_param_curve` to set scale properties.
- [Parameter] `PARAM_HUE_VARIATION = 9` — Use with `set_param_min`, `set_param_max`, and `set_param_curve` to set hue variation properties.
- [Parameter] `PARAM_ANIM_SPEED = 10` — Use with `set_param_min`, `set_param_max`, and `set_param_curve` to set animation speed properties.
- [Parameter] `PARAM_ANIM_OFFSET = 11` — Use with `set_param_min`, `set_param_max`, and `set_param_curve` to set animation offset properties.
- [Parameter] `PARAM_MAX = 12` — Represents the size of the `Parameter` enum.
- [ParticleFlags] `PARTICLE_FLAG_ALIGN_Y_TO_VELOCITY = 0` — Use with `set_particle_flag` to set `particle_flag_align_y`.
- [ParticleFlags] `PARTICLE_FLAG_ROTATE_Y = 1` — Use with `set_particle_flag` to set `particle_flag_rotate_y`.
- [ParticleFlags] `PARTICLE_FLAG_DISABLE_Z = 2` — Use with `set_particle_flag` to set `particle_flag_disable_z`.
- [ParticleFlags] `PARTICLE_FLAG_MAX = 3` — Represents the size of the `ParticleFlags` enum.
- [EmissionShape] `EMISSION_SHAPE_POINT = 0` — All particles will be emitted from a single point.
- [EmissionShape] `EMISSION_SHAPE_SPHERE = 1` — Particles will be emitted in the volume of a sphere.
- [EmissionShape] `EMISSION_SHAPE_SPHERE_SURFACE = 2` — Particles will be emitted on the surface of a sphere.
- [EmissionShape] `EMISSION_SHAPE_BOX = 3` — Particles will be emitted in the volume of a box.
- [EmissionShape] `EMISSION_SHAPE_POINTS = 4` — Particles will be emitted at a position chosen randomly among `emission_points`. Particle color will be modulated by `emission_colors`.
- [EmissionShape] `EMISSION_SHAPE_DIRECTED_POINTS = 5` — Particles will be emitted at a position chosen randomly among `emission_points`. Particle velocity and rotation will be set based on `emission_normals`. Particle color will be modulated by `emission_colors`.
- [EmissionShape] `EMISSION_SHAPE_RING = 6` — Particles will be emitted in a ring or cylinder.
- [EmissionShape] `EMISSION_SHAPE_MAX = 7` — Represents the size of the `EmissionShape` enum.

## Property Descriptions

### `amount` (`int`)

Number of particles emitted in one emission cycle.

### `angle_curve` (`Curve`)

Each particle's rotation will be animated along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `angle_max` (`float`)

Maximum angle.

### `angle_min` (`float`)

Minimum angle.

### `angular_velocity_curve` (`Curve`)

Each particle's angular velocity (rotation speed) will vary along this [Curve](class_curve.md) over its lifetime. Should be a unit [Curve](class_curve.md).

### `angular_velocity_max` (`float`)

Maximum initial angular velocity (rotation speed) applied to each particle in *degrees* per second.

### `angular_velocity_min` (`float`)

Minimum initial angular velocity (rotation speed) applied to each particle in *degrees* per second.

### `anim_offset_curve` (`Curve`)

Each particle's animation offset will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `anim_offset_max` (`float`)

Maximum animation offset.

### `anim_offset_min` (`float`)

Minimum animation offset.

### `anim_speed_curve` (`Curve`)

Each particle's animation speed will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `anim_speed_max` (`float`)

Maximum particle animation speed.

### `anim_speed_min` (`float`)

Minimum particle animation speed.

### `color` (`Color`)

Each particle's initial color.
			**Note:** `color` multiplies the particle mesh's vertex colors. To have a visible effect on a [BaseMaterial3D](class_basematerial3d.md), `BaseMaterial3D.vertex_color_use_as_albedo` *must* be `true`. For a [ShaderMaterial](class_shadermaterial.md), `ALBEDO *= COLOR.rgb;` must be inserted in the shader's `fragment()` function. Otherwise, `color` will have no visible effect.

### `color_initial_ramp` (`Gradient`)

Each particle's initial color will vary along this [Gradient](class_gradient.md) (multiplied with `color`).
			**Note:** `color_initial_ramp` multiplies the particle mesh's vertex colors. To have a visible effect on a [BaseMaterial3D](class_basematerial3d.md), `BaseMaterial3D.vertex_color_use_as_albedo` *must* be `true`. For a [ShaderMaterial](class_shadermaterial.md), `ALBEDO *= COLOR.rgb;` must be inserted in the shader's `fragment()` function. Otherwise, `color_initial_ramp` will have no visible effect.

### `color_ramp` (`Gradient`)

Each particle's color will vary along this [Gradient](class_gradient.md) over its lifetime (multiplied with `color`).
			**Note:** `color_ramp` multiplies the particle mesh's vertex colors. To have a visible effect on a [BaseMaterial3D](class_basematerial3d.md), `BaseMaterial3D.vertex_color_use_as_albedo` *must* be `true`. For a [ShaderMaterial](class_shadermaterial.md), `ALBEDO *= COLOR.rgb;` must be inserted in the shader's `fragment()` function. Otherwise, `color_ramp` will have no visible effect.

### `damping_curve` (`Curve`)

Damping will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `damping_max` (`float`)

Maximum damping.

### `damping_min` (`float`)

Minimum damping.

### `direction` (`Vector3`)

Unit vector specifying the particles' emission direction.

### `draw_order` (`int`)

Particle draw order.

### `emission_box_extents` (`Vector3`)

The rectangle's extents if `emission_shape` is set to `EMISSION_SHAPE_BOX`.

### `emission_colors` (`PackedColorArray`)

Sets the [Color](class_color.md)s to modulate particles by when using `EMISSION_SHAPE_POINTS` or `EMISSION_SHAPE_DIRECTED_POINTS`.
			**Note:** `emission_colors` multiplies the particle mesh's vertex colors. To have a visible effect on a [BaseMaterial3D](class_basematerial3d.md), `BaseMaterial3D.vertex_color_use_as_albedo` *must* be `true`. For a [ShaderMaterial](class_shadermaterial.md), `ALBEDO *= COLOR.rgb;` must be inserted in the shader's `fragment()` function. Otherwise, `emission_colors` will have no visible effect.

### `emission_normals` (`PackedVector3Array`)

Sets the direction the particles will be emitted in when using `EMISSION_SHAPE_DIRECTED_POINTS`.

### `emission_points` (`PackedVector3Array`)

Sets the initial positions to spawn particles when using `EMISSION_SHAPE_POINTS` or `EMISSION_SHAPE_DIRECTED_POINTS`.

### `emission_ring_axis` (`Vector3`)

The axis of the ring when using the emitter `EMISSION_SHAPE_RING`.

### `emission_ring_cone_angle` (`float`)

The angle of the cone when using the emitter `EMISSION_SHAPE_RING`. The default angle of 90 degrees results in a ring, while an angle of 0 degrees results in a cone. Intermediate values will result in a ring where one end is larger than the other.
			**Note:** Depending on `emission_ring_height`, the angle may be clamped if the ring's end is reached to form a perfect cone.

### `emission_ring_height` (`float`)

The height of the ring when using the emitter `EMISSION_SHAPE_RING`.

### `emission_ring_inner_radius` (`float`)

The inner radius of the ring when using the emitter `EMISSION_SHAPE_RING`.

### `emission_ring_radius` (`float`)

The radius of the ring when using the emitter `EMISSION_SHAPE_RING`.

### `emission_shape` (`int`)

Particles will be emitted inside this region.

### `emission_sphere_radius` (`float`)

The sphere's radius if `EmissionShape` is set to `EMISSION_SHAPE_SPHERE`.

### `emitting` (`bool`)

If `true`, particles are being emitted. `emitting` can be used to start and stop particles from emitting. However, if `one_shot` is `true` setting `emitting` to `true` will not restart the emission cycle until after all active particles finish processing. You can use the `finished` signal to be notified once all active particles finish processing.

### `explosiveness` (`float`)

How rapidly particles in an emission cycle are emitted. If greater than `0`, there will be a gap in emissions before the next cycle begins.

### `fixed_fps` (`int`)

The particle system's frame rate is fixed to a value. For example, changing the value to 2 will make the particles render at 2 frames per second. Note this does not slow down the particle system itself.

### `flatness` (`float`)

Amount of `spread` in Y/Z plane. A value of `1` restricts particles to X/Z plane.

### `fract_delta` (`bool`)

If `true`, results in fractional delta calculation which has a smoother particles display effect.

### `gravity` (`Vector3`)

Gravity applied to every particle.

### `hue_variation_curve` (`Curve`)

Each particle's hue will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `hue_variation_max` (`float`)

Maximum hue variation.

### `hue_variation_min` (`float`)

Minimum hue variation.

### `initial_velocity_max` (`float`)

Maximum value of the initial velocity.

### `initial_velocity_min` (`float`)

Minimum value of the initial velocity.

### `lifetime` (`float`)

Amount of time each particle will exist.

### `lifetime_randomness` (`float`)

Particle lifetime randomness ratio.

### `linear_accel_curve` (`Curve`)

Each particle's linear acceleration will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `linear_accel_max` (`float`)

Maximum linear acceleration.

### `linear_accel_min` (`float`)

Minimum linear acceleration.

### `local_coords` (`bool`)

If `true`, particles use the parent node's coordinate space (known as local coordinates). This will cause particles to move and rotate along the [CPUParticles3D](class_cpuparticles3d.md) node (and its parents) when it is moved or rotated. If `false`, particles use global coordinates; they will not move or rotate along the [CPUParticles3D](class_cpuparticles3d.md) node (and its parents) when it is moved or rotated.

### `mesh` (`Mesh`)

The [Mesh](class_mesh.md) used for each particle. If `null`, particles will be spheres.

### `one_shot` (`bool`)

If `true`, only one emission cycle occurs. If set `true` during a cycle, emission will stop at the cycle's end.

### `orbit_velocity_curve` (`Curve`)

Each particle's orbital velocity will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `orbit_velocity_max` (`float`)

Maximum orbit velocity.

### `orbit_velocity_min` (`float`)

Minimum orbit velocity.

### `particle_flag_align_y` (`bool`)

Align Y axis of particle with the direction of its velocity.

### `particle_flag_disable_z` (`bool`)

If `true`, particles will not move on the Z axis.

### `particle_flag_rotate_y` (`bool`)

If `true`, particles rotate around Y axis by `angle_min`.

### `preprocess` (`float`)

Particle system starts as if it had already run for this many seconds.

### `radial_accel_curve` (`Curve`)

Each particle's radial acceleration will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `radial_accel_max` (`float`)

Maximum radial acceleration.

### `radial_accel_min` (`float`)

Minimum radial acceleration.

### `randomness` (`float`)

Emission lifetime randomness ratio.

### `scale_amount_curve` (`Curve`)

Each particle's scale will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `scale_amount_max` (`float`)

Maximum scale.

### `scale_amount_min` (`float`)

Minimum scale.

### `scale_curve_x` (`Curve`)

Curve for the scale over life, along the x axis.

### `scale_curve_y` (`Curve`)

Curve for the scale over life, along the y axis.

### `scale_curve_z` (`Curve`)

Curve for the scale over life, along the z axis.

### `seed` (`int`)

Sets the random seed used by the particle system. Only effective if `use_fixed_seed` is `true`.

### `speed_scale` (`float`)

Particle system's running speed scaling ratio. A value of `0` can be used to pause the particles.

### `split_scale` (`bool`)

If set to `true`, three different scale curves can be specified, one per scale axis.

### `spread` (`float`)

Each particle's initial direction range from `+spread` to `-spread` degrees. Applied to X/Z plane and Y/Z planes.

### `tangential_accel_curve` (`Curve`)

Each particle's tangential acceleration will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `tangential_accel_max` (`float`)

Maximum tangent acceleration.

### `tangential_accel_min` (`float`)

Minimum tangent acceleration.

### `use_fixed_seed` (`bool`)

If `true`, particles will use the same seed for every simulation using the seed defined in `seed`. This is useful for situations where the visual outcome should be consistent across replays, for example when using Movie Maker mode.

### `visibility_aabb` (`AABB`)

The [AABB](class_aabb.md) that determines the node's region which needs to be visible on screen for the particle system to be active.
			Grow the box if particles suddenly appear/disappear when the node enters/exits the screen. The [AABB](class_aabb.md) can be grown via code or with the **Particles → Generate AABB** editor tool.

## Method Descriptions

### `capture_aabb() const`

Returns the axis-aligned bounding box that contains all the particles that are active in the current frame.

### `convert_from_particles(particles: Node)`

Sets this node's properties to match a given [GPUParticles3D](class_gpuparticles3d.md) node with an assigned [ParticleProcessMaterial](class_particleprocessmaterial.md).

### `get_param_curve(param: int) const`

Returns the [Curve](class_curve.md) of the parameter specified by `Parameter`.

### `get_param_max(param: int) const`

Returns the maximum value range for the given parameter.

### `get_param_min(param: int) const`

Returns the minimum value range for the given parameter.

### `get_particle_flag(particle_flag: int) const`

Returns the enabled state of the given particle flag.

### `request_particles_process(process_time: float, process_time_residual: float = 0.0)`

Requests the particles to process for extra process time during a single frame.
				`process_time` defines the time that the particles will process while emitting is on. `process_time_residual` defines the time that particles will process with emitting turned off for the simulation. When combined with `speed_scale` set to `0.0`, this is useful to be able to seek a particle system timeline.

### `restart(keep_seed: bool = false)`

Restarts the particle emitter.
				If `keep_seed` is `true`, the current random seed will be preserved. Useful for seeking and playback.

### `set_param_curve(param: int, curve: Curve)`

Sets the [Curve](class_curve.md) of the parameter specified by `Parameter`. Should be a unit [Curve](class_curve.md).

### `set_param_max(param: int, value: float)`

Sets the maximum value for the given parameter.

### `set_param_min(param: int, value: float)`

Sets the minimum value for the given parameter.

### `set_particle_flag(particle_flag: int, enable: bool)`

Enables or disables the given particle flag.

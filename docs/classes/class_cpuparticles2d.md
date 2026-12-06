# CPUParticles2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**A CPU-based 2D particle emitter.**

## Description

CPU-based 2D particle node used to create a variety of particle systems and effects.
		See also [GPUParticles2D](class_gpuparticles2d.md), which provides the same functionality with hardware acceleration, but may not run on older devices.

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
| [Vector2](class_vector2.md) | `direction` | `Vector2(1, 0)` |
| [int](class_int.md) | `draw_order` | `0` |
| [PackedColorArray](class_packedcolorarray.md) | `emission_colors` | `—` |
| [PackedVector2Array](class_packedvector2array.md) | `emission_normals` | `—` |
| [PackedVector2Array](class_packedvector2array.md) | `emission_points` | `—` |
| [Vector2](class_vector2.md) | `emission_rect_extents` | `—` |
| [float](class_float.md) | `emission_ring_inner_radius` | `—` |
| [float](class_float.md) | `emission_ring_radius` | `—` |
| [int](class_int.md) | `emission_shape` | `0` |
| [float](class_float.md) | `emission_sphere_radius` | `—` |
| [bool](class_bool.md) | `emitting` | `true` |
| [float](class_float.md) | `explosiveness` | `0.0` |
| [int](class_int.md) | `fixed_fps` | `0` |
| [bool](class_bool.md) | `fract_delta` | `true` |
| [Vector2](class_vector2.md) | `gravity` | `Vector2(0, 980)` |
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
| [bool](class_bool.md) | `one_shot` | `false` |
| [Curve](class_curve.md) | `orbit_velocity_curve` | `—` |
| [float](class_float.md) | `orbit_velocity_max` | `0.0` |
| [float](class_float.md) | `orbit_velocity_min` | `0.0` |
| [bool](class_bool.md) | `particle_flag_align_y` | `false` |
| [int](class_int.md) | `physics_interpolation_mode` | `2` |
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
| [int](class_int.md) | `seed` | `0` |
| [float](class_float.md) | `speed_scale` | `1.0` |
| [bool](class_bool.md) | `split_scale` | `false` |
| [float](class_float.md) | `spread` | `45.0` |
| [Curve](class_curve.md) | `tangential_accel_curve` | `—` |
| [float](class_float.md) | `tangential_accel_max` | `0.0` |
| [float](class_float.md) | `tangential_accel_min` | `0.0` |
| [Texture2D](class_texture2d.md) | `texture` | `—` |
| [bool](class_bool.md) | `use_fixed_seed` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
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
- [ParticleFlags] `PARTICLE_FLAG_ROTATE_Y = 1` — Present for consistency with 3D particle nodes, not used in 2D.
- [ParticleFlags] `PARTICLE_FLAG_DISABLE_Z = 2` — Present for consistency with 3D particle nodes, not used in 2D.
- [ParticleFlags] `PARTICLE_FLAG_MAX = 3` — Represents the size of the `ParticleFlags` enum.
- [EmissionShape] `EMISSION_SHAPE_POINT = 0` — All particles will be emitted from a single point.
- [EmissionShape] `EMISSION_SHAPE_SPHERE = 1` — Particles will be emitted in the volume of a sphere flattened to two dimensions.
- [EmissionShape] `EMISSION_SHAPE_SPHERE_SURFACE = 2` — Particles will be emitted on the surface of a sphere flattened to two dimensions.
- [EmissionShape] `EMISSION_SHAPE_RECTANGLE = 3` — Particles will be emitted in the area of a rectangle.
- [EmissionShape] `EMISSION_SHAPE_POINTS = 4` — Particles will be emitted at a position chosen randomly among `emission_points`. Particle color will be modulated by `emission_colors`.
- [EmissionShape] `EMISSION_SHAPE_DIRECTED_POINTS = 5` — Particles will be emitted at a position chosen randomly among `emission_points`. Particle velocity and rotation will be set based on `emission_normals`. Particle color will be modulated by `emission_colors`.
- [EmissionShape] `EMISSION_SHAPE_RING = 6` — Particles will be emitted in the area of a ring parameterized by its outer and inner radius.
- [EmissionShape] `EMISSION_SHAPE_MAX = 7` — Represents the size of the `EmissionShape` enum.

## Property Descriptions

### `amount` (`int`)

Number of particles emitted in one emission cycle.

### `angle_curve` (`Curve`)

Each particle's rotation will be animated along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `angle_max` (`float`)

Maximum initial rotation applied to each particle, in degrees.

### `angle_min` (`float`)

Minimum equivalent of `angle_max`.

### `angular_velocity_curve` (`Curve`)

Each particle's angular velocity will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `angular_velocity_max` (`float`)

Maximum initial angular velocity (rotation speed) applied to each particle in *degrees* per second.

### `angular_velocity_min` (`float`)

Minimum equivalent of `angular_velocity_max`.

### `anim_offset_curve` (`Curve`)

Each particle's animation offset will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `anim_offset_max` (`float`)

Maximum animation offset that corresponds to frame index in the texture. `0` is the first frame, `1` is the last one. See `CanvasItemMaterial.particles_animation`.

### `anim_offset_min` (`float`)

Minimum equivalent of `anim_offset_max`.

### `anim_speed_curve` (`Curve`)

Each particle's animation speed will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `anim_speed_max` (`float`)

Maximum particle animation speed. Animation speed of `1` means that the particles will make full `0` to `1` offset cycle during lifetime, `2` means `2` cycles etc.
			With animation speed greater than `1`, remember to enable `CanvasItemMaterial.particles_anim_loop` property if you want the animation to repeat.

### `anim_speed_min` (`float`)

Minimum equivalent of `anim_speed_max`.

### `color` (`Color`)

Each particle's initial color. If `texture` is defined, it will be multiplied by this color.

### `color_initial_ramp` (`Gradient`)

Each particle's initial color will vary along this [Gradient](class_gradient.md) (multiplied with `color`).

### `color_ramp` (`Gradient`)

Each particle's color will vary along this [Gradient](class_gradient.md) over its lifetime (multiplied with `color`).

### `damping_curve` (`Curve`)

Damping will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `damping_max` (`float`)

The maximum rate at which particles lose velocity. For example value of `100` means that the particle will go from `100` velocity to `0` in `1` second.

### `damping_min` (`float`)

Minimum equivalent of `damping_max`.

### `direction` (`Vector2`)

Unit vector specifying the particles' emission direction.

### `draw_order` (`int`)

Particle draw order.

### `emission_colors` (`PackedColorArray`)

Sets the [Color](class_color.md)s to modulate particles by when using `EMISSION_SHAPE_POINTS` or `EMISSION_SHAPE_DIRECTED_POINTS`.

### `emission_normals` (`PackedVector2Array`)

Sets the direction the particles will be emitted in when using `EMISSION_SHAPE_DIRECTED_POINTS`.

### `emission_points` (`PackedVector2Array`)

Sets the initial positions to spawn particles when using `EMISSION_SHAPE_POINTS` or `EMISSION_SHAPE_DIRECTED_POINTS`.

### `emission_rect_extents` (`Vector2`)

The rectangle's extents if `emission_shape` is set to `EMISSION_SHAPE_RECTANGLE`.

### `emission_ring_inner_radius` (`float`)

The ring's inner radius if `emission_shape` is set to `EMISSION_SHAPE_RING`.

### `emission_ring_radius` (`float`)

The ring's outer radius if `emission_shape` is set to `EMISSION_SHAPE_RING`.

### `emission_shape` (`int`)

Particles will be emitted inside this region.

### `emission_sphere_radius` (`float`)

The sphere's radius if `emission_shape` is set to `EMISSION_SHAPE_SPHERE`.

### `emitting` (`bool`)

If `true`, particles are being emitted. `emitting` can be used to start and stop particles from emitting. However, if `one_shot` is `true` setting `emitting` to `true` will not restart the emission cycle until after all active particles finish processing. You can use the `finished` signal to be notified once all active particles finish processing.

### `explosiveness` (`float`)

How rapidly particles in an emission cycle are emitted. If greater than `0`, there will be a gap in emissions before the next cycle begins.

### `fixed_fps` (`int`)

The particle system's frame rate is fixed to a value. For example, changing the value to 2 will make the particles render at 2 frames per second. Note this does not slow down the simulation of the particle system itself.

### `fract_delta` (`bool`)

If `true`, results in fractional delta calculation which has a smoother particles display effect.

### `gravity` (`Vector2`)

Gravity applied to every particle.

### `hue_variation_curve` (`Curve`)

Each particle's hue will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `hue_variation_max` (`float`)

Maximum initial hue variation applied to each particle. It will shift the particle color's hue.

### `hue_variation_min` (`float`)

Minimum equivalent of `hue_variation_max`.

### `initial_velocity_max` (`float`)

Maximum initial velocity magnitude for each particle. Direction comes from `direction` and `spread`.

### `initial_velocity_min` (`float`)

Minimum equivalent of `initial_velocity_max`.

### `lifetime` (`float`)

Amount of time each particle will exist.

### `lifetime_randomness` (`float`)

Particle lifetime randomness ratio.

### `linear_accel_curve` (`Curve`)

Each particle's linear acceleration will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `linear_accel_max` (`float`)

Maximum linear acceleration applied to each particle in the direction of motion.

### `linear_accel_min` (`float`)

Minimum equivalent of `linear_accel_max`.

### `local_coords` (`bool`)

If `true`, particles use the parent node's coordinate space (known as local coordinates). This will cause particles to move and rotate along the [CPUParticles2D](class_cpuparticles2d.md) node (and its parents) when it is moved or rotated. If `false`, particles use global coordinates; they will not move or rotate along the [CPUParticles2D](class_cpuparticles2d.md) node (and its parents) when it is moved or rotated.

### `one_shot` (`bool`)

If `true`, only one emission cycle occurs. If set `true` during a cycle, emission will stop at the cycle's end.

### `orbit_velocity_curve` (`Curve`)

Each particle's orbital velocity will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `orbit_velocity_max` (`float`)

Maximum orbital velocity applied to each particle. Makes the particles circle around origin. Specified in number of full rotations around origin per second.

### `orbit_velocity_min` (`float`)

Minimum equivalent of `orbit_velocity_max`.

### `particle_flag_align_y` (`bool`)

Align Y axis of particle with the direction of its velocity.

### `preprocess` (`float`)

Particle system starts as if it had already run for this many seconds.

### `radial_accel_curve` (`Curve`)

Each particle's radial acceleration will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `radial_accel_max` (`float`)

Maximum radial acceleration applied to each particle. Makes particle accelerate away from the origin or towards it if negative.

### `radial_accel_min` (`float`)

Minimum equivalent of `radial_accel_max`.

### `randomness` (`float`)

Emission lifetime randomness ratio.

### `scale_amount_curve` (`Curve`)

Each particle's scale will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `scale_amount_max` (`float`)

Maximum initial scale applied to each particle.

### `scale_amount_min` (`float`)

Minimum equivalent of `scale_amount_max`.

### `scale_curve_x` (`Curve`)

Each particle's horizontal scale will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).
			`split_scale` must be enabled.

### `scale_curve_y` (`Curve`)

Each particle's vertical scale will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).
			`split_scale` must be enabled.

### `seed` (`int`)

Sets the random seed used by the particle system. Only effective if `use_fixed_seed` is `true`.

### `speed_scale` (`float`)

Particle system's running speed scaling ratio. A value of `0` can be used to pause the particles.

### `split_scale` (`bool`)

If `true`, the scale curve will be split into x and y components. See `scale_curve_x` and `scale_curve_y`.

### `spread` (`float`)

Each particle's initial direction range from `+spread` to `-spread` degrees.

### `tangential_accel_curve` (`Curve`)

Each particle's tangential acceleration will vary along this [Curve](class_curve.md). Should be a unit [Curve](class_curve.md).

### `tangential_accel_max` (`float`)

Maximum tangential acceleration applied to each particle. Tangential acceleration is perpendicular to the particle's velocity giving the particles a swirling motion.

### `tangential_accel_min` (`float`)

Minimum equivalent of `tangential_accel_max`.

### `texture` (`Texture2D`)

Particle texture. If `null`, particles will be squares.

### `use_fixed_seed` (`bool`)

If `true`, particles will use the same seed for every simulation using the seed defined in `seed`. This is useful for situations where the visual outcome should be consistent across replays, for example when using Movie Maker mode.

## Method Descriptions

### `convert_from_particles(particles: Node)`

Sets this node's properties to match a given [GPUParticles2D](class_gpuparticles2d.md) node with an assigned [ParticleProcessMaterial](class_particleprocessmaterial.md).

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

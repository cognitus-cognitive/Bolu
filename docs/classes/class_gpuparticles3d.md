# GPUParticles3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [GeometryInstance3D](class_geometryinstance3d.md)

**A 3D particle emitter.**

## Description

3D particle node used to create a variety of particle systems and effects. [GPUParticles3D](class_gpuparticles3d.md) features an emitter that generates some number of particles at a given rate.
		Use `process_material` to add a [ParticleProcessMaterial](class_particleprocessmaterial.md) to configure particle appearance and behavior. Alternatively, you can add a [ShaderMaterial](class_shadermaterial.md) which will be applied to all particles.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `amount` | `8` |
| [float](class_float.md) | `amount_ratio` | `1.0` |
| [float](class_float.md) | `collision_base_size` | `0.01` |
| [int](class_int.md) | `draw_order` | `0` |
| [Mesh](class_mesh.md) | `draw_pass_1` | `—` |
| [Mesh](class_mesh.md) | `draw_pass_2` | `—` |
| [Mesh](class_mesh.md) | `draw_pass_3` | `—` |
| [Mesh](class_mesh.md) | `draw_pass_4` | `—` |
| [int](class_int.md) | `draw_passes` | `1` |
| [Skin](class_skin.md) | `draw_skin` | `—` |
| [bool](class_bool.md) | `emitting` | `true` |
| [float](class_float.md) | `explosiveness` | `0.0` |
| [int](class_int.md) | `fixed_fps` | `30` |
| [bool](class_bool.md) | `fract_delta` | `true` |
| [float](class_float.md) | `interp_to_end` | `0.0` |
| [bool](class_bool.md) | `interpolate` | `true` |
| [float](class_float.md) | `lifetime` | `1.0` |
| [bool](class_bool.md) | `local_coords` | `false` |
| [bool](class_bool.md) | `one_shot` | `false` |
| [float](class_float.md) | `preprocess` | `0.0` |
| [Material](class_material.md) | `process_material` | `—` |
| [float](class_float.md) | `randomness` | `0.0` |
| [int](class_int.md) | `seed` | `0` |
| [float](class_float.md) | `speed_scale` | `1.0` |
| [NodePath](class_nodepath.md) | `sub_emitter` | `NodePath("")` |
| [bool](class_bool.md) | `trail_enabled` | `false` |
| [float](class_float.md) | `trail_lifetime` | `0.3` |
| [int](class_int.md) | `transform_align` | `0` |
| [int](class_int.md) | `transform_align_axis` | `—` |
| [int](class_int.md) | `transform_align_channel_filter` | `—` |
| [bool](class_bool.md) | `use_fixed_seed` | `false` |
| [AABB](class_aabb.md) | `visibility_aabb` | `AABB(-4, -4, -4, 8, 8, 8)` |

## Methods

| Return | Signature |
| :--- | :--- |
| [AABB](class_aabb.md) | `capture_aabb() const` |
| `void` | `convert_from_particles(particles: Node)` |
| `void` | `emit_particle(xform: Transform3D, velocity: Vector3, color: Color, custom: Color, flags: int)` |
| [Mesh](class_mesh.md) | `get_draw_pass_mesh(pass: int) const` |
| `void` | `request_particles_process(process_time: float, process_time_residual: float = 0.0)` |
| `void` | `restart(keep_seed: bool = false)` |
| `void` | `set_draw_pass_mesh(pass: int, mesh: Mesh)` |

## Signals

- **`finished()`** — Emitted when all active particles have finished processing. To immediately restart the emission cycle, call `restart`.
				This signal is never emitted when `one_shot` is disabled, as particles will be emitted and processed continuously.
				**Note:** For `one_shot` emitters, due to the particles being computed on the GPU, there may be a short period after receiving the signal during which setting `emitting` to `true` will not restart the emission cycle. This delay is avoided by instead calling `restart`.

## Enumerations & Constants

- [DrawOrder] `DRAW_ORDER_INDEX = 0` — Particles are drawn in the order emitted.
- [DrawOrder] `DRAW_ORDER_LIFETIME = 1` — Particles are drawn in order of remaining lifetime. In other words, the particle with the highest lifetime is drawn at the front.
- [DrawOrder] `DRAW_ORDER_REVERSE_LIFETIME = 2` — Particles are drawn in reverse order of remaining lifetime. In other words, the particle with the lowest lifetime is drawn at the front.
- [DrawOrder] `DRAW_ORDER_VIEW_DEPTH = 3` — Particles are drawn in order of depth.
- [EmitFlags] `EMIT_FLAG_POSITION = 1` — Particle starts at the specified position.
- [EmitFlags] `EMIT_FLAG_ROTATION_SCALE = 2` — Particle starts with specified rotation and scale.
- [EmitFlags] `EMIT_FLAG_VELOCITY = 4` — Particle starts with the specified velocity vector, which defines the emission direction and speed.
- [EmitFlags] `EMIT_FLAG_COLOR = 8` — Particle starts with specified color.
- [EmitFlags] `EMIT_FLAG_CUSTOM = 16` — Particle starts with specified `CUSTOM` data.
- `MAX_DRAW_PASSES = 4` — Maximum number of draw passes supported.
- [TransformAlign] `TRANSFORM_ALIGN_DISABLED = 0` — Do not align particle transforms relative to the camera or velocity.
- [TransformAlign] `TRANSFORM_ALIGN_Z_BILLBOARD = 1` — Align each particle's Z axis to face the camera.
- [TransformAlign] `TRANSFORM_ALIGN_Y_TO_VELOCITY = 2` — Align each particle's Y axis to the velocity vector.
- [TransformAlign] `TRANSFORM_ALIGN_Z_BILLBOARD_Y_TO_VELOCITY = 3` — Align each particle's Z axis to face the camera and Y axis to the velocity vector.
- [TransformAlign] `TRANSFORM_ALIGN_LOCAL_BILLBOARD = 4` — Align each particle's Z axis to face the camera, while preserving a given axis (X or Y).

## Property Descriptions

### `amount` (`int`)

The number of particles to emit in one emission cycle. The effective emission rate is `(amount * amount_ratio) / lifetime` particles per second. Higher values will increase GPU requirements, even if not all particles are visible at a given time or if `amount_ratio` is decreased.
			**Note:** Changing this value will cause the particle system to restart. To avoid this, change `amount_ratio` instead.

### `amount_ratio` (`float`)

The ratio of particles that should actually be emitted. If set to a value lower than `1.0`, this will set the amount of emitted particles throughout the lifetime to `amount * amount_ratio`. Unlike changing `amount`, changing `amount_ratio` while emitting does not affect already-emitted particles and doesn't cause the particle system to restart. `amount_ratio` can be used to create effects that make the number of emitted particles vary over time.
			**Note:** Reducing the `amount_ratio` has no performance benefit, since resources need to be allocated and processed for the total `amount` of particles regardless of the `amount_ratio`. If you don't intend to change the number of particles emitted while the particles are emitting, make sure `amount_ratio` is set to `1` and change `amount` to your liking instead.

### `collision_base_size` (`float`)

The base diameter for particle collision in meters. If particles appear to sink into the ground when colliding, increase this value. If particles appear to float when colliding, decrease this value. Only effective if `ParticleProcessMaterial.collision_mode` is `ParticleProcessMaterial.COLLISION_RIGID` or `ParticleProcessMaterial.COLLISION_HIDE_ON_CONTACT`.
			**Note:** Particles always have a spherical collision shape.

### `draw_order` (`int`)

Particle draw order.
			**Note:** `DRAW_ORDER_INDEX` is the only option that supports motion vectors for effects like TAA. It is suggested to use this draw order if the particles are opaque to fix ghosting artifacts.

### `draw_pass_1` (`Mesh`)

[Mesh](class_mesh.md) that is drawn for the first draw pass.

### `draw_pass_2` (`Mesh`)

[Mesh](class_mesh.md) that is drawn for the second draw pass.

### `draw_pass_3` (`Mesh`)

[Mesh](class_mesh.md) that is drawn for the third draw pass.

### `draw_pass_4` (`Mesh`)

[Mesh](class_mesh.md) that is drawn for the fourth draw pass.

### `draw_passes` (`int`)

The number of draw passes when rendering particles.

### `emitting` (`bool`)

If `true`, particles are being emitted. `emitting` can be used to start and stop particles from emitting. However, if `one_shot` is `true` setting `emitting` to `true` will not restart the emission cycle unless all active particles have finished processing. Use the `finished` signal to be notified once all active particles finish processing.
			**Note:** For `one_shot` emitters, due to the particles being computed on the GPU, there may be a short period after receiving the `finished` signal during which setting this to `true` will not restart the emission cycle.
			**Tip:** If your `one_shot` emitter needs to immediately restart emitting particles once `finished` signal is received, consider calling `restart` instead of setting `emitting`.

### `explosiveness` (`float`)

Time ratio between each emission. If `0`, particles are emitted continuously. If `1`, all particles are emitted simultaneously.

### `fixed_fps` (`int`)

The particle system's frame rate is fixed to a value. For example, changing the value to 2 will make the particles render at 2 frames per second. Note this does not slow down the simulation of the particle system itself.

### `fract_delta` (`bool`)

If `true`, results in fractional delta calculation which has a smoother particles display effect.

### `interp_to_end` (`float`)

Causes all the particles in this node to interpolate towards the end of their lifetime.
			**Note:** This only works when used with a [ParticleProcessMaterial](class_particleprocessmaterial.md). It needs to be manually implemented for custom process shaders.

### `interpolate` (`bool`)

Enables particle interpolation, which makes the particle movement smoother when their `fixed_fps` is lower than the screen refresh rate.

### `lifetime` (`float`)

The amount of time each particle will exist (in seconds). The effective emission rate is `(amount * amount_ratio) / lifetime` particles per second.

### `local_coords` (`bool`)

If `true`, particles use the parent node's coordinate space (known as local coordinates). This will cause particles to move and rotate along the [GPUParticles3D](class_gpuparticles3d.md) node (and its parents) when it is moved or rotated. If `false`, particles use global coordinates; they will not move or rotate along the [GPUParticles3D](class_gpuparticles3d.md) node (and its parents) when it is moved or rotated.

### `one_shot` (`bool`)

If `true`, only the number of particles equal to `amount` will be emitted.

### `preprocess` (`float`)

Amount of time to preprocess the particles before animation starts. Lets you start the animation some time after particles have started emitting.
			**Note:** This can be very expensive if set to a high number as it requires running the particle shader a number of times equal to the `fixed_fps` (or 30, if `fixed_fps` is 0) for every second. In extreme cases it can even lead to a GPU crash due to the volume of work done in a single frame.

### `process_material` (`Material`)

[Material](class_material.md) for processing particles. Can be a [ParticleProcessMaterial](class_particleprocessmaterial.md) or a [ShaderMaterial](class_shadermaterial.md).

### `randomness` (`float`)

Emission randomness ratio.

### `seed` (`int`)

Sets the random seed used by the particle system. Only effective if `use_fixed_seed` is `true`.

### `speed_scale` (`float`)

Speed scaling ratio. A value of `0` can be used to pause the particles.

### `sub_emitter` (`NodePath`)

Path to another [GPUParticles3D](class_gpuparticles3d.md) node that will be used as a subemitter (see `ParticleProcessMaterial.sub_emitter_mode`). Subemitters can be used to achieve effects such as fireworks, sparks on collision, bubbles popping into water drops, and more.
			**Note:** When `sub_emitter` is set, the target [GPUParticles3D](class_gpuparticles3d.md) node will no longer emit particles on its own.

### `trail_enabled` (`bool`)

If `true`, enables particle trails using a mesh skinning system. Designed to work with [RibbonTrailMesh](class_ribbontrailmesh.md) and [TubeTrailMesh](class_tubetrailmesh.md).
			**Note:** `BaseMaterial3D.use_particle_trails` must also be enabled on the particle mesh's material. Otherwise, setting `trail_enabled` to `true` will have no effect.
			**Note:** Unlike [GPUParticles2D](class_gpuparticles2d.md), the number of trail sections and subdivisions is set in the [RibbonTrailMesh](class_ribbontrailmesh.md) or the [TubeTrailMesh](class_tubetrailmesh.md)'s properties.

### `trail_lifetime` (`float`)

The amount of time the particle's trail should represent (in seconds). Only effective if `trail_enabled` is `true`.

### `transform_align` (`int`)

The alignment of particles. Use this for billboarding and aligning to velocity.

### `transform_align_axis` (`int`)

When using transform align local billboard, which axis to use for the billboarding. Supports only X or Y.

### `transform_align_channel_filter` (`int`)

In the case of billboarded particles, which custom channel to read from to calculate their angle.

### `use_fixed_seed` (`bool`)

If `true`, particles will use the same seed for every simulation using the seed defined in `seed`. This is useful for situations where the visual outcome should be consistent across replays, for example when using Movie Maker mode.

### `visibility_aabb` (`AABB`)

The [AABB](class_aabb.md) that determines the node's region which needs to be visible on screen for the particle system to be active. `GeometryInstance3D.extra_cull_margin` is added on each of the AABB's axes. Particle collisions and attraction will only occur within this area.
			Grow the box if particles suddenly appear/disappear when the node enters/exits the screen. The [AABB](class_aabb.md) can be grown via code or with the **Particles → Generate AABB** editor tool.
			**Note:** `visibility_aabb` is overridden by `GeometryInstance3D.custom_aabb` if that property is set to a non-default value.

## Method Descriptions

### `capture_aabb() const`

Returns the axis-aligned bounding box that contains all the particles that are active in the current frame.

### `convert_from_particles(particles: Node)`

Sets this node's properties to match a given [CPUParticles3D](class_cpuparticles3d.md) node.

### `emit_particle(xform: Transform3D, velocity: Vector3, color: Color, custom: Color, flags: int)`

Emits a single particle. Whether `xform`, `velocity`, `color` and `custom` are applied depends on the value of `flags`. See `EmitFlags`.
				The default ParticleProcessMaterial will overwrite `color` and use the contents of `custom` as `(rotation, age, animation, lifetime)`.
				**Note:** `emit_particle` is only supported on the Forward+ and Mobile rendering methods, not Compatibility.

### `get_draw_pass_mesh(pass: int) const`

Returns the [Mesh](class_mesh.md) that is drawn at index `pass`.

### `request_particles_process(process_time: float, process_time_residual: float = 0.0)`

Requests the particles to process for extra process time during a single frame.
				`process_time` defines the time that the particles will process while emitting is on. `process_time_residual` defines the time that particles will process with emitting turned off for the simulation. When combined with `speed_scale` set to `0.0`, this is useful to be able to seek a particle system timeline.

### `restart(keep_seed: bool = false)`

Restarts the particle emission cycle, clearing existing particles. To avoid particles vanishing from the viewport, wait for the `finished` signal before calling.
				**Note:** The `finished` signal is only emitted by `one_shot` emitters.
				If `keep_seed` is `true`, the current random seed will be preserved. Useful for seeking and playback.

### `set_draw_pass_mesh(pass: int, mesh: Mesh)`

Sets the [Mesh](class_mesh.md) that is drawn at index `pass`.

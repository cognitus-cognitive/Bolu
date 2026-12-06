# AnimationMixer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node](class_node.md)

**Base class for [AnimationPlayer](class_animationplayer.md) and [AnimationTree](class_animationtree.md).**

## Description

Base class for [AnimationPlayer](class_animationplayer.md) and [AnimationTree](class_animationtree.md) to manage animation lists. It also has general properties and methods for playback and blending.
		After instantiating the playback information data within the extended class, the blending is processed by the [AnimationMixer](class_animationmixer.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `active` | `true` |
| [int](class_int.md) | `audio_max_polyphony` | `32` |
| [int](class_int.md) | `callback_mode_discrete` | `1` |
| [int](class_int.md) | `callback_mode_method` | `0` |
| [int](class_int.md) | `callback_mode_process` | `1` |
| [bool](class_bool.md) | `deterministic` | `false` |
| [bool](class_bool.md) | `reset_on_save` | `true` |
| [bool](class_bool.md) | `root_motion_local` | `false` |
| [NodePath](class_nodepath.md) | `root_motion_track` | `NodePath("")` |
| [NodePath](class_nodepath.md) | `root_node` | `NodePath("..")` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Variant](class_variant.md) | `_post_process_key_value(animation: Animation, track: int, value: Variant, object_id: int, object_sub_idx: int) virtual const` |
| [int](class_int.md) | `add_animation_library(name: StringName, library: AnimationLibrary)` |
| `void` | `advance(delta: float)` |
| `void` | `capture(name: StringName, duration: float, trans_type: int = 0, ease_type: int = 0)` |
| `void` | `clear_caches()` |
| [StringName](class_stringname.md) | `find_animation(animation: Animation) const` |
| [StringName](class_stringname.md) | `find_animation_library(animation: Animation) const` |
| [Animation](class_animation.md) | `get_animation(name: StringName) const` |
| [AnimationLibrary](class_animationlibrary.md) | `get_animation_library(name: StringName) const` |
| `StringName[]` | `get_animation_library_list() const` |
| [PackedStringArray](class_packedstringarray.md) | `get_animation_list() const` |
| [Vector3](class_vector3.md) | `get_root_motion_position() const` |
| [Vector3](class_vector3.md) | `get_root_motion_position_accumulator() const` |
| [Quaternion](class_quaternion.md) | `get_root_motion_rotation() const` |
| [Quaternion](class_quaternion.md) | `get_root_motion_rotation_accumulator() const` |
| [Vector3](class_vector3.md) | `get_root_motion_scale() const` |
| [Vector3](class_vector3.md) | `get_root_motion_scale_accumulator() const` |
| [bool](class_bool.md) | `has_animation(name: StringName) const` |
| [bool](class_bool.md) | `has_animation_library(name: StringName) const` |
| `void` | `remove_animation_library(name: StringName)` |
| `void` | `rename_animation_library(name: StringName, newname: StringName)` |

## Signals

- **`animation_finished(anim_name: StringName)`** — Notifies when an animation finished playing.
				**Note:** This signal is not emitted if an animation is looping.
- **`animation_libraries_updated()`** — Notifies when the animation libraries have changed.
- **`animation_list_changed()`** — Notifies when an animation list is changed.
- **`animation_started(anim_name: StringName)`** — Notifies when an animation starts playing.
				**Note:** This signal is not emitted if an animation is looping.
- **`caches_cleared()`** — Notifies when the caches have been cleared, either automatically, or manually via `clear_caches`.
- **`mixer_applied()`** — Notifies when the blending result related have been applied to the target objects.
- **`mixer_updated()`** — Notifies when the property related process have been updated.

## Enumerations & Constants

- [AnimationCallbackModeProcess] `ANIMATION_CALLBACK_MODE_PROCESS_PHYSICS = 0` — Process animation during physics frames (see `Node.NOTIFICATION_INTERNAL_PHYSICS_PROCESS`). This is especially useful when animating physics bodies.
- [AnimationCallbackModeProcess] `ANIMATION_CALLBACK_MODE_PROCESS_IDLE = 1` — Process animation during process frames (see `Node.NOTIFICATION_INTERNAL_PROCESS`).
- [AnimationCallbackModeProcess] `ANIMATION_CALLBACK_MODE_PROCESS_MANUAL = 2` — Do not process animation. Use `advance` to process the animation manually.
- [AnimationCallbackModeMethod] `ANIMATION_CALLBACK_MODE_METHOD_DEFERRED = 0` — Batch method calls during the animation process, then do the calls after events are processed. This avoids bugs involving deleting nodes or modifying the AnimationPlayer while playing.
- [AnimationCallbackModeMethod] `ANIMATION_CALLBACK_MODE_METHOD_IMMEDIATE = 1` — Make method calls immediately when reached in the animation.
- [AnimationCallbackModeDiscrete] `ANIMATION_CALLBACK_MODE_DISCRETE_DOMINANT = 0` — An `Animation.UPDATE_DISCRETE` track value takes precedence when blending `Animation.UPDATE_CONTINUOUS` or `Animation.UPDATE_CAPTURE` track values and `Animation.UPDATE_DISCRETE` track values.
- [AnimationCallbackModeDiscrete] `ANIMATION_CALLBACK_MODE_DISCRETE_RECESSIVE = 1` — An `Animation.UPDATE_CONTINUOUS` or `Animation.UPDATE_CAPTURE` track value takes precedence when blending the `Animation.UPDATE_CONTINUOUS` or `Animation.UPDATE_CAPTURE` track values and the `Animation.UPDATE_DISCRETE` track values. This is the default behavior for [AnimationPlayer](class_animationplayer.md).
- [AnimationCallbackModeDiscrete] `ANIMATION_CALLBACK_MODE_DISCRETE_FORCE_CONTINUOUS = 2` — Always treat the `Animation.UPDATE_DISCRETE` track value as `Animation.UPDATE_CONTINUOUS` with `Animation.INTERPOLATION_NEAREST`. This is the default behavior for [AnimationTree](class_animationtree.md).
			If a value track has un-interpolatable type key values, it is internally converted to use `ANIMATION_CALLBACK_MODE_DISCRETE_RECESSIVE` with `Animation.UPDATE_DISCRETE`.
			Un-interpolatable type list:
			- `@GlobalScope.TYPE_NIL`
			- `@GlobalScope.TYPE_NODE_PATH`
			- `@GlobalScope.TYPE_RID`
			- `@GlobalScope.TYPE_OBJECT`
			- `@GlobalScope.TYPE_CALLABLE`
			- `@GlobalScope.TYPE_SIGNAL`
			- `@GlobalScope.TYPE_DICTIONARY`
			- `@GlobalScope.TYPE_PACKED_BYTE_ARRAY`
			`@GlobalScope.TYPE_BOOL` and `@GlobalScope.TYPE_INT` are treated as `@GlobalScope.TYPE_FLOAT` during blending and rounded when the result is retrieved.
			It is same for arrays and vectors with them such as `@GlobalScope.TYPE_PACKED_INT32_ARRAY` or `@GlobalScope.TYPE_VECTOR2I`, they are treated as `@GlobalScope.TYPE_PACKED_FLOAT32_ARRAY` or `@GlobalScope.TYPE_VECTOR2`. Also note that for arrays, the size is also interpolated.
			`@GlobalScope.TYPE_STRING` and `@GlobalScope.TYPE_STRING_NAME` are interpolated between character codes and lengths, but note that there is a difference in algorithm between interpolation between keys and interpolation by blending.

## Property Descriptions

### `active` (`bool`)

If `true`, the [AnimationMixer](class_animationmixer.md) will be processing.

### `audio_max_polyphony` (`int`)

The number of possible simultaneous sounds for each of the assigned AudioStreamPlayers.
			For example, if this value is `32` and the animation has two audio tracks, the two [AudioStreamPlayer](class_audiostreamplayer.md)s assigned can play simultaneously up to `32` voices each.

### `callback_mode_discrete` (`int`)

Ordinarily, tracks can be set to `Animation.UPDATE_DISCRETE` to update infrequently, usually when using nearest interpolation.
			However, when blending with `Animation.UPDATE_CONTINUOUS` several results are considered. The `callback_mode_discrete` specify it explicitly. See also `AnimationCallbackModeDiscrete`.
			To make the blended results look good, it is recommended to set this to `ANIMATION_CALLBACK_MODE_DISCRETE_FORCE_CONTINUOUS` to update every frame during blending. Other values exist for compatibility and they are fine if there is no blending, but not so, may produce artifacts.

### `callback_mode_method` (`int`)

The call mode used for "Call Method" tracks.

### `callback_mode_process` (`int`)

The process notification in which to update animations.

### `deterministic` (`bool`)

If `true`, the blending uses the deterministic algorithm. The total weight is not normalized and the result is accumulated with an initial value (`0` or a `"RESET"` animation if present).
			This means that if the total amount of blending is `0.0`, the result is equal to the `"RESET"` animation.
			If the number of tracks between the blended animations is different, the animation with the missing track is treated as if it had the initial value.
			If `false`, The blend does not use the deterministic algorithm. The total weight is normalized and always `1.0`. If the number of tracks between the blended animations is different, nothing is done about the animation that is missing a track.
			**Note:** In [AnimationTree](class_animationtree.md), the blending with [AnimationNodeAdd2](class_animationnodeadd2.md), [AnimationNodeAdd3](class_animationnodeadd3.md), [AnimationNodeSub2](class_animationnodesub2.md) or the weight greater than `1.0` may produce unexpected results.
			For example, if [AnimationNodeAdd2](class_animationnodeadd2.md) blends two nodes with the amount `1.0`, then total weight is `2.0` but it will be normalized to make the total amount `1.0` and the result will be equal to [AnimationNodeBlend2](class_animationnodeblend2.md) with the amount `0.5`.

### `reset_on_save` (`bool`)

This is used by the editor. If set to `true`, the scene will be saved with the effects of the reset animation (the animation with the key `"RESET"`) applied as if it had been seeked to time 0, with the editor keeping the values that the scene had before saving.
			This makes it more convenient to preview and edit animations in the editor, as changes to the scene will not be saved as long as they are set in the reset animation.

### `root_motion_local` (`bool`)

If `true`, `get_root_motion_position` value is extracted as a local translation value before blending. In other words, it is treated like the translation is done after the rotation.

### `root_motion_track` (`NodePath`)

The path to the Animation track used for root motion. Paths must be valid scene-tree paths to a node, and must be specified starting from the parent node of the node that will reproduce the animation. The `root_motion_track` uses the same format as `Animation.track_set_path`, but note that a bone must be specified.
			If the track has type `Animation.TYPE_POSITION_3D`, `Animation.TYPE_ROTATION_3D`, or `Animation.TYPE_SCALE_3D` the transformation will be canceled visually, and the animation will appear to stay in place. See also `get_root_motion_position`, `get_root_motion_rotation`, `get_root_motion_scale`, and [RootMotionView](class_rootmotionview.md).

### `root_node` (`NodePath`)

The node which node path references will travel from.

## Method Descriptions

### `_post_process_key_value(animation: Animation, track: int, value: Variant, object_id: int, object_sub_idx: int) virtual const`

A virtual function for processing after getting a key during playback.

### `add_animation_library(name: StringName, library: AnimationLibrary)`

Adds `library` to the animation player, under the key `name`.
				AnimationMixer has a global library by default with an empty string as key. For adding an animation to the global library:
				

```gdscript
var global_library = mixer.get_animation_library("")
				global_library.add_animation("animation_name", animation_resource)
```

### `advance(delta: float)`

Manually advance the animations by the specified time (in seconds).

### `capture(name: StringName, duration: float, trans_type: int = 0, ease_type: int = 0)`

If the animation track specified by `name` has an option `Animation.UPDATE_CAPTURE`, stores current values of the objects indicated by the track path as a cache. If there is already a captured cache, the old cache is discarded.
				After this it will interpolate with current animation blending result during the playback process for the time specified by `duration`, working like a crossfade.
				You can specify `trans_type` as the curve for the interpolation. For better results, it may be appropriate to specify `Tween.TRANS_LINEAR` for cases where the first key of the track begins with a non-zero value or where the key value does not change, and `Tween.TRANS_QUAD` for cases where the key value changes linearly.

### `clear_caches()`

[AnimationMixer](class_animationmixer.md) caches animated nodes. It may not notice if a node disappears; `clear_caches` forces it to update the cache again.

### `find_animation(animation: Animation) const`

Returns the key of `animation` or an empty [StringName](class_stringname.md) if not found.

### `find_animation_library(animation: Animation) const`

Returns the key for the [AnimationLibrary](class_animationlibrary.md) that contains `animation` or an empty [StringName](class_stringname.md) if not found.

### `get_animation(name: StringName) const`

Returns the [Animation](class_animation.md) with the key `name`. If the animation does not exist, `null` is returned and an error is logged.

### `get_animation_library(name: StringName) const`

Returns the first [AnimationLibrary](class_animationlibrary.md) with key `name` or `null` if not found.
				To get the [AnimationMixer](class_animationmixer.md)'s global animation library, use `get_animation_library("")`.

### `get_animation_library_list() const`

Returns the list of stored library keys.

### `get_animation_list() const`

Returns the list of stored animation keys.

### `get_root_motion_position() const`

Retrieve the motion delta of position with the `root_motion_track` as a [Vector3](class_vector3.md) that can be used elsewhere.
				If `root_motion_track` is not a path to a track of type `Animation.TYPE_POSITION_3D`, returns `Vector3(0, 0, 0)`.
				See also `root_motion_track` and [RootMotionView](class_rootmotionview.md).
				The most basic example is applying position to [CharacterBody3D](class_characterbody3d.md):
				

```gdscript
var current_rotation

				func _process(delta):
					if Input.is_action_just_pressed("animate"):
						current_rotation = get_quaternion()
						state_machine.travel("Animate")
					var velocity = current_rotation * animation_tree.get_root_motion_position() / delta
					set_velocity(velocity)
					move_and_slide()
```

				By using this in combination with `get_root_motion_rotation_accumulator`, you can apply the root motion position more correctly to account for the rotation of the node.
				

```gdscript
func _process(delta):
					if Input.is_action_just_pressed("animate"):
						state_machine.travel("Animate")
					set_quaternion(get_quaternion() * animation_tree.get_root_motion_rotation())
					var velocity = (animation_tree.get_root_motion_rotation_accumulator().inverse() * get_quaternion()) * animation_tree.get_root_motion_position() / delta
					set_velocity(velocity)
					move_and_slide()
```

				If `root_motion_local` is `true`, returns the pre-multiplied translation value with the inverted rotation.
				In this case, the code can be written as follows:
				

```gdscript
func _process(delta):
					if Input.is_action_just_pressed("animate"):
						state_machine.travel("Animate")
					set_quaternion(get_quaternion() * animation_tree.get_root_motion_rotation())
					var velocity = get_quaternion() * animation_tree.get_root_motion_position() / delta
					set_velocity(velocity)
					move_and_slide()
```

### `get_root_motion_position_accumulator() const`

Retrieve the blended value of the position tracks with the `root_motion_track` as a [Vector3](class_vector3.md) that can be used elsewhere.
				This is useful in cases where you want to respect the initial key values of the animation.
				For example, if an animation with only one key `Vector3(0, 0, 0)` is played in the previous frame and then an animation with only one key `Vector3(1, 0, 1)` is played in the next frame, the difference can be calculated as follows:
				

```gdscript
var prev_root_motion_position_accumulator

				func _process(delta):
					if Input.is_action_just_pressed("animate"):
						state_machine.travel("Animate")
					var current_root_motion_position_accumulator = animation_tree.get_root_motion_position_accumulator()
					var difference = current_root_motion_position_accumulator - prev_root_motion_position_accumulator
					prev_root_motion_position_accumulator = current_root_motion_position_accumulator
					transform.origin += difference
```

				However, if the animation loops, an unintended discrete change may occur, so this is only useful for some simple use cases.

### `get_root_motion_rotation() const`

Retrieve the motion delta of rotation with the `root_motion_track` as a [Quaternion](class_quaternion.md) that can be used elsewhere.
				If `root_motion_track` is not a path to a track of type `Animation.TYPE_ROTATION_3D`, returns `Quaternion(0, 0, 0, 1)`.
				See also `root_motion_track` and [RootMotionView](class_rootmotionview.md).
				The most basic example is applying rotation to [CharacterBody3D](class_characterbody3d.md):
				

```gdscript
func _process(delta):
					if Input.is_action_just_pressed("animate"):
						state_machine.travel("Animate")
					set_quaternion(get_quaternion() * animation_tree.get_root_motion_rotation())
```

### `get_root_motion_rotation_accumulator() const`

Retrieve the blended value of the rotation tracks with the `root_motion_track` as a [Quaternion](class_quaternion.md) that can be used elsewhere.
				This is necessary to apply the root motion position correctly, taking rotation into account. See also `get_root_motion_position`.
				Also, this is useful in cases where you want to respect the initial key values of the animation.
				For example, if an animation with only one key `Quaternion(0, 0, 0, 1)` is played in the previous frame and then an animation with only one key `Quaternion(0, 0.707, 0, 0.707)` is played in the next frame, the difference can be calculated as follows:
				

```gdscript
var prev_root_motion_rotation_accumulator

				func _process(delta):
					if Input.is_action_just_pressed("animate"):
						state_machine.travel("Animate")
					var current_root_motion_rotation_accumulator = animation_tree.get_root_motion_rotation_accumulator()
					var difference = prev_root_motion_rotation_accumulator.inverse() * current_root_motion_rotation_accumulator
					prev_root_motion_rotation_accumulator = current_root_motion_rotation_accumulator
					transform.basis *=  Basis(difference)
```

				However, if the animation loops, an unintended discrete change may occur, so this is only useful for some simple use cases.

### `get_root_motion_scale() const`

Retrieve the motion delta of scale with the `root_motion_track` as a [Vector3](class_vector3.md) that can be used elsewhere.
				If `root_motion_track` is not a path to a track of type `Animation.TYPE_SCALE_3D`, returns `Vector3(0, 0, 0)`.
				See also `root_motion_track` and [RootMotionView](class_rootmotionview.md).
				The most basic example is applying scale to [CharacterBody3D](class_characterbody3d.md):
				

```gdscript
var current_scale = Vector3(1, 1, 1)
				var scale_accum = Vector3(1, 1, 1)

				func _process(delta):
					if Input.is_action_just_pressed("animate"):
						current_scale = get_scale()
						scale_accum = Vector3(1, 1, 1)
						state_machine.travel("Animate")
					scale_accum += animation_tree.get_root_motion_scale()
					set_scale(current_scale * scale_accum)
```

### `get_root_motion_scale_accumulator() const`

Retrieve the blended value of the scale tracks with the `root_motion_track` as a [Vector3](class_vector3.md) that can be used elsewhere.
				For example, if an animation with only one key `Vector3(1, 1, 1)` is played in the previous frame and then an animation with only one key `Vector3(2, 2, 2)` is played in the next frame, the difference can be calculated as follows:
				

```gdscript
var prev_root_motion_scale_accumulator

				func _process(delta):
					if Input.is_action_just_pressed("animate"):
						state_machine.travel("Animate")
					var current_root_motion_scale_accumulator = animation_tree.get_root_motion_scale_accumulator()
					var difference = current_root_motion_scale_accumulator - prev_root_motion_scale_accumulator
					prev_root_motion_scale_accumulator = current_root_motion_scale_accumulator
					transform.basis = transform.basis.scaled(difference)
```

				However, if the animation loops, an unintended discrete change may occur, so this is only useful for some simple use cases.

### `has_animation(name: StringName) const`

Returns `true` if the [AnimationMixer](class_animationmixer.md) stores an [Animation](class_animation.md) with key `name`.

### `has_animation_library(name: StringName) const`

Returns `true` if the [AnimationMixer](class_animationmixer.md) stores an [AnimationLibrary](class_animationlibrary.md) with key `name`.

### `remove_animation_library(name: StringName)`

Removes the [AnimationLibrary](class_animationlibrary.md) associated with the key `name`.

### `rename_animation_library(name: StringName, newname: StringName)`

Moves the [AnimationLibrary](class_animationlibrary.md) associated with the key `name` to the key `newname`.

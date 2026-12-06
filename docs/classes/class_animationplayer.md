# AnimationPlayer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AnimationMixer](class_animationmixer.md)

**A node used for animation playback.**

## Description

An animation player is used for general-purpose playback of animations. It contains a dictionary of [AnimationLibrary](class_animationlibrary.md) resources and custom blend times between animation transitions.
		Some methods and properties use a single key to reference an animation directly. These keys are formatted as the key for the library, followed by a forward slash, then the key for the animation within the library, for example `"movement/run"`. If the library's key is an empty string (known as the default library), the forward slash is omitted, being the same key used by the library.
		[AnimationPlayer](class_animationplayer.md) is better-suited than [Tween](class_tween.md) for more complex animations, for example ones with non-trivial timings. It can also be used over [Tween](class_tween.md) if the animation track editor is more convenient than doing it in code.
		Updating the target properties of animations occurs at the process frame.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [StringName](class_stringname.md) | `assigned_animation` | `—` |
| [StringName](class_stringname.md) | `autoplay` | `&""` |
| [StringName](class_stringname.md) | `current_animation` | `&""` |
| [float](class_float.md) | `current_animation_length` | `—` |
| [float](class_float.md) | `current_animation_position` | `—` |
| [bool](class_bool.md) | `movie_quit_on_finish` | `false` |
| [bool](class_bool.md) | `playback_auto_capture` | `true` |
| [float](class_float.md) | `playback_auto_capture_duration` | `-1.0` |
| [int](class_int.md) | `playback_auto_capture_ease_type` | `0` |
| [int](class_int.md) | `playback_auto_capture_transition_type` | `0` |
| [float](class_float.md) | `playback_default_blend_time` | `0.0` |
| [float](class_float.md) | `speed_scale` | `1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [StringName](class_stringname.md) | `animation_get_next(animation_from: StringName) const` |
| `void` | `animation_set_next(animation_from: StringName, animation_to: StringName)` |
| `void` | `clear_queue()` |
| [float](class_float.md) | `get_blend_time(animation_from: StringName, animation_to: StringName) const` |
| [int](class_int.md) | `get_method_call_mode() const` |
| [float](class_float.md) | `get_playing_speed() const` |
| [int](class_int.md) | `get_process_callback() const` |
| `StringName[]` | `get_queue()` |
| [NodePath](class_nodepath.md) | `get_root() const` |
| [float](class_float.md) | `get_section_end_time() const` |
| [float](class_float.md) | `get_section_start_time() const` |
| [bool](class_bool.md) | `has_section() const` |
| [bool](class_bool.md) | `is_animation_active() const` |
| [bool](class_bool.md) | `is_playing() const` |
| `void` | `pause()` |
| `void` | `play(name: StringName = &"", custom_blend: float = -1, custom_speed: float = 1.0, from_end: bool = false)` |
| `void` | `play_backwards(name: StringName = &"", custom_blend: float = -1)` |
| `void` | `play_section(name: StringName = &"", start_time: float = -1, end_time: float = -1, custom_blend: float = -1, custom_speed: float = 1.0, from_end: bool = false)` |
| `void` | `play_section_backwards(name: StringName = &"", start_time: float = -1, end_time: float = -1, custom_blend: float = -1)` |
| `void` | `play_section_with_markers(name: StringName = &"", start_marker: StringName = &"", end_marker: StringName = &"", custom_blend: float = -1, custom_speed: float = 1.0, from_end: bool = false)` |
| `void` | `play_section_with_markers_backwards(name: StringName = &"", start_marker: StringName = &"", end_marker: StringName = &"", custom_blend: float = -1)` |
| `void` | `play_with_capture(name: StringName = &"", duration: float = -1.0, custom_blend: float = -1, custom_speed: float = 1.0, from_end: bool = false, trans_type: int = 0, ease_type: int = 0)` |
| `void` | `queue(name: StringName)` |
| `void` | `reset_section()` |
| `void` | `seek(seconds: float, update: bool = false, update_only: bool = false)` |
| `void` | `set_blend_time(animation_from: StringName, animation_to: StringName, sec: float)` |
| `void` | `set_method_call_mode(mode: int)` |
| `void` | `set_process_callback(mode: int)` |
| `void` | `set_root(path: NodePath)` |
| `void` | `set_section(start_time: float = -1, end_time: float = -1)` |
| `void` | `set_section_with_markers(start_marker: StringName = &"", end_marker: StringName = &"")` |
| `void` | `stop(keep_state: bool = false)` |

## Signals

- **`animation_changed(old_name: StringName, new_name: StringName)`** — Emitted when a queued animation plays after the previous animation finished. See also `AnimationPlayer.queue`.
				**Note:** The signal is not emitted when the animation is changed via `AnimationPlayer.play` or by an [AnimationTree](class_animationtree.md).
- **`current_animation_changed(anim_name: StringName)`** — Emitted when `current_animation` changes.

## Enumerations & Constants

- [AnimationProcessCallback] `ANIMATION_PROCESS_PHYSICS = 0`
- [AnimationProcessCallback] `ANIMATION_PROCESS_IDLE = 1`
- [AnimationProcessCallback] `ANIMATION_PROCESS_MANUAL = 2`
- [AnimationMethodCallMode] `ANIMATION_METHOD_CALL_DEFERRED = 0`
- [AnimationMethodCallMode] `ANIMATION_METHOD_CALL_IMMEDIATE = 1`

## Property Descriptions

### `assigned_animation` (`StringName`)

If playing, the current animation's key, otherwise, the animation last played. When set, this changes the animation, but will not play it unless already playing. See also `current_animation`.

### `autoplay` (`StringName`)

The key of the animation to play when the scene loads.

### `current_animation` (`StringName`)

The key of the currently playing animation. If no animation is playing, the property's value is an empty string. Changing this value does not restart the animation. See `play` for more information on playing animations.
			**Note:** While this property appears in the Inspector, it's not meant to be edited, and it's not saved in the scene. This property is mainly used to get the currently playing animation, and internally for animation playback tracks. For more information, see [Animation](class_animation.md).

### `current_animation_length` (`float`)

The length (in seconds) of the currently playing animation.

### `current_animation_position` (`float`)

The position (in seconds) of the currently playing animation.

### `movie_quit_on_finish` (`bool`)

If `true` and the engine is running in Movie Maker mode (see [MovieWriter](class_moviewriter.md)), exits the engine with `SceneTree.quit` as soon as an animation is done playing in this [AnimationPlayer](class_animationplayer.md). A message is printed when the engine quits for this reason.
			**Note:** This obeys the same logic as the `AnimationMixer.animation_finished` signal, so it will not quit the engine if the animation is set to be looping.

### `playback_auto_capture` (`bool`)

If `true`, performs `AnimationMixer.capture` before playback automatically. This means just `play_with_capture` is executed with default arguments instead of `play`.
			**Note:** Capture interpolation is only performed if the animation contains a capture track. See also `Animation.UPDATE_CAPTURE`.

### `playback_auto_capture_duration` (`float`)

See also `play_with_capture` and `AnimationMixer.capture`.
			If `playback_auto_capture_duration` is negative value, the duration is set to the interval between the current position and the first key.

### `playback_auto_capture_ease_type` (`int`)

The ease type of the capture interpolation. See also `Tween.EaseType`.

### `playback_auto_capture_transition_type` (`int`)

The transition type of the capture interpolation. See also `Tween.TransitionType`.

### `playback_default_blend_time` (`float`)

The default time in which to blend animations. Ranges from 0 to 4096 with 0.01 precision.

### `speed_scale` (`float`)

The speed scaling ratio. For example, if this value is `1`, then the animation plays at normal speed. If it's `0.5`, then it plays at half speed. If it's `2`, then it plays at double speed.
			If set to a negative value, the animation is played in reverse. If set to `0`, the animation will not advance.

## Method Descriptions

### `animation_get_next(animation_from: StringName) const`

Returns the key of the animation which is queued to play after the `animation_from` animation.

### `animation_set_next(animation_from: StringName, animation_to: StringName)`

Triggers the `animation_to` animation when the `animation_from` animation completes.

### `clear_queue()`

Clears all queued, unplayed animations.

### `get_blend_time(animation_from: StringName, animation_to: StringName) const`

Returns the blend time (in seconds) between two animations, referenced by their keys.

### `get_method_call_mode() const`

Returns the call mode used for "Call Method" tracks.

### `get_playing_speed() const`

Returns the actual playing speed of current animation or `0` if not playing. This speed is the `speed_scale` property multiplied by `custom_speed` argument specified when calling the `play` method.
				Returns a negative value if the current animation is playing backwards.

### `get_process_callback() const`

Returns the process notification in which to update animations.

### `get_queue()`

Returns a list of the animation keys that are currently queued to play.

### `get_root() const`

Returns the node which node path references will travel from.

### `get_section_end_time() const`

Returns the end time of the section currently being played.

### `get_section_start_time() const`

Returns the start time of the section currently being played.

### `has_section() const`

Returns `true` if an animation is currently playing with a section.

### `is_animation_active() const`

Returns `true` if the an animation is currently active. An animation is active if it was played by calling `play` and was not finished yet, or was stopped by calling `stop`.
				This can be used to check whether an animation is currently paused or stopped.
				
var is_paused = not is_playing() and is_animation_active()
				var is_stopped = not is_playing() and not is_animation_active()

### `is_playing() const`

Returns `true` if an animation is currently playing (even if `speed_scale` and/or `custom_speed` are `0`).

### `pause()`

Pauses the currently playing animation. The `current_animation_position` will be kept and calling `play` or `play_backwards` without arguments or with the same animation name as `assigned_animation` will resume the animation.
				See also `stop`.

### `play(name: StringName = &"", custom_blend: float = -1, custom_speed: float = 1.0, from_end: bool = false)`

Plays the animation with key `name`. Custom blend times and speed can be set.
				The `from_end` option only affects when switching to a new animation track, or if the same track but at the start or end. It does not affect resuming playback that was paused in the middle of an animation. If `custom_speed` is negative and `from_end` is `true`, the animation will play backwards (which is equivalent to calling `play_backwards`).
				The [AnimationPlayer](class_animationplayer.md) keeps track of its current or last played animation with `assigned_animation`. If this method is called with that same animation `name`, or with no `name` parameter, the assigned animation will resume playing if it was paused.
				**Note:** The animation will be updated the next time the [AnimationPlayer](class_animationplayer.md) is processed. If other variables are updated at the same time this is called, they may be updated too early. To perform the update immediately, call `advance(0)`.

### `play_backwards(name: StringName = &"", custom_blend: float = -1)`

Plays the animation with key `name` in reverse.
				This method is a shorthand for `play` with `custom_speed = -1.0` and `from_end = true`, so see its description for more information.

### `play_section(name: StringName = &"", start_time: float = -1, end_time: float = -1, custom_blend: float = -1, custom_speed: float = 1.0, from_end: bool = false)`

Plays the animation with key `name` and the section starting from `start_time` and ending on `end_time`. See also `play`.
				Setting `start_time` to a value outside the range of the animation means the start of the animation will be used instead, and setting `end_time` to a value outside the range of the animation means the end of the animation will be used instead. `start_time` cannot be equal to `end_time`.

### `play_section_backwards(name: StringName = &"", start_time: float = -1, end_time: float = -1, custom_blend: float = -1)`

Plays the animation with key `name` and the section starting from `start_time` and ending on `end_time` in reverse.
				This method is a shorthand for `play_section` with `custom_speed = -1.0` and `from_end = true`, see its description for more information.

### `play_section_with_markers(name: StringName = &"", start_marker: StringName = &"", end_marker: StringName = &"", custom_blend: float = -1, custom_speed: float = 1.0, from_end: bool = false)`

Plays the animation with key `name` and the section starting from `start_marker` and ending on `end_marker`.
				If the start marker is empty, the section starts from the beginning of the animation. If the end marker is empty, the section ends on the end of the animation. See also `play`.

### `play_section_with_markers_backwards(name: StringName = &"", start_marker: StringName = &"", end_marker: StringName = &"", custom_blend: float = -1)`

Plays the animation with key `name` and the section starting from `start_marker` and ending on `end_marker` in reverse.
				This method is a shorthand for `play_section_with_markers` with `custom_speed = -1.0` and `from_end = true`, see its description for more information.

### `play_with_capture(name: StringName = &"", duration: float = -1.0, custom_blend: float = -1, custom_speed: float = 1.0, from_end: bool = false, trans_type: int = 0, ease_type: int = 0)`

See also `AnimationMixer.capture`.
				You can use this method to use more detailed options for capture than those performed by `playback_auto_capture`. When `playback_auto_capture` is `false`, this method is almost the same as the following:
				
capture(name, duration, trans_type, ease_type)
				play(name, custom_blend, custom_speed, from_end)

				If `name` is blank, it specifies `assigned_animation`.
				If `duration` is a negative value, the duration is set to the interval between the current position and the first key, when `from_end` is `true`, uses the interval between the current position and the last key instead.
				**Note:** The `duration` takes `speed_scale` into account, but `custom_speed` does not, because the capture cache is interpolated with the blend result and the result may contain multiple animations.

### `queue(name: StringName)`

Queues an animation for playback once the current animation and all previously queued animations are done.
				**Note:** If a looped animation is currently playing, the queued animation will never play unless the looped animation is stopped somehow.

### `reset_section()`

Resets the current section. Does nothing if a section has not been set.

### `seek(seconds: float, update: bool = false, update_only: bool = false)`

Seeks the animation to the `seconds` point in time (in seconds). If `update` is `true`, the animation updates too, otherwise it updates at process time. Events between the current frame and `seconds` are skipped.
				If `update_only` is `true`, the method / audio / animation playback tracks will not be processed.
				**Note:** Seeking to the end of the animation doesn't emit `AnimationMixer.animation_finished`. If you want to skip animation and emit the signal, use `AnimationMixer.advance`.

### `set_blend_time(animation_from: StringName, animation_to: StringName, sec: float)`

Specifies a blend time (in seconds) between two animations, referenced by their keys.

### `set_method_call_mode(mode: int)`

Sets the call mode used for "Call Method" tracks.

### `set_process_callback(mode: int)`

Sets the process notification in which to update animations.

### `set_root(path: NodePath)`

Sets the node which node path references will travel from.

### `set_section(start_time: float = -1, end_time: float = -1)`

Changes the start and end times of the section being played. The current playback position will be clamped within the new section. See also `play_section`.

### `set_section_with_markers(start_marker: StringName = &"", end_marker: StringName = &"")`

Changes the start and end markers of the section being played. The current playback position will be clamped within the new section. See also `play_section_with_markers`.
				If the argument is empty, the section uses the beginning or end of the animation. If both are empty, it means that the section is not set.

### `stop(keep_state: bool = false)`

Stops the currently playing animation. The animation position is reset to `0` and the `custom_speed` is reset to `1.0`. See also `pause`.
				If `keep_state` is `true`, the animation state is not updated visually.
				**Note:** The method / audio / animation playback tracks will not be processed by this method.

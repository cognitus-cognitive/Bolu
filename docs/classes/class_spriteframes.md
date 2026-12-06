# SpriteFrames

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Sprite frame library for AnimatedSprite2D and AnimatedSprite3D.**

## Description

Sprite frame library for an [AnimatedSprite2D](class_animatedsprite2d.md) or [AnimatedSprite3D](class_animatedsprite3d.md) node. Contains frames and animation data for playback.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_animation(anim: StringName)` |
| `void` | `add_frame(anim: StringName, texture: Texture2D, duration: float = 1.0, at_position: int = -1)` |
| `void` | `clear(anim: StringName)` |
| `void` | `clear_all()` |
| `void` | `duplicate_animation(anim_from: StringName, anim_to: StringName)` |
| [bool](class_bool.md) | `get_animation_loop(anim: StringName) const` |
| [int](class_int.md) | `get_animation_loop_mode(anim: StringName) const` |
| [PackedStringArray](class_packedstringarray.md) | `get_animation_names() const` |
| [float](class_float.md) | `get_animation_speed(anim: StringName) const` |
| [int](class_int.md) | `get_frame_count(anim: StringName) const` |
| [float](class_float.md) | `get_frame_duration(anim: StringName, idx: int) const` |
| [Texture2D](class_texture2d.md) | `get_frame_texture(anim: StringName, idx: int) const` |
| [bool](class_bool.md) | `has_animation(anim: StringName) const` |
| `void` | `remove_animation(anim: StringName)` |
| `void` | `remove_frame(anim: StringName, idx: int)` |
| `void` | `rename_animation(anim: StringName, newname: StringName)` |
| `void` | `set_animation_loop(anim: StringName, loop: bool)` |
| `void` | `set_animation_loop_mode(anim: StringName, loop_mode: int)` |
| `void` | `set_animation_speed(anim: StringName, fps: float)` |
| `void` | `set_frame(anim: StringName, idx: int, texture: Texture2D, duration: float = 1.0)` |

## Enumerations & Constants

- [LoopMode] `LOOP_NONE = 0` — The animation plays once and stops when it reaches the end, or the start if played in reverse.
- [LoopMode] `LOOP_LINEAR = 1` — The animation restarts from the beginning when it reaches the end, or from the end if played in reverse, repeating continuously.
- [LoopMode] `LOOP_PINGPONG = 2` — The animation alternates direction each time it reaches the end or start, playing forward and then in reverse repeatedly.
			**Note:** Both [AnimatedSprite2D](class_animatedsprite2d.md) and [AnimatedSprite3D](class_animatedsprite3d.md) play the first/last frame for its duration only once at each end of the animation loop (instead of twice, once per forward/backward animation direction).

## Method Descriptions

### `add_animation(anim: StringName)`

Adds a new `anim` animation to the library.

### `add_frame(anim: StringName, texture: Texture2D, duration: float = 1.0, at_position: int = -1)`

Adds a frame to the `anim` animation. If `at_position` is `-1`, the frame will be added to the end of the animation. `duration` specifies the relative duration, see `get_frame_duration` for details.

### `clear(anim: StringName)`

Removes all frames from the `anim` animation.

### `clear_all()`

Removes all animations. An empty `default` animation will be created.

### `duplicate_animation(anim_from: StringName, anim_to: StringName)`

Duplicates the animation `anim_from` to a new animation named `anim_to`. Fails if `anim_to` already exists, or if `anim_from` does not exist.

### `get_animation_loop(anim: StringName) const`

Returns `true` if `get_animation_loop_mode(anim) == LOOP_LINEAR`. Otherwise, returns `false`.

### `get_animation_loop_mode(anim: StringName) const`

Returns the loop mode for the `anim` animation.

### `get_animation_names() const`

Returns an array containing the names associated to each animation. Values are placed in alphabetical order.

### `get_animation_speed(anim: StringName) const`

Returns the speed in frames per second for the `anim` animation.

### `get_frame_count(anim: StringName) const`

Returns the number of frames for the `anim` animation.

### `get_frame_duration(anim: StringName, idx: int) const`

Returns a relative duration of the frame `idx` in the `anim` animation (defaults to `1.0`). For example, a frame with a duration of `2.0` is displayed twice as long as a frame with a duration of `1.0`. You can calculate the absolute duration (in seconds) of a frame using the following formula:
				
absolute_duration = relative_duration / (animation_fps * abs(playing_speed))

				In this example, `playing_speed` refers to either `AnimatedSprite2D.get_playing_speed` or `AnimatedSprite3D.get_playing_speed`.

### `get_frame_texture(anim: StringName, idx: int) const`

Returns the texture of the frame `idx` in the `anim` animation.

### `has_animation(anim: StringName) const`

Returns `true` if the `anim` animation exists.

### `remove_animation(anim: StringName)`

Removes the `anim` animation.

### `remove_frame(anim: StringName, idx: int)`

Removes the `anim` animation's frame `idx`.

### `rename_animation(anim: StringName, newname: StringName)`

Changes the `anim` animation's name to `newname`.

### `set_animation_loop(anim: StringName, loop: bool)`

If `loop` is `false` equivalent to `set_animation_loop_mode(LOOP_NONE)`.
				If `loop` is `true` equivalent to `set_animation_loop_mode(LOOP_LINEAR)`.

### `set_animation_loop_mode(anim: StringName, loop_mode: int)`

Sets the `loop_mode` for the `anim` animation.

### `set_animation_speed(anim: StringName, fps: float)`

Sets the speed for the `anim` animation in frames per second.

### `set_frame(anim: StringName, idx: int, texture: Texture2D, duration: float = 1.0)`

Sets the `texture` and the `duration` of the frame `idx` in the `anim` animation. `duration` specifies the relative duration, see `get_frame_duration` for details.

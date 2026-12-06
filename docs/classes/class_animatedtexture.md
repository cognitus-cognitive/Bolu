# AnimatedTexture

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture2D](class_texture2d.md)

**Proxy texture for simple frame-based animations.**

## Description

[AnimatedTexture](class_animatedtexture.md) is a resource format for frame-based animations, where multiple textures can be chained automatically with a predefined delay for each frame. Unlike [AnimationPlayer](class_animationplayer.md) or [AnimatedSprite2D](class_animatedsprite2d.md), it isn't a [Node](class_node.md), but has the advantage of being usable anywhere a [Texture2D](class_texture2d.md) resource can be used, e.g. in a [TileSet](class_tileset.md).
		The playback of the animation is controlled by the `speed_scale` property, as well as each frame's duration (see `set_frame_duration`). The animation loops, i.e. it will restart at frame 0 automatically after playing the last frame.
		[AnimatedTexture](class_animatedtexture.md) currently requires all frame textures to have the same size, otherwise the bigger ones will be cropped to match the smallest one.
		**Note:** AnimatedTexture doesn't support using [AtlasTexture](class_atlastexture.md)s. Each frame needs to be a separate [Texture2D](class_texture2d.md).
		**Warning:** The current implementation is not efficient for the modern renderers.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `current_frame` | `—` |
| [int](class_int.md) | `frames` | `1` |
| [bool](class_bool.md) | `one_shot` | `false` |
| [bool](class_bool.md) | `pause` | `false` |
| [bool](class_bool.md) | `resource_local_to_scene` | `false` |
| [float](class_float.md) | `speed_scale` | `1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [float](class_float.md) | `get_frame_duration(frame: int) const` |
| [Texture2D](class_texture2d.md) | `get_frame_texture(frame: int) const` |
| `void` | `set_frame_duration(frame: int, duration: float)` |
| `void` | `set_frame_texture(frame: int, texture: Texture2D)` |

## Enumerations & Constants

- `MAX_FRAMES = 256` — The maximum number of frames supported by [AnimatedTexture](class_animatedtexture.md). If you need more frames in your animation, use [AnimationPlayer](class_animationplayer.md) or [AnimatedSprite2D](class_animatedsprite2d.md).

## Property Descriptions

### `current_frame` (`int`)

Sets the currently visible frame of the texture. Setting this frame while playing resets the current frame time, so the newly selected frame plays for its whole configured frame duration.

### `frames` (`int`)

Number of frames to use in the animation. While you can create the frames independently with `set_frame_texture`, you need to set this value for the animation to take new frames into account. The maximum number of frames is `MAX_FRAMES`.

### `one_shot` (`bool`)

If `true`, the animation will only play once and will not loop back to the first frame after reaching the end. Note that reaching the end will not set `pause` to `true`.

### `pause` (`bool`)

If `true`, the animation will pause where it currently is (i.e. at `current_frame`). The animation will continue from where it was paused when changing this property to `false`.

### `speed_scale` (`float`)

The animation speed is multiplied by this value. If set to a negative value, the animation is played in reverse.

## Method Descriptions

### `get_frame_duration(frame: int) const`

Returns the given `frame`'s duration, in seconds.

### `get_frame_texture(frame: int) const`

Returns the given frame's [Texture2D](class_texture2d.md).

### `set_frame_duration(frame: int, duration: float)`

Sets the duration of any given `frame`. The final duration is affected by the `speed_scale`. If set to `0`, the frame is skipped during playback.

### `set_frame_texture(frame: int, texture: Texture2D)`

Assigns a [Texture2D](class_texture2d.md) to the given frame. Frame IDs start at 0, so the first frame has ID 0, and the last frame of the animation has ID `frames` - 1.
				You can define any number of textures up to `MAX_FRAMES`, but keep in mind that only frames from 0 to `frames` - 1 will be part of the animation.

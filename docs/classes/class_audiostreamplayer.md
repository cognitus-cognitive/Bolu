# AudioStreamPlayer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node](class_node.md)

**A node for audio playback.**

## Description

The [AudioStreamPlayer](class_audiostreamplayer.md) node plays an audio stream non-positionally. It is ideal for user interfaces, menus, or background music.
		To use this node, `stream` needs to be set to a valid [AudioStream](class_audiostream.md) resource. Playing more than one sound at the same time is also supported, see `max_polyphony`.
		If you need to play audio at a specific position, use [AudioStreamPlayer2D](class_audiostreamplayer2d.md) or [AudioStreamPlayer3D](class_audiostreamplayer3d.md) instead.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `autoplay` | `false` |
| [StringName](class_stringname.md) | `bus` | `&"Master"` |
| [int](class_int.md) | `max_polyphony` | `1` |
| [int](class_int.md) | `mix_target` | `0` |
| [float](class_float.md) | `pitch_scale` | `1.0` |
| [int](class_int.md) | `playback_type` | `0` |
| [bool](class_bool.md) | `playing` | `false` |
| [AudioStream](class_audiostream.md) | `stream` | `—` |
| [bool](class_bool.md) | `stream_paused` | `false` |
| [float](class_float.md) | `volume_db` | `0.0` |
| [float](class_float.md) | `volume_linear` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| [float](class_float.md) | `get_playback_position()` |
| [AudioStreamPlayback](class_audiostreamplayback.md) | `get_stream_playback()` |
| [bool](class_bool.md) | `has_stream_playback()` |
| `void` | `play(from_position: float = 0.0)` |
| `void` | `seek(to_position: float)` |
| `void` | `stop()` |

## Signals

- **`finished()`** — Emitted when a sound finishes playing without interruptions. This signal is *not* emitted when calling `stop`, or when exiting the tree while sounds are playing.

## Enumerations & Constants

- [MixTarget] `MIX_TARGET_STEREO = 0` — The audio will be played only on the first channel. This is the default.
- [MixTarget] `MIX_TARGET_SURROUND = 1` — The audio will be played on all surround channels.
- [MixTarget] `MIX_TARGET_CENTER = 2` — The audio will be played on the second channel, which is usually the center.

## Property Descriptions

### `autoplay` (`bool`)

If `true`, this node calls `play` when entering the tree.

### `bus` (`StringName`)

The target bus name. All sounds from this node will be playing on this bus.
			**Note:** At runtime, if no bus with the given name exists, all sounds will fall back on `"Master"`. See also `AudioServer.get_bus_name`.

### `max_polyphony` (`int`)

The maximum number of sounds this node can play at the same time. Calling `play` after this value is reached will cut off the oldest sounds.

### `mix_target` (`int`)

The mix target channels. Has no effect when two speakers or less are detected (see `AudioServer.SpeakerMode`).

### `pitch_scale` (`float`)

The audio's pitch and tempo, as a multiplier of the `stream`'s sample rate. A value of `2.0` doubles the audio's pitch, while a value of `0.5` halves the pitch.

### `playback_type` (`int`)

The playback type of the stream player. If set other than to the default value, it will force that playback type.

### `playing` (`bool`)

If `true`, this node is playing sounds. Setting this property has the same effect as `play` and `stop`.

### `stream` (`AudioStream`)

The [AudioStream](class_audiostream.md) resource to be played. Setting this property stops all currently playing sounds. If left empty, the [AudioStreamPlayer](class_audiostreamplayer.md) does not work.

### `stream_paused` (`bool`)

If `true`, the sounds are paused. Setting `stream_paused` to `false` resumes all sounds.
			**Note:** This property is automatically changed when exiting or entering the tree, or this node is paused (see `Node.process_mode`).

### `volume_db` (`float`)

Volume of sound, in decibels. This is an offset of the `stream`'s volume.
			**Note:** To convert between decibel and linear energy (like most volume sliders do), use `volume_linear`, or `@GlobalScope.db_to_linear` and `@GlobalScope.linear_to_db`.

### `volume_linear` (`float`)

Volume of sound, as a linear value.
			**Note:** This member modifies `volume_db` for convenience. The returned value is equivalent to the result of `@GlobalScope.db_to_linear` on `volume_db`. Setting this member is equivalent to setting `volume_db` to the result of `@GlobalScope.linear_to_db` on a value.

## Method Descriptions

### `get_playback_position()`

Returns the position in the [AudioStream](class_audiostream.md) of the latest sound, in seconds. Returns `0.0` if no sounds are playing.
				**Note:** The position is not always accurate, as the [AudioServer](class_audioserver.md) does not mix audio every processed frame. To get more accurate results, add `AudioServer.get_time_since_last_mix` to the returned position.
				**Note:** This method always returns `0.0` if the `stream` is an [AudioStreamInteractive](class_audiostreaminteractive.md), since it can have multiple clips playing at once.

### `get_stream_playback()`

Returns the latest [AudioStreamPlayback](class_audiostreamplayback.md) of this node, usually the most recently created by `play`. If no sounds are playing, this method fails and returns an empty playback.

### `has_stream_playback()`

Returns `true` if any sound is active, even if `stream_paused` is set to `true`. See also `playing` and `get_stream_playback`.

### `play(from_position: float = 0.0)`

Plays a sound from the beginning, or the given `from_position` in seconds.

### `seek(to_position: float)`

Restarts all sounds to be played from the given `to_position`, in seconds. Does nothing if no sounds are playing.

### `stop()`

Stops all sounds from this node.

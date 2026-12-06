# AudioStreamPlayer2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**Plays positional sound in 2D space.**

## Description

Plays audio that is attenuated with distance to the listener.
		By default, audio is heard from the screen center. This can be changed by adding an [AudioListener2D](class_audiolistener2d.md) node to the scene and enabling it by calling `AudioListener2D.make_current` on it.
		See also [AudioStreamPlayer](class_audiostreamplayer.md) to play a sound non-positionally.
		**Note:** Hiding an [AudioStreamPlayer2D](class_audiostreamplayer2d.md) node does not disable its audio output. To temporarily disable an [AudioStreamPlayer2D](class_audiostreamplayer2d.md)'s audio output, set `volume_db` to a very low value like `-100` (which isn't audible to human hearing).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `area_mask` | `0` |
| [float](class_float.md) | `attenuation` | `1.0` |
| [bool](class_bool.md) | `autoplay` | `false` |
| [StringName](class_stringname.md) | `bus` | `&"Master"` |
| [float](class_float.md) | `max_distance` | `2000.0` |
| [int](class_int.md) | `max_polyphony` | `1` |
| [float](class_float.md) | `panning_strength` | `1.0` |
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

- **`finished()`** — Emitted when the audio stops playing.

## Property Descriptions

### `area_mask` (`int`)

Determines which [Area2D](class_area2d.md) layers affect the sound for reverb and audio bus effects. Areas can be used to redirect [AudioStream](class_audiostream.md)s so that they play in a certain audio bus. An example of how you might use this is making a "water" area so that sounds played in the water are redirected through an audio bus to make them sound like they are being played underwater.

### `attenuation` (`float`)

The volume is attenuated over distance with this as an exponent.

### `autoplay` (`bool`)

If `true`, audio plays when added to scene tree.

### `bus` (`StringName`)

Bus on which this audio is playing.
			**Note:** When setting this property, keep in mind that no validation is performed to see if the given name matches an existing bus. This is because audio bus layouts might be loaded after this property is set. If this given name can't be resolved at runtime, it will fall back to `"Master"`.

### `max_distance` (`float`)

Maximum distance from which audio is still hearable.

### `max_polyphony` (`int`)

The maximum number of sounds this node can play at the same time. Playing additional sounds after this value is reached will cut off the oldest sounds.

### `panning_strength` (`float`)

Scales the panning strength for this node by multiplying the base `ProjectSettings.audio/general/2d_panning_strength` with this factor. Higher values will pan audio from left to right more dramatically than lower values.

### `pitch_scale` (`float`)

The pitch and the tempo of the audio, as a multiplier of the audio sample's sample rate.

### `playback_type` (`int`)

The playback type of the stream player. If set other than to the default value, it will force that playback type.

### `playing` (`bool`)

If `true`, audio is playing or is queued to be played (see `play`).

### `stream` (`AudioStream`)

The [AudioStream](class_audiostream.md) object to be played.

### `stream_paused` (`bool`)

If `true`, the playback is paused. You can resume it by setting `stream_paused` to `false`.

### `volume_db` (`float`)

Base volume before attenuation, in decibels.

### `volume_linear` (`float`)

Base volume before attenuation, as a linear value.
			**Note:** This member modifies `volume_db` for convenience. The returned value is equivalent to the result of `@GlobalScope.db_to_linear` on `volume_db`. Setting this member is equivalent to setting `volume_db` to the result of `@GlobalScope.linear_to_db` on a value.

## Method Descriptions

### `get_playback_position()`

Returns the position in the [AudioStream](class_audiostream.md).

### `get_stream_playback()`

Returns the [AudioStreamPlayback](class_audiostreamplayback.md) object associated with this [AudioStreamPlayer2D](class_audiostreamplayer2d.md).

### `has_stream_playback()`

Returns whether the [AudioStreamPlayer](class_audiostreamplayer.md) can return the [AudioStreamPlayback](class_audiostreamplayback.md) object or not.

### `play(from_position: float = 0.0)`

Queues the audio to play on the next physics frame, from the given position `from_position`, in seconds.

### `seek(to_position: float)`

Sets the position from which audio will be played, in seconds.

### `stop()`

Stops the audio.

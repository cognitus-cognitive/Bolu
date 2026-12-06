# AudioStreamPlayer3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**Plays positional sound in 3D space.**

## Description

Plays audio with positional sound effects, based on the relative position of the audio listener. Positional effects include distance attenuation, directionality, and the Doppler effect. For greater realism, a low-pass filter is applied to distant sounds. This can be disabled by setting `attenuation_filter_cutoff_hz` to `20500`.
		By default, audio is heard from the camera position. This can be changed by adding an [AudioListener3D](class_audiolistener3d.md) node to the scene and enabling it by calling `AudioListener3D.make_current` on it.
		See also [AudioStreamPlayer](class_audiostreamplayer.md) to play a sound non-positionally.
		**Note:** Hiding an [AudioStreamPlayer3D](class_audiostreamplayer3d.md) node does not disable its audio output. To temporarily disable an [AudioStreamPlayer3D](class_audiostreamplayer3d.md)'s audio output, set `volume_db` to a very low value like `-100` (which isn't audible to human hearing).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `area_mask` | `0` |
| [float](class_float.md) | `attenuation_filter_cutoff_hz` | `5000.0` |
| [float](class_float.md) | `attenuation_filter_db` | `-24.0` |
| [int](class_int.md) | `attenuation_model` | `0` |
| [bool](class_bool.md) | `autoplay` | `false` |
| [StringName](class_stringname.md) | `bus` | `&"Master"` |
| [int](class_int.md) | `doppler_tracking` | `0` |
| [float](class_float.md) | `emission_angle_degrees` | `45.0` |
| [bool](class_bool.md) | `emission_angle_enabled` | `false` |
| [float](class_float.md) | `emission_angle_filter_attenuation_db` | `-12.0` |
| [float](class_float.md) | `max_db` | `3.0` |
| [float](class_float.md) | `max_distance` | `0.0` |
| [int](class_int.md) | `max_polyphony` | `1` |
| [float](class_float.md) | `panning_strength` | `1.0` |
| [float](class_float.md) | `pitch_scale` | `1.0` |
| [int](class_int.md) | `playback_type` | `0` |
| [bool](class_bool.md) | `playing` | `false` |
| [AudioStream](class_audiostream.md) | `stream` | `—` |
| [bool](class_bool.md) | `stream_paused` | `false` |
| [float](class_float.md) | `unit_size` | `10.0` |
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

## Enumerations & Constants

- [AttenuationModel] `ATTENUATION_INVERSE_DISTANCE = 0` — Attenuation of loudness according to linear distance.
- [AttenuationModel] `ATTENUATION_INVERSE_SQUARE_DISTANCE = 1` — Attenuation of loudness according to squared distance.
- [AttenuationModel] `ATTENUATION_LOGARITHMIC = 2` — Attenuation of loudness according to logarithmic distance.
- [AttenuationModel] `ATTENUATION_DISABLED = 3` — No attenuation of loudness according to distance. The sound will still be heard positionally, unlike an [AudioStreamPlayer](class_audiostreamplayer.md). `ATTENUATION_DISABLED` can be combined with a `max_distance` value greater than `0.0` to achieve linear attenuation clamped to a sphere of a defined size.
- [DopplerTracking] `DOPPLER_TRACKING_DISABLED = 0` — Disables doppler tracking.
- [DopplerTracking] `DOPPLER_TRACKING_IDLE_STEP = 1` — Executes doppler tracking during process frames (see `Node.NOTIFICATION_INTERNAL_PROCESS`).
- [DopplerTracking] `DOPPLER_TRACKING_PHYSICS_STEP = 2` — Executes doppler tracking during physics frames (see `Node.NOTIFICATION_INTERNAL_PHYSICS_PROCESS`).

## Property Descriptions

### `area_mask` (`int`)

Determines which [Area3D](class_area3d.md) layers affect the sound for reverb and audio bus effects. Areas can be used to redirect [AudioStream](class_audiostream.md)s so that they play in a certain audio bus. An example of how you might use this is making a "water" area so that sounds played in the water are redirected through an audio bus to make them sound like they are being played underwater.

### `attenuation_filter_cutoff_hz` (`float`)

The cutoff frequency of the attenuation low-pass filter, in Hz. A sound above this frequency is attenuated more than a sound below this frequency. To disable this effect, set this to `20500` as this frequency is above the human hearing limit.

### `attenuation_filter_db` (`float`)

Amount how much the filter affects the loudness, in decibels.

### `attenuation_model` (`int`)

Decides if audio should get quieter with distance linearly, quadratically, logarithmically, or not be affected by distance, effectively disabling attenuation.

### `autoplay` (`bool`)

If `true`, audio plays when the AudioStreamPlayer3D node is added to scene tree.

### `bus` (`StringName`)

The bus on which this audio is playing.
			**Note:** When setting this property, keep in mind that no validation is performed to see if the given name matches an existing bus. This is because audio bus layouts might be loaded after this property is set. If this given name can't be resolved at runtime, it will fall back to `"Master"`.

### `doppler_tracking` (`int`)

Decides in which step the Doppler effect should be calculated.
			**Note:** If `doppler_tracking` is not `DOPPLER_TRACKING_DISABLED` but the current [Camera3D](class_camera3d.md)/[AudioListener3D](class_audiolistener3d.md) has doppler tracking disabled, the Doppler effect will be heard but will not take the movement of the current listener into account. If accurate Doppler effect is desired, doppler tracking should be enabled on both the [AudioStreamPlayer3D](class_audiostreamplayer3d.md) and the current [Camera3D](class_camera3d.md)/[AudioListener3D](class_audiolistener3d.md).

### `emission_angle_degrees` (`float`)

The angle in which the audio reaches a listener unattenuated.

### `emission_angle_enabled` (`bool`)

If `true`, the audio should be attenuated according to the direction of the sound.

### `emission_angle_filter_attenuation_db` (`float`)

Attenuation factor used if listener is outside of `emission_angle_degrees` and `emission_angle_enabled` is set, in decibels.

### `max_db` (`float`)

Sets the absolute maximum of the sound level, in decibels.

### `max_distance` (`float`)

The distance past which the sound can no longer be heard at all. Only has an effect if set to a value greater than `0.0`. `max_distance` works in tandem with `unit_size`. However, unlike `unit_size` whose behavior depends on the `attenuation_model`, `max_distance` always works in a linear fashion. This can be used to prevent the [AudioStreamPlayer3D](class_audiostreamplayer3d.md) from requiring audio mixing when the listener is far away, which saves CPU resources.

### `max_polyphony` (`int`)

The maximum number of sounds this node can play at the same time. Playing additional sounds after this value is reached will cut off the oldest sounds.

### `panning_strength` (`float`)

Scales the panning strength for this node by multiplying the base `ProjectSettings.audio/general/3d_panning_strength` by this factor. If the product is `0.0` then stereo panning is disabled and the volume is the same for all channels. If the product is `1.0` then one of the channels will be muted when the sound is located exactly to the left (or right) of the listener.
			Two speaker stereo arrangements implement the [WebAudio standard for StereoPannerNode Panning](https://webaudio.github.io/web-audio-api/#stereopanner-algorithm) where the volume is cosine of half the azimuth angle to the ear.
			For other speaker arrangements such as the 5.1 and 7.1 the SPCAP (Speaker-Placement Correction Amplitude) algorithm is implemented.

### `pitch_scale` (`float`)

The pitch and the tempo of the audio, as a multiplier of the audio sample's sample rate.

### `playback_type` (`int`)

The playback type of the stream player. If set other than to the default value, it will force that playback type.

### `playing` (`bool`)

If `true`, audio is playing or is queued to be played (see `play`).

### `stream` (`AudioStream`)

The [AudioStream](class_audiostream.md) resource to be played.

### `stream_paused` (`bool`)

If `true`, the playback is paused. You can resume it by setting `stream_paused` to `false`.

### `unit_size` (`float`)

The factor for the attenuation effect. Higher values make the sound audible over a larger distance.

### `volume_db` (`float`)

The base sound level before attenuation, in decibels.

### `volume_linear` (`float`)

The base sound level before attenuation, as a linear value.
			**Note:** This member modifies `volume_db` for convenience. The returned value is equivalent to the result of `@GlobalScope.db_to_linear` on `volume_db`. Setting this member is equivalent to setting `volume_db` to the result of `@GlobalScope.linear_to_db` on a value.

## Method Descriptions

### `get_playback_position()`

Returns the position in the [AudioStream](class_audiostream.md).

### `get_stream_playback()`

Returns the [AudioStreamPlayback](class_audiostreamplayback.md) object associated with this [AudioStreamPlayer3D](class_audiostreamplayer3d.md).

### `has_stream_playback()`

Returns whether the [AudioStreamPlayer](class_audiostreamplayer.md) can return the [AudioStreamPlayback](class_audiostreamplayback.md) object or not.

### `play(from_position: float = 0.0)`

Queues the audio to play on the next physics frame, from the given position `from_position`, in seconds.

### `seek(to_position: float)`

Sets the position from which audio will be played, in seconds.

### `stop()`

Stops the audio.

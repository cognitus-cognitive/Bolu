# VideoStreamPlayback

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Internal class used by [VideoStream](class_videostream.md) to manage playback state when played from a [VideoStreamPlayer](class_videostreamplayer.md).**

## Description

This class is intended to be overridden by video decoder extensions with custom implementations of [VideoStream](class_videostream.md).

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `_get_channels() virtual const` |
| [float](class_float.md) | `_get_length() virtual const` |
| [int](class_int.md) | `_get_mix_rate() virtual const` |
| [float](class_float.md) | `_get_playback_position() virtual const` |
| [Texture2D](class_texture2d.md) | `_get_texture() virtual const` |
| [bool](class_bool.md) | `_is_paused() virtual const` |
| [bool](class_bool.md) | `_is_playing() virtual const` |
| `void` | `_play() virtual` |
| `void` | `_seek(time: float) virtual` |
| `void` | `_set_audio_track(idx: int) virtual` |
| `void` | `_set_paused(paused: bool) virtual` |
| `void` | `_stop() virtual` |
| `void` | `_update(delta: float) virtual required` |
| [int](class_int.md) | `mix_audio(num_frames: int, buffer: PackedFloat32Array = PackedFloat32Array(), offset: int = 0)` |

## Method Descriptions

### `_get_channels() virtual const`

Returns the number of audio channels.

### `_get_length() virtual const`

Returns the video duration in seconds, if known, or 0 if unknown.

### `_get_mix_rate() virtual const`

Returns the audio sample rate used for mixing.

### `_get_playback_position() virtual const`

Return the current playback timestamp. Called in response to the `VideoStreamPlayer.stream_position` getter.

### `_get_texture() virtual const`

Allocates a [Texture2D](class_texture2d.md) in which decoded video frames will be drawn.

### `_is_paused() virtual const`

Returns the paused status, as set by `_set_paused`.

### `_is_playing() virtual const`

Returns the playback state, as determined by calls to `_play` and `_stop`.

### `_play() virtual`

Called in response to `VideoStreamPlayer.autoplay` or `VideoStreamPlayer.play`. Note that manual playback may also invoke `_stop` multiple times before this method is called. `_is_playing` should return `true` once playing.

### `_seek(time: float) virtual`

Seeks to `time` seconds. Called in response to the `VideoStreamPlayer.stream_position` setter.

### `_set_audio_track(idx: int) virtual`

Select the audio track `idx`. Called when playback starts, and in response to the `VideoStreamPlayer.audio_track` setter.

### `_set_paused(paused: bool) virtual`

Set the paused status of video playback. `_is_paused` must return `paused`. Called in response to the `VideoStreamPlayer.paused` setter.

### `_stop() virtual`

Stops playback. May be called multiple times before `_play`, or in response to `VideoStreamPlayer.stop`. `_is_playing` should return `false` once stopped.

### `_update(delta: float) virtual required`

Ticks video playback for `delta` seconds. Called every frame as long as both `_is_paused` and `_is_playing` return `true`.

### `mix_audio(num_frames: int, buffer: PackedFloat32Array = PackedFloat32Array(), offset: int = 0)`

Render `num_frames` audio frames (of `_get_channels` floats each) from `buffer`, starting from index `offset` in the array. Returns the number of audio frames rendered, or -1 on error.

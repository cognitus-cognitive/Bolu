# VideoStreamPlayer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Control](class_control.md)

**A control used for video playback.**

## Description

A control used for playback of [VideoStream](class_videostream.md) resources.
		Supported video formats are [Ogg Theora](https://www.theora.org/) (`.ogv`, [VideoStreamTheora](class_videostreamtheora.md)) and any format exposed via a GDExtension plugin.
		**Warning:** On Web, video playback *will* perform poorly due to missing architecture-specific assembly optimizations.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `audio_track` | `0` |
| [bool](class_bool.md) | `autoplay` | `false` |
| [int](class_int.md) | `buffering_msec` | `500` |
| [StringName](class_stringname.md) | `bus` | `&"Master"` |
| [bool](class_bool.md) | `expand` | `false` |
| [bool](class_bool.md) | `loop` | `false` |
| [bool](class_bool.md) | `paused` | `false` |
| [float](class_float.md) | `speed_scale` | `1.0` |
| [VideoStream](class_videostream.md) | `stream` | `—` |
| [float](class_float.md) | `stream_position` | `—` |
| [float](class_float.md) | `volume` | `—` |
| [float](class_float.md) | `volume_db` | `0.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [float](class_float.md) | `get_stream_length() const` |
| [String](class_string.md) | `get_stream_name() const` |
| [Texture2D](class_texture2d.md) | `get_video_texture() const` |
| [bool](class_bool.md) | `is_playing() const` |
| `void` | `play()` |
| `void` | `stop()` |

## Signals

- **`finished()`** — Emitted when playback is finished.

## Property Descriptions

### `audio_track` (`int`)

The embedded audio track to play.

### `autoplay` (`bool`)

If `true`, playback starts when the scene loads.

### `buffering_msec` (`int`)

Amount of time in milliseconds to store in buffer while playing.

### `bus` (`StringName`)

Audio bus to use for sound playback.

### `expand` (`bool`)

If `true`, the video scales to the control size. Otherwise, the control minimum size will be automatically adjusted to match the video stream's dimensions.

### `loop` (`bool`)

If `true`, the video restarts when it reaches its end.

### `paused` (`bool`)

If `true`, the video is paused.

### `speed_scale` (`float`)

The stream's current speed scale. `1.0` is the normal speed, while `2.0` is double speed and `0.5` is half speed. A speed scale of `0.0` pauses the video, similar to setting `paused` to `true`.

### `stream` (`VideoStream`)

The assigned video stream. See description for supported formats.

### `stream_position` (`float`)

The current position of the stream, in seconds.

### `volume` (`float`)

Audio volume as a linear value.

### `volume_db` (`float`)

Audio volume in dB.

## Method Descriptions

### `get_stream_length() const`

The length of the current stream, in seconds.

### `get_stream_name() const`

Returns the video stream's name, or `"<No Stream>"` if no video stream is assigned.

### `get_video_texture() const`

Returns the current frame as a [Texture2D](class_texture2d.md).

### `is_playing() const`

Returns `true` if the video is playing.
				**Note:** The video is still considered playing if paused during playback.

### `play()`

Starts the video playback from the beginning. If the video is paused, this will not unpause the video.

### `stop()`

Stops the video playback and sets the stream position to 0.
				**Note:** Although the stream position will be set to 0, the first frame of the video stream won't become the current frame.

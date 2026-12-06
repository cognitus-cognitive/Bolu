# AudioStreamPlaybackPolyphonic

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioStreamPlayback](class_audiostreamplayback.md)

**Playback instance for [AudioStreamPolyphonic](class_audiostreampolyphonic.md).**

## Description

Playback instance for [AudioStreamPolyphonic](class_audiostreampolyphonic.md). After setting the `stream` property of [AudioStreamPlayer](class_audiostreamplayer.md), [AudioStreamPlayer2D](class_audiostreamplayer2d.md), or [AudioStreamPlayer3D](class_audiostreamplayer3d.md), the playback instance can be obtained by calling `AudioStreamPlayer.get_stream_playback`, `AudioStreamPlayer2D.get_stream_playback` or `AudioStreamPlayer3D.get_stream_playback` methods.

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `is_stream_playing(stream: int) const` |
| [int](class_int.md) | `play_stream(stream: AudioStream, from_offset: float = 0, volume_db: float = 0, pitch_scale: float = 1.0, playback_type: int = 0, bus: StringName = &"Master")` |
| `void` | `set_stream_pitch_scale(stream: int, pitch_scale: float)` |
| `void` | `set_stream_volume(stream: int, volume_db: float)` |
| `void` | `stop_stream(stream: int)` |

## Enumerations & Constants

- `INVALID_ID = -1` — Returned by `play_stream` in case it could not allocate a stream for playback.

## Method Descriptions

### `is_stream_playing(stream: int) const`

Returns `true` if the stream associated with the given integer ID is still playing. Check `play_stream` for information on when this ID becomes invalid.

### `play_stream(stream: AudioStream, from_offset: float = 0, volume_db: float = 0, pitch_scale: float = 1.0, playback_type: int = 0, bus: StringName = &"Master")`

Play an [AudioStream](class_audiostream.md) at a given offset, volume, pitch scale, playback type, and bus. Playback starts immediately.
				The return value is a unique integer ID that is associated to this playback stream and which can be used to control it.
				This ID becomes invalid when the stream ends (if it does not loop), when the [AudioStreamPlaybackPolyphonic](class_audiostreamplaybackpolyphonic.md) is stopped, or when `stop_stream` is called.
				This function returns `INVALID_ID` if the amount of streams currently playing equals `AudioStreamPolyphonic.polyphony`. If you need a higher amount of maximum polyphony, raise this value.

### `set_stream_pitch_scale(stream: int, pitch_scale: float)`

Change the stream pitch scale. The `stream` argument is an integer ID returned by `play_stream`.

### `set_stream_volume(stream: int, volume_db: float)`

Change the stream volume (in db). The `stream` argument is an integer ID returned by `play_stream`.

### `stop_stream(stream: int)`

Stop a stream. The `stream` argument is an integer ID returned by `play_stream`, which becomes invalid after calling this function.

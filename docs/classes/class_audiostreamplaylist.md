# AudioStreamPlaylist

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioStream](class_audiostream.md)

**[AudioStream](class_audiostream.md) that includes sub-streams and plays them back like a playlist.**

## Description

An audio stream that can play back sub-streams in sequence. Streams can be added to the Playlist with `set_list_stream`, and shuffled with `shuffle`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `fade_time` | `0.3` |
| [bool](class_bool.md) | `loop` | `true` |
| [bool](class_bool.md) | `shuffle` | `false` |
| [int](class_int.md) | `stream_count` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [float](class_float.md) | `get_bpm() const` |
| [AudioStream](class_audiostream.md) | `get_list_stream(stream_index: int) const` |
| `void` | `set_list_stream(stream_index: int, audio_stream: AudioStream)` |

## Enumerations & Constants

- `MAX_STREAMS = 64` — Maximum amount of streams supported in the playlist.

## Property Descriptions

### `fade_time` (`float`)

Fade time used when a stream ends, when going to the next one. Streams are expected to have an extra bit of audio after the end to help with fading.

### `loop` (`bool`)

If `true`, the playlist will loop, otherwise the playlist will end when the last stream is finished.

### `shuffle` (`bool`)

If `true`, the playlist will shuffle each time playback starts and each time it loops.

### `stream_count` (`int`)

Amount of streams in the playlist.

## Method Descriptions

### `get_bpm() const`

Returns the BPM of the playlist, which can vary depending on the clip being played.

### `get_list_stream(stream_index: int) const`

Returns the stream at playback position index.

### `set_list_stream(stream_index: int, audio_stream: AudioStream)`

Sets the stream at playback position index.

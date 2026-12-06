# AudioStreamSynchronized

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioStream](class_audiostream.md)

**Stream that can be fitted with sub-streams, which will be played in-sync.**

## Description

This is a stream that can be fitted with sub-streams, which will be played in-sync. The streams begin at exactly the same time when play is pressed, and will end when the last of them ends. If one of the sub-streams loops, then playback will continue.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `stream_count` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [AudioStream](class_audiostream.md) | `get_sync_stream(stream_index: int) const` |
| [float](class_float.md) | `get_sync_stream_volume(stream_index: int) const` |
| `void` | `set_sync_stream(stream_index: int, audio_stream: AudioStream)` |
| `void` | `set_sync_stream_volume(stream_index: int, volume_db: float)` |

## Enumerations & Constants

- `MAX_STREAMS = 32` — Maximum amount of streams that can be synchronized.

## Property Descriptions

### `stream_count` (`int`)

Set the total amount of streams that will be played back synchronized.

## Method Descriptions

### `get_sync_stream(stream_index: int) const`

Get one of the synchronized streams, by index.

### `get_sync_stream_volume(stream_index: int) const`

Get the volume of one of the synchronized streams, by index.

### `set_sync_stream(stream_index: int, audio_stream: AudioStream)`

Set one of the synchronized streams, by index.

### `set_sync_stream_volume(stream_index: int, volume_db: float)`

Set the volume of one of the synchronized streams, by index.

# AudioStreamRandomizer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioStream](class_audiostream.md)

**Wraps a pool of audio streams with pitch and volume shifting.**

## Description

Picks a random AudioStream from the pool, depending on the playback mode, and applies random pitch shifting and volume shifting during playback.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `playback_mode` | `0` |
| [float](class_float.md) | `random_pitch` | `1.0` |
| [float](class_float.md) | `random_pitch_semitones` | `0.0` |
| [float](class_float.md) | `random_volume_offset_db` | `0.0` |
| [AudioStream](class_audiostream.md) | `stream_{index}/stream` | `—` |
| [float](class_float.md) | `stream_{index}/weight` | `1.0` |
| [int](class_int.md) | `streams_count` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_stream(index: int, stream: AudioStream, weight: float = 1.0)` |
| [AudioStream](class_audiostream.md) | `get_stream(index: int) const` |
| [float](class_float.md) | `get_stream_probability_weight(index: int) const` |
| `void` | `move_stream(index_from: int, index_to: int)` |
| `void` | `remove_stream(index: int)` |
| `void` | `set_stream(index: int, stream: AudioStream)` |
| `void` | `set_stream_probability_weight(index: int, weight: float)` |

## Enumerations & Constants

- [PlaybackMode] `PLAYBACK_RANDOM_NO_REPEATS = 0` — Pick a stream at random according to the probability weights chosen for each stream, but avoid playing the same stream twice in a row whenever possible. If only 1 sound is present in the pool, the same sound will always play, effectively allowing repeats to occur.
- [PlaybackMode] `PLAYBACK_RANDOM = 1` — Pick a stream at random according to the probability weights chosen for each stream. If only 1 sound is present in the pool, the same sound will always play.
- [PlaybackMode] `PLAYBACK_SEQUENTIAL = 2` — Play streams in the order they appear in the stream pool. If only 1 sound is present in the pool, the same sound will always play.

## Property Descriptions

### `playback_mode` (`int`)

Controls how this AudioStreamRandomizer picks which AudioStream to play next.

### `random_pitch` (`float`)

The largest possible frequency multiplier of the random pitch variation. Pitch will be randomly chosen within a range of [code skip-lint]1.0 / random_pitch[/code] and [code skip-lint]random_pitch[/code]. A value of `1.0` means no variation. A value of `2.0` means pitch will be randomized between double and half.
			**Note:** Setting this property also sets `random_pitch_semitones`.

### `random_pitch_semitones` (`float`)

The largest possible distance, in semitones, of the random pitch variation. A value of `0.0` means no variation.
			**Note:** Setting this property also sets `random_pitch`.

### `random_volume_offset_db` (`float`)

The intensity of random volume variation. Volume will be increased or decreased by a random value up to [code skip-lint]random_volume_offset_db[/code]. A value of `0.0` means no variation. A value of `3.0` means volume will be randomized between `-3.0 dB` and `+3.0 dB`.

### `stream_{index}/stream` (`AudioStream`)

The [AudioStream](class_audiostream.md) at `index`.
			**Note:** `index` is a value in the `0 .. streams_count - 1` range.

### `stream_{index}/weight` (`float`)

The probability weight of the [AudioStream](class_audiostream.md) at `index`.
			**Note:** `index` is a value in the `0 .. streams_count - 1` range.

### `streams_count` (`int`)

The number of streams in the stream pool.

## Method Descriptions

### `add_stream(index: int, stream: AudioStream, weight: float = 1.0)`

Insert a stream at the specified index. If the index is less than zero, the insertion occurs at the end of the underlying pool.

### `get_stream(index: int) const`

Returns the stream at the specified index.

### `get_stream_probability_weight(index: int) const`

Returns the probability weight associated with the stream at the given index.

### `move_stream(index_from: int, index_to: int)`

Move a stream from one index to another.

### `remove_stream(index: int)`

Remove the stream at the specified index.

### `set_stream(index: int, stream: AudioStream)`

Set the AudioStream at the specified index.

### `set_stream_probability_weight(index: int, weight: float)`

Set the probability weight of the stream at the specified index. The higher this value, the more likely that the randomizer will choose this stream during random playback modes.

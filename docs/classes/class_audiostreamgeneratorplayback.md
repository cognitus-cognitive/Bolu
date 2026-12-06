# AudioStreamGeneratorPlayback

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioStreamPlaybackResampled](class_audiostreamplaybackresampled.md)

**Plays back audio generated using [AudioStreamGenerator](class_audiostreamgenerator.md).**

## Description

This class is meant to be used with [AudioStreamGenerator](class_audiostreamgenerator.md) to play back the generated audio in real-time.

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `can_push_buffer(amount: int) const` |
| `void` | `clear_buffer()` |
| [int](class_int.md) | `get_frames_available() const` |
| [int](class_int.md) | `get_skips() const` |
| [bool](class_bool.md) | `push_buffer(frames: PackedVector2Array)` |
| [bool](class_bool.md) | `push_frame(frame: Vector2)` |

## Method Descriptions

### `can_push_buffer(amount: int) const`

Returns `true` if a buffer of the size `amount` can be pushed to the audio sample data buffer without overflowing it, `false` otherwise.

### `clear_buffer()`

Clears the audio sample data buffer.

### `get_frames_available() const`

Returns the number of frames that can be pushed to the audio sample data buffer without overflowing it. If the result is `0`, the buffer is full.

### `get_skips() const`

Returns the number of times the playback skipped due to a buffer underrun in the audio sample data. This value is reset at the start of the playback.

### `push_buffer(frames: PackedVector2Array)`

Pushes several audio data frames to the buffer. This is usually more efficient than `push_frame` in C# and compiled languages via GDExtension, but `push_buffer` may be *less* efficient in GDScript.

### `push_frame(frame: Vector2)`

Pushes a single audio data frame to the buffer. This is usually less efficient than `push_buffer` in C# and compiled languages via GDExtension, but `push_frame` may be *more* efficient in GDScript.

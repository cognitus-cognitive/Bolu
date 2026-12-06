# AudioStreamPlaybackResampled

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioStreamPlayback](class_audiostreamplayback.md)

**Playback class used for resampled [AudioStream](class_audiostream.md)s.**

## Description

Playback class used to mix an [AudioStream](class_audiostream.md)'s audio samples to `AudioServer.get_mix_rate` using cubic interpolation.

## Methods

| Return | Signature |
| :--- | :--- |
| [float](class_float.md) | `_get_stream_sampling_rate() virtual required const` |
| [int](class_int.md) | `_mix_resampled(dst_buffer: AudioFrame*, frame_count: int) virtual required` |
| `void` | `begin_resample()` |

## Method Descriptions

### `_get_stream_sampling_rate() virtual required const`

Returns an [AudioStream](class_audiostream.md)'s sample rate, in Hz. Used to perform resampling.

### `_mix_resampled(dst_buffer: AudioFrame*, frame_count: int) virtual required`

Called by `begin_resample` to mix an [AudioStream](class_audiostream.md) to `AudioServer.get_mix_rate`. Uses `_get_stream_sampling_rate` as the source sample rate. Returns the number of mixed frames.

### `begin_resample()`

Called when an [AudioStream](class_audiostream.md) is played. Clears the cubic interpolation history and starts mixing by calling `_mix_resampled`.

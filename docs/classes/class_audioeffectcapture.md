# AudioEffectCapture

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioEffect](class_audioeffect.md)

**Exposes audio samples from an audio bus in real-time, such that it can be accessed as data.**

## Description

Copies all audio frames, also known as "samples" or "audio samples", from the attached audio bus into its internal ring buffer. This effect does not alter the audio. Can be used for storing real-time audio data for playback, and for creating real-time audio visualizations, like an oscilloscope.
		Application code should consume these audio frames from this ring buffer using `get_buffer` and process it as needed, for example to capture data from an [AudioStreamMicrophone](class_audiostreammicrophone.md), implement application-defined effects, or to transmit audio over the network. When capturing audio data from a microphone, the format of the samples will be stereo 32-bit floating-point PCM.
		Unlike [AudioEffectRecord](class_audioeffectrecord.md), this effect only returns the raw audio samples instead of encoding them into an [AudioStream](class_audiostream.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `buffer_length` | `0.1` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `can_get_buffer(frames: int) const` |
| `void` | `clear_buffer()` |
| [PackedVector2Array](class_packedvector2array.md) | `get_buffer(frames: int)` |
| [int](class_int.md) | `get_buffer_length_frames() const` |
| [int](class_int.md) | `get_discarded_frames() const` |
| [int](class_int.md) | `get_frames_available() const` |
| [int](class_int.md) | `get_pushed_frames() const` |

## Property Descriptions

### `buffer_length` (`float`)

Length of the internal ring buffer, in seconds. Higher values keep data around for longer, but require more memory. Value can range from 0.01 to 10.
			**Note:** Setting the buffer length will have no effect if already initialized.

## Method Descriptions

### `can_get_buffer(frames: int) const`

Returns `true` if at least `frames` samples are available to read in the internal ring buffer.

### `clear_buffer()`

Clears the internal ring buffer.
				**Note:** Calling this during a capture can cause the loss of samples which causes popping in the playback.

### `get_buffer(frames: int)`

Gets the next `frames` samples from the internal ring buffer.
				Returns a [PackedVector2Array](class_packedvector2array.md) containing exactly `frames` samples if available, or an empty [PackedVector2Array](class_packedvector2array.md) if insufficient data was available.
				The samples are signed floating-point PCM between `-1` and `1`. You will have to scale them if you want to use them as 8 or 16-bit integer samples. (`v = 0x7fff * samples`0`.x`)

### `get_buffer_length_frames() const`

Returns the total size of the internal ring buffer in number of samples.

### `get_discarded_frames() const`

Returns the number of samples discarded from the audio bus due to full buffer.

### `get_frames_available() const`

Returns the number of samples available to read using `get_buffer`.

### `get_pushed_frames() const`

Returns the number of samples inserted from the audio bus.

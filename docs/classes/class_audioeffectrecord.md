# AudioEffectRecord

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioEffect](class_audioeffect.md)

**Audio effect used for recording the sound from an audio bus.**

## Description

Allows the user to record the sound from an audio bus into an [AudioStreamWAV](class_audiostreamwav.md). When used on the Master audio bus, this includes all audio output by Bolu.
		Unlike [AudioEffectCapture](class_audioeffectcapture.md), this effect encodes the recording with the given format (8-bit, 16-bit, or compressed) instead of giving access to the raw audio samples.
		Can be used (with an [AudioStreamMicrophone](class_audiostreammicrophone.md)) to record from a microphone.
		**Note:** `ProjectSettings.audio/driver/enable_input` must be `true` for audio input to work. See also that setting's description for caveats related to permissions and operating system privacy settings.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `format` | `1` |

## Methods

| Return | Signature |
| :--- | :--- |
| [AudioStreamWAV](class_audiostreamwav.md) | `get_recording() const` |
| [bool](class_bool.md) | `is_recording_active() const` |
| `void` | `set_recording_active(record: bool)` |

## Property Descriptions

### `format` (`int`)

Specifies the format in which the sample will be recorded.

## Method Descriptions

### `get_recording() const`

Returns the recorded sample.

### `is_recording_active() const`

Returns whether the recording is active or not.

### `set_recording_active(record: bool)`

If `true`, the sound will be recorded. Note that restarting the recording will remove the previously recorded sample.

# AudioEffectDelay

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioEffect](class_audioeffect.md)

**Adds a delay audio effect to an audio bus.
		Emulates an echo by playing the input audio back after a period of time.**

## Description

A "delay" effect plays the input audio signal back after a period of time. Each repetition is called a "delay tap" or simply "tap". Delay taps may be played back multiple times to create the sound of a repeating, decaying echo. Delay effects range from a subtle echo to a pronounced blending of previous sounds with new sounds.
		See also [AudioEffectReverb](class_audioeffectreverb.md) for a blurry, continuous echo.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `dry` | `1.0` |
| [bool](class_bool.md) | `feedback_active` | `false` |
| [float](class_float.md) | `feedback_delay_ms` | `340.0` |
| [float](class_float.md) | `feedback_level_db` | `-6.0` |
| [float](class_float.md) | `feedback_lowpass` | `16000.0` |
| [bool](class_bool.md) | `tap1_active` | `true` |
| [float](class_float.md) | `tap1_delay_ms` | `250.0` |
| [float](class_float.md) | `tap1_level_db` | `-6.0` |
| [float](class_float.md) | `tap1_pan` | `0.2` |
| [bool](class_bool.md) | `tap2_active` | `true` |
| [float](class_float.md) | `tap2_delay_ms` | `500.0` |
| [float](class_float.md) | `tap2_level_db` | `-12.0` |
| [float](class_float.md) | `tap2_pan` | `-0.4` |

## Property Descriptions

### `dry` (`float`)

The volume ratio of the original audio. Value can range from 0 to 1.

### `feedback_active` (`bool`)

If `true`, feedback is enabled, repeating taps after they are played.

### `feedback_delay_ms` (`float`)

Feedback delay time in milliseconds. Value can range from 0 to 1500.

### `feedback_level_db` (`float`)

Gain for feedback, in dB. Value can range from -60 to 0.

### `feedback_lowpass` (`float`)

Low-pass filter for feedback, in Hz. Frequencies above this value are filtered out. Value can range from 1 to 16000.

### `tap1_active` (`bool`)

If `true`, the first tap will be enabled.

### `tap1_delay_ms` (`float`)

First tap delay time in milliseconds, compared to the original audio. Value can range from 0 to 1500.

### `tap1_level_db` (`float`)

Gain for the first tap, in dB. Value can range from -60 to 0.

### `tap1_pan` (`float`)

Pan position for the first tap. Negative values pan the sound to the left, positive pan to the right. Value can range from -1 to 1.

### `tap2_active` (`bool`)

If `true`, the second tap will be enabled.

### `tap2_delay_ms` (`float`)

Second tap delay time in milliseconds, compared to the original audio. Value can range from 0 to 1500.

### `tap2_level_db` (`float`)

Gain for the second tap, in dB. Value can range from -60 to 0.

### `tap2_pan` (`float`)

Pan position for the second tap. Negative values pan the sound to the left, positive pan to the right. Value can range from -1 to 1.

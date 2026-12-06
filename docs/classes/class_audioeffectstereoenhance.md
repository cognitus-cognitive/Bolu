# AudioEffectStereoEnhance

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioEffect](class_audioeffect.md)

**Adds a stereo manipulation audio effect to an audio bus.
		Controls gain of the side channels, and widens the stereo image.**

## Description

Adjusts gain of the left and right channels, and makes mono sounds stereo through phase shifting.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `pan_pullout` | `1.0` |
| [float](class_float.md) | `surround` | `0.0` |
| [float](class_float.md) | `time_pullout_ms` | `0.0` |

## Property Descriptions

### `pan_pullout` (`float`)

Gain of the side channels, if they exist. A value of 0 will downmix stereo to mono. Value can range from 0 to 4.

### `surround` (`float`)

Widens the stereo image through phase shifting in conjunction with `time_pullout_ms`. Just pans sound to the left channel if `time_pullout_ms` is 0. Value can range from 0 to 1.

### `time_pullout_ms` (`float`)

Widens the stereo image through phase shifting in conjunction with `surround`. Just delays the right channel if `surround` is 0. Value is in milliseconds, and can range from 0 to 50.

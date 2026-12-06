# AudioEffectLimiter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioEffect](class_audioeffect.md)

**Adds a soft-clip limiter audio effect to an audio bus.**

## Description

A "limiter" is an audio effect designed to stop audio signals from exceeding a specified volume threshold level, and usually works by decreasing the volume or soft-clipping the audio. Adding one in the Master bus is always recommended to prevent clipping when the volume goes above 0 dB.
		Soft clipping starts to decrease the peaks a little below the volume threshold level and progressively increases its effect as the input volume increases such that the threshold level is never exceeded.
		If hard clipping is desired, consider `AudioEffectDistortion.MODE_CLIP`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `ceiling_db` | `-0.1` |
| [float](class_float.md) | `soft_clip_db` | `2.0` |
| [float](class_float.md) | `soft_clip_ratio` | `10.0` |
| [float](class_float.md) | `threshold_db` | `0.0` |

## Property Descriptions

### `ceiling_db` (`float`)

The waveform's maximum allowed value, in dB. Value can range from -20 to -0.1.

### `soft_clip_db` (`float`)

Modifies the volume of the limited waves, in dB. Value can range from 0 to 6.

### `soft_clip_ratio` (`float`)

This property has no effect on the audio. Use [AudioEffectHardLimiter](class_audioeffecthardlimiter.md) instead, as this Limiter effect is deprecated.

### `threshold_db` (`float`)

The volume threshold level from which the limiter begins to be active, in dB. Value can range from -30 to 0.

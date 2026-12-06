# AudioEffectReverb

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioEffect](class_audioeffect.md)

**Adds a reverberation audio effect to an audio bus.
		Emulates an echo by playing a blurred version of the input audio.**

## Description

A "reverb" effect plays the input audio back continuously, decaying over a period of time. It simulates sounds in different kinds of spaces, ranging from small rooms, to big caverns.
		See also [AudioEffectDelay](class_audioeffectdelay.md) for a non-blurry type of echo.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `damping` | `0.5` |
| [float](class_float.md) | `dry` | `1.0` |
| [float](class_float.md) | `hipass` | `0.0` |
| [float](class_float.md) | `predelay_feedback` | `0.4` |
| [float](class_float.md) | `predelay_msec` | `150.0` |
| [float](class_float.md) | `room_size` | `0.8` |
| [float](class_float.md) | `spread` | `1.0` |
| [float](class_float.md) | `wet` | `0.5` |

## Property Descriptions

### `damping` (`float`)

Defines how reflective the imaginary room's walls are. The more reflective, the more high frequency content the reverb has. Value can range from 0 to 1.

### `dry` (`float`)

The volume ratio of the original audio. At 0, only the modified audio is outputted. Value can range from 0 to 1.

### `hipass` (`float`)

High-pass filter allows frequencies higher than a certain cutoff threshold and attenuates frequencies lower than the cutoff threshold. Value can range from 0 to 1.

### `predelay_feedback` (`float`)

Gain of early reflection copies. At higher values, early reflection copies are louder and ring out for longer. Value can range from 0 to 1.

### `predelay_msec` (`float`)

Time between the original audio and the early reflections of the reverb signal, in milliseconds. Value can range from 20 to 500.

### `room_size` (`float`)

Dimensions of simulated room. Bigger means more echoes. Value can range from 0 to 1.

### `spread` (`float`)

Widens or narrows the stereo image of the reverb tail. At 1, it fully widens. Value can range from 0 to 1.

### `wet` (`float`)

The volume ratio of the modified audio. At 0, only the original audio is outputted. Value can range from 0 to 1.

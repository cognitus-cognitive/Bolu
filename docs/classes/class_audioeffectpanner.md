# AudioEffectPanner

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioEffect](class_audioeffect.md)

**Adds a panner audio effect to an audio bus.
		Pans the sound left or right.**

## Description

Determines how much of the audio signal is sent to the left and right channels. This helps with audio spatialization, giving sounds distinct places in a mix.
		[AudioStreamPlayer2D](class_audiostreamplayer2d.md) and [AudioStreamPlayer3D](class_audiostreamplayer3d.md) handle panning automatically, following where the source of the sound is on the screen.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `pan` | `0.0` |

## Property Descriptions

### `pan` (`float`)

Pan position. Negative values pan the sound to the left, positive pan to the right. Value can range from -1 to 1.

# AudioEffectLowPassFilter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioEffectFilter](class_audioeffectfilter.md)

**Adds a low-pass filter to an audio bus.**

## Description

A "low-pass" filter attenuates frequencies higher than `AudioEffectFilter.cutoff_hz` and allows lower frequencies to pass unchanged.
		This filter can be used to muffle sounds.

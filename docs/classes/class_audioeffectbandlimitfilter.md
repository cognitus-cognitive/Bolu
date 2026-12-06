# AudioEffectBandLimitFilter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioEffectFilter](class_audioeffectfilter.md)

**Adds a band-limit filter to an audio bus.**

## Description

A "band-limit" filter attenuates the frequencies at `AudioEffectFilter.cutoff_hz`, and allows frequencies outside the frequency threshold to pass unchanged. It is a wider and weaker version of [AudioEffectNotchFilter](class_audioeffectnotchfilter.md), and is the opposite of [AudioEffectBandPassFilter](class_audioeffectbandpassfilter.md).
		This filter can be used to give more room for other sounds to play at that frequency.

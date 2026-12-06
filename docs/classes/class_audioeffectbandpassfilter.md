# AudioEffectBandPassFilter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioEffectFilter](class_audioeffectfilter.md)

**Adds a band-pass filter to an audio bus.**

## Description

A "band-pass" filter allows the frequencies at `AudioEffectFilter.cutoff_hz` to pass unchanged, and attenuates frequencies outside the frequency threshold. It is the opposite of [AudioEffectBandLimitFilter](class_audioeffectbandlimitfilter.md) and [AudioEffectNotchFilter](class_audioeffectnotchfilter.md).
		This filter can be used to emulate sounds coming from weak speakers.

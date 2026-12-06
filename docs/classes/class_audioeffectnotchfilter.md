# AudioEffectNotchFilter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioEffectFilter](class_audioeffectfilter.md)

**Adds a notch filter to an audio bus.**

## Description

A "notch" filter attenuates frequencies at `AudioEffectFilter.cutoff_hz` and allows frequencies outside the frequency threshold to pass unchanged. It is a narrower and stronger version of [AudioEffectBandLimitFilter](class_audioeffectbandlimitfilter.md), and is the opposite of [AudioEffectBandPassFilter](class_audioeffectbandpassfilter.md).
		This filter can be used to give more room for other sounds to play at that frequency. Because of how much it attenuates frequencies, it can also be used to completely remove undesired frequencies.

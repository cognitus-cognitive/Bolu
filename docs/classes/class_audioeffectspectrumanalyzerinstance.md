# AudioEffectSpectrumAnalyzerInstance

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioEffectInstance](class_audioeffectinstance.md)

**Queryable instance of an [AudioEffectSpectrumAnalyzer](class_audioeffectspectrumanalyzer.md).**

## Description

The runtime part of an [AudioEffectSpectrumAnalyzer](class_audioeffectspectrumanalyzer.md), which can be used to query the magnitude of a frequency range on its host bus.
		An instance of this class can be obtained with `AudioServer.get_bus_effect_instance`.

## Methods

| Return | Signature |
| :--- | :--- |
| [Vector2](class_vector2.md) | `get_magnitude_for_frequency_range(from_hz: float, to_hz: float, mode: int = 1) const` |

## Enumerations & Constants

- [MagnitudeMode] `MAGNITUDE_AVERAGE = 0` — Use the average value across the frequency range as magnitude.
- [MagnitudeMode] `MAGNITUDE_MAX = 1` — Use the maximum value of the frequency range as magnitude.

## Method Descriptions

### `get_magnitude_for_frequency_range(from_hz: float, to_hz: float, mode: int = 1) const`

Returns the magnitude of the frequencies from `from_hz` to `to_hz` in linear energy as a Vector2. The `x` component of the return value represents the left stereo channel, and `y` represents the right channel.
				`mode` determines how the frequency range will be processed.

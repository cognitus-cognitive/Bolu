# AudioEffectEQ

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioEffect](class_audioeffect.md)

**Base class for audio equalizers (EQ). Gives you control over frequencies.
		Use it to create a custom equalizer if [AudioEffectEQ6](class_audioeffecteq6.md), [AudioEffectEQ10](class_audioeffecteq10.md), or [AudioEffectEQ21](class_audioeffecteq21.md) don't fit your needs.**

## Description

An "equalizer" gives you control over the gain of frequencies in the entire spectrum, by allowing their adjustment through bands. A band is a point in the frequency spectrum, and each band means a division of the spectrum that can be adjusted.
		Use equalizers to compensate for existing deficiencies in the audio, make room for other elements, or remove undesirable frequencies. AudioEffectEQs are useful on the Master bus to balance the entire mix or give it more character. They are also useful when a game is run on a mobile device, to adjust the mix to that kind of speakers (it can be disabled when headphones are plugged in).

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_band_count() const` |
| [float](class_float.md) | `get_band_gain_db(band_idx: int) const` |
| `void` | `set_band_gain_db(band_idx: int, volume_db: float)` |

## Method Descriptions

### `get_band_count() const`

Returns the number of bands of the equalizer.

### `get_band_gain_db(band_idx: int) const`

Returns the band's gain at the specified index, in dB.

### `set_band_gain_db(band_idx: int, volume_db: float)`

Sets band's gain at the specified index, in dB.

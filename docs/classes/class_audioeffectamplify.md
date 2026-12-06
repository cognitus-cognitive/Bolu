# AudioEffectAmplify

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioEffect](class_audioeffect.md)

**Adds a volume manipulation audio effect to an audio bus.**

## Description

Increases or decreases the volume being routed through the audio bus.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `volume_db` | `0.0` |
| [float](class_float.md) | `volume_linear` | `—` |

## Property Descriptions

### `volume_db` (`float`)

Amount of amplification in dB. Positive values make the sound louder, negative values make it quieter. Value can range from -80 to 24.

### `volume_linear` (`float`)

Amount of amplification as a linear value.
			**Note:** This member modifies `volume_db` for convenience. The returned value is equivalent to the result of `@GlobalScope.db_to_linear` on `volume_db`. Setting this member is equivalent to setting `volume_db` to the result of `@GlobalScope.linear_to_db` on a value.

# PhysicalSkyMaterial

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Material](class_material.md)

**A material that defines a sky for a [Sky](class_sky.md) resource by a set of physical properties.**

## Description

The [PhysicalSkyMaterial](class_physicalskymaterial.md) uses the Preetham analytic daylight model to draw a sky based on physical properties. This results in a substantially more realistic sky than the [ProceduralSkyMaterial](class_proceduralskymaterial.md), but it is slightly slower and less flexible.
		The [PhysicalSkyMaterial](class_physicalskymaterial.md) only supports one sun. The color, energy, and direction of the sun are taken from the first [DirectionalLight3D](class_directionallight3d.md) in the scene tree.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `energy_multiplier` | `1.0` |
| [Color](class_color.md) | `ground_color` | `Color(0.1, 0.07, 0.034, 1)` |
| [float](class_float.md) | `mie_coefficient` | `0.005` |
| [Color](class_color.md) | `mie_color` | `Color(0.69, 0.729, 0.812, 1)` |
| [float](class_float.md) | `mie_eccentricity` | `0.8` |
| [Texture2D](class_texture2d.md) | `night_sky` | `—` |
| [float](class_float.md) | `rayleigh_coefficient` | `2.0` |
| [Color](class_color.md) | `rayleigh_color` | `Color(0.3, 0.405, 0.6, 1)` |
| [float](class_float.md) | `sun_disk_scale` | `1.0` |
| [float](class_float.md) | `turbidity` | `10.0` |
| [bool](class_bool.md) | `use_debanding` | `true` |

## Property Descriptions

### `energy_multiplier` (`float`)

The sky's overall brightness multiplier. Higher values result in a brighter sky.

### `ground_color` (`Color`)

Modulates the [Color](class_color.md) on the bottom half of the sky to represent the ground.

### `mie_coefficient` (`float`)

Controls the strength of [Mie scattering](https://en.wikipedia.org/wiki/Mie_scattering) for the sky. Mie scattering results from light colliding with larger particles (like water). On earth, Mie scattering results in a whitish color around the sun and horizon.

### `mie_color` (`Color`)

Controls the [Color](class_color.md) of the [Mie scattering](https://en.wikipedia.org/wiki/Mie_scattering) effect. While not physically accurate, this allows for the creation of alien-looking planets.

### `mie_eccentricity` (`float`)

Controls the direction of the [Mie scattering](https://en.wikipedia.org/wiki/Mie_scattering). A value of `1` means that when light hits a particle it's passing through straight forward. A value of `-1` means that all light is scatter backwards.

### `night_sky` (`Texture2D`)

[Texture2D](class_texture2d.md) for the night sky. This is added to the sky, so if it is bright enough, it may be visible during the day.

### `rayleigh_coefficient` (`float`)

Controls the strength of the [Rayleigh scattering](https://en.wikipedia.org/wiki/Rayleigh_scattering). Rayleigh scattering results from light colliding with small particles. It is responsible for the blue color of the sky.

### `rayleigh_color` (`Color`)

Controls the [Color](class_color.md) of the [Rayleigh scattering](https://en.wikipedia.org/wiki/Rayleigh_scattering). While not physically accurate, this allows for the creation of alien-looking planets. For example, setting this to a red [Color](class_color.md) results in a Mars-looking atmosphere with a corresponding blue sunset.

### `sun_disk_scale` (`float`)

Sets the size of the sun disk. Default value is based on Sol's perceived size from Earth.

### `turbidity` (`float`)

Sets the thickness of the atmosphere. High turbidity creates a foggy-looking atmosphere, while a low turbidity results in a clearer atmosphere.

### `use_debanding` (`bool`)

If `true`, enables debanding. Debanding adds a small amount of noise which helps reduce banding that appears from the smooth changes in color in the sky.

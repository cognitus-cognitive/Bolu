# ProceduralSkyMaterial

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Material](class_material.md)

**A material that defines a simple sky for a [Sky](class_sky.md) resource.**

## Description

[ProceduralSkyMaterial](class_proceduralskymaterial.md) provides a way to create an effective background quickly by defining procedural parameters for the sun, the sky and the ground. The sky and ground are defined by a main color, a color at the horizon, and an easing curve to interpolate between them. Suns are described by a position in the sky, a color, and a max angle from the sun at which the easing curve ends. The max angle therefore defines the size of the sun in the sky.
		[ProceduralSkyMaterial](class_proceduralskymaterial.md) supports up to 4 suns, using the color, and energy, direction, and angular distance of the first four [DirectionalLight3D](class_directionallight3d.md) nodes in the scene. This means that the suns are defined individually by the properties of their corresponding [DirectionalLight3D](class_directionallight3d.md)s and globally by `sun_angle_max` and `sun_curve`.
		[ProceduralSkyMaterial](class_proceduralskymaterial.md) uses a lightweight shader to draw the sky and is therefore suited for real-time updates. This makes it a great option for a sky that is simple and computationally cheap, but unrealistic. If you need a more realistic procedural option, use [PhysicalSkyMaterial](class_physicalskymaterial.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `energy_multiplier` | `1.0` |
| [Color](class_color.md) | `ground_bottom_color` | `Color(0.2, 0.169, 0.133, 1)` |
| [float](class_float.md) | `ground_curve` | `0.02` |
| [float](class_float.md) | `ground_energy_multiplier` | `1.0` |
| [Color](class_color.md) | `ground_horizon_color` | `Color(0.6463, 0.6558, 0.6708, 1)` |
| [Texture2D](class_texture2d.md) | `sky_cover` | `—` |
| [Color](class_color.md) | `sky_cover_modulate` | `Color(1, 1, 1, 1)` |
| [float](class_float.md) | `sky_curve` | `0.15` |
| [float](class_float.md) | `sky_energy_multiplier` | `1.0` |
| [Color](class_color.md) | `sky_horizon_color` | `Color(0.6463, 0.6558, 0.6708, 1)` |
| [Color](class_color.md) | `sky_top_color` | `Color(0.385, 0.454, 0.55, 1)` |
| [float](class_float.md) | `sun_angle_max` | `30.0` |
| [float](class_float.md) | `sun_curve` | `0.15` |
| [bool](class_bool.md) | `use_debanding` | `true` |

## Property Descriptions

### `energy_multiplier` (`float`)

The sky's overall brightness multiplier. Higher values result in a brighter sky.

### `ground_bottom_color` (`Color`)

Color of the ground at the bottom. Blends with `ground_horizon_color`.

### `ground_curve` (`float`)

How quickly the `ground_horizon_color` fades into the `ground_bottom_color`.

### `ground_energy_multiplier` (`float`)

Multiplier for ground color. A higher value will make the ground brighter.

### `ground_horizon_color` (`Color`)

Color of the ground at the horizon. Blends with `ground_bottom_color`.

### `sky_cover` (`Texture2D`)

The sky cover texture to use. This texture must use an equirectangular projection (similar to [PanoramaSkyMaterial](class_panoramaskymaterial.md)). The texture's colors will be *added* to the existing sky color, and will be multiplied by `sky_energy_multiplier` and `sky_cover_modulate`. This is mainly suited to displaying stars at night, but it can also be used to display clouds at day or night (with a non-physically-accurate look).

### `sky_cover_modulate` (`Color`)

The tint to apply to the `sky_cover` texture. This can be used to change the sky cover's colors or opacity independently of the sky energy, which is useful for day/night or weather transitions. Only effective if a texture is defined in `sky_cover`.

### `sky_curve` (`float`)

How quickly the `sky_horizon_color` fades into the `sky_top_color`.

### `sky_energy_multiplier` (`float`)

Multiplier for sky color. A higher value will make the sky brighter.

### `sky_horizon_color` (`Color`)

Color of the sky at the horizon. Blends with `sky_top_color`.

### `sky_top_color` (`Color`)

Color of the sky at the top. Blends with `sky_horizon_color`.

### `sun_angle_max` (`float`)

Distance from center of sun where it fades out completely.

### `sun_curve` (`float`)

How quickly the sun fades away between the edge of the sun disk and `sun_angle_max`.

### `use_debanding` (`bool`)

If `true`, enables debanding. Debanding adds a small amount of noise which helps reduce banding that appears from the smooth changes in color in the sky.

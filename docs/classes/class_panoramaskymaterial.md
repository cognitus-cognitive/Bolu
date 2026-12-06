# PanoramaSkyMaterial

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Material](class_material.md)

**A material that provides a special texture to a [Sky](class_sky.md), usually an HDR panorama.**

## Description

A resource referenced in a [Sky](class_sky.md) that is used to draw a background. [PanoramaSkyMaterial](class_panoramaskymaterial.md) functions similar to skyboxes in other engines, except it uses an equirectangular sky map instead of a [Cubemap](class_cubemap.md).
		Using an HDR panorama is strongly recommended for accurate, high-quality reflections. Bolu supports the Radiance HDR (`.hdr`) and OpenEXR (`.exr`) image formats for this purpose.
		You can use [this tool](https://danilw.github.io/GLSL-howto/cubemap_to_panorama_js/cubemap_to_panorama.html) to convert a cubemap to an equirectangular sky map.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `energy_multiplier` | `1.0` |
| [bool](class_bool.md) | `filter` | `true` |
| [Texture2D](class_texture2d.md) | `panorama` | `—` |

## Property Descriptions

### `energy_multiplier` (`float`)

The sky's overall brightness multiplier. Higher values result in a brighter sky.

### `filter` (`bool`)

A boolean value to determine if the background texture should be filtered or not.

### `panorama` (`Texture2D`)

[Texture2D](class_texture2d.md) to be applied to the [PanoramaSkyMaterial](class_panoramaskymaterial.md).

# GLTFSpecGloss

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Archived glTF extension for specular/glossy materials.**

## Description

KHR_materials_pbrSpecularGlossiness is an archived glTF extension. This means that it is deprecated and not recommended for new files. However, it is still supported for loading old files.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Color](class_color.md) | `diffuse_factor` | `Color(1, 1, 1, 1)` |
| [Image](class_image.md) | `diffuse_img` | `—` |
| [float](class_float.md) | `gloss_factor` | `1.0` |
| [Image](class_image.md) | `spec_gloss_img` | `—` |
| [Color](class_color.md) | `specular_factor` | `Color(1, 1, 1, 1)` |

## Property Descriptions

### `diffuse_factor` (`Color`)

The reflected diffuse factor of the material.

### `diffuse_img` (`Image`)

The diffuse texture.

### `gloss_factor` (`float`)

The glossiness or smoothness of the material.

### `spec_gloss_img` (`Image`)

The specular-glossiness texture.

### `specular_factor` (`Color`)

The specular RGB color of the material. The alpha channel is unused.

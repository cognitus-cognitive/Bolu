# OpenXRCompositionLayerEquirect

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRCompositionLayer](class_openxrcompositionlayer.md)

**An OpenXR composition layer that is rendered as an internal slice of a sphere.**

## Description

An OpenXR composition layer that allows rendering a [SubViewport](class_subviewport.md) on an internal slice of a sphere.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `central_horizontal_angle` | `1.5707964` |
| [int](class_int.md) | `fallback_segments` | `10` |
| [float](class_float.md) | `lower_vertical_angle` | `0.7853982` |
| [float](class_float.md) | `radius` | `1.0` |
| [float](class_float.md) | `upper_vertical_angle` | `0.7853982` |

## Property Descriptions

### `central_horizontal_angle` (`float`)

The central horizontal angle of the sphere. Used to set the width.

### `fallback_segments` (`int`)

The number of segments to use in the fallback mesh.

### `lower_vertical_angle` (`float`)

The lower vertical angle of the sphere. Used (together with `upper_vertical_angle`) to set the height.

### `radius` (`float`)

The radius of the sphere.

### `upper_vertical_angle` (`float`)

The upper vertical angle of the sphere. Used (together with `lower_vertical_angle`) to set the height.

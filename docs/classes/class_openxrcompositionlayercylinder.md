# OpenXRCompositionLayerCylinder

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRCompositionLayer](class_openxrcompositionlayer.md)

**An OpenXR composition layer that is rendered as an internal slice of a cylinder.**

## Description

An OpenXR composition layer that allows rendering a [SubViewport](class_subviewport.md) on an internal slice of a cylinder.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `aspect_ratio` | `1.0` |
| [float](class_float.md) | `central_angle` | `1.5707964` |
| [int](class_int.md) | `fallback_segments` | `10` |
| [float](class_float.md) | `radius` | `1.0` |

## Property Descriptions

### `aspect_ratio` (`float`)

The aspect ratio of the slice. Used to set the height relative to the width.

### `central_angle` (`float`)

The central angle of the cylinder. Used to set the width.

### `fallback_segments` (`int`)

The number of segments to use in the fallback mesh.

### `radius` (`float`)

The radius of the cylinder.

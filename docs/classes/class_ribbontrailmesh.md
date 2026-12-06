# RibbonTrailMesh

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PrimitiveMesh](class_primitivemesh.md)

**Represents a straight ribbon-shaped [PrimitiveMesh](class_primitivemesh.md) with variable width.**

## Description

[RibbonTrailMesh](class_ribbontrailmesh.md) represents a straight ribbon-shaped mesh with variable width. The ribbon is composed of a number of flat or cross-shaped sections, each with the same `section_length` and number of `section_segments`. A `curve` is sampled along the total length of the ribbon, meaning that the curve determines the size of the ribbon along its length.
		This primitive mesh is usually used for particle trails.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Curve](class_curve.md) | `curve` | `—` |
| [float](class_float.md) | `section_length` | `0.2` |
| [int](class_int.md) | `section_segments` | `3` |
| [int](class_int.md) | `sections` | `5` |
| [int](class_int.md) | `shape` | `1` |
| [float](class_float.md) | `size` | `1.0` |

## Enumerations & Constants

- [Shape] `SHAPE_FLAT = 0` — Gives the mesh a single flat face.
- [Shape] `SHAPE_CROSS = 1` — Gives the mesh two perpendicular flat faces, making a cross shape.

## Property Descriptions

### `curve` (`Curve`)

Determines the size of the ribbon along its length. The size of a particular section segment is obtained by multiplying the baseline `size` by the value of this curve at the given distance. For values smaller than `0`, the faces will be inverted. Should be a unit [Curve](class_curve.md).

### `section_length` (`float`)

The length of a section of the ribbon.

### `section_segments` (`int`)

The number of segments in a section. The `curve` is sampled on each segment to determine its size. Higher values result in a more detailed ribbon at the cost of performance.

### `sections` (`int`)

The total number of sections on the ribbon.

### `shape` (`int`)

Determines the shape of the ribbon.

### `size` (`float`)

The baseline size of the ribbon. The size of a particular section segment is obtained by multiplying this size by the value of the `curve` at the given distance.

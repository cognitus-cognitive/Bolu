# SphereMesh

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PrimitiveMesh](class_primitivemesh.md)

**Class representing a spherical [PrimitiveMesh](class_primitivemesh.md).**

## Description

Class representing a spherical [PrimitiveMesh](class_primitivemesh.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `height` | `1.0` |
| [bool](class_bool.md) | `is_hemisphere` | `false` |
| [int](class_int.md) | `radial_segments` | `64` |
| [float](class_float.md) | `radius` | `0.5` |
| [int](class_int.md) | `rings` | `32` |

## Property Descriptions

### `height` (`float`)

Full height of the sphere.

### `is_hemisphere` (`bool`)

If `true`, a hemisphere is created rather than a full sphere.
			**Note:** To get a regular hemisphere, the height and radius of the sphere must be equal.

### `radial_segments` (`int`)

Number of radial segments on the sphere.

### `radius` (`float`)

Radius of sphere.

### `rings` (`int`)

Number of segments along the height of the sphere.

# CapsuleMesh

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PrimitiveMesh](class_primitivemesh.md)

**Class representing a capsule-shaped [PrimitiveMesh](class_primitivemesh.md).**

## Description

Class representing a capsule-shaped [PrimitiveMesh](class_primitivemesh.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `height` | `2.0` |
| [int](class_int.md) | `radial_segments` | `64` |
| [float](class_float.md) | `radius` | `0.5` |
| [int](class_int.md) | `rings` | `8` |

## Property Descriptions

### `height` (`float`)

Total height of the capsule mesh (including the hemispherical ends).
			**Note:** The `height` of a capsule must be at least twice its `radius`. Otherwise, the capsule becomes a circle. If the `height` is less than twice the `radius`, the properties adjust to a valid value.

### `radial_segments` (`int`)

Number of radial segments on the capsule mesh.

### `radius` (`float`)

Radius of the capsule mesh.
			**Note:** The `radius` of a capsule cannot be greater than half of its `height`. Otherwise, the capsule becomes a circle. If the `radius` is greater than half of the `height`, the properties adjust to a valid value.

### `rings` (`int`)

Number of rings along the height of the capsule.

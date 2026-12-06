# PrismMesh

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PrimitiveMesh](class_primitivemesh.md)

**Class representing a prism-shaped [PrimitiveMesh](class_primitivemesh.md).**

## Description

Class representing a prism-shaped [PrimitiveMesh](class_primitivemesh.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `left_to_right` | `0.5` |
| [Vector3](class_vector3.md) | `size` | `Vector3(1, 1, 1)` |
| [int](class_int.md) | `subdivide_depth` | `0` |
| [int](class_int.md) | `subdivide_height` | `0` |
| [int](class_int.md) | `subdivide_width` | `0` |

## Property Descriptions

### `left_to_right` (`float`)

Displacement of the upper edge along the X axis. 0.0 positions edge straight above the bottom-left edge.

### `size` (`Vector3`)

Size of the prism.

### `subdivide_depth` (`int`)

Number of added edge loops along the Z axis.

### `subdivide_height` (`int`)

Number of added edge loops along the Y axis.

### `subdivide_width` (`int`)

Number of added edge loops along the X axis.

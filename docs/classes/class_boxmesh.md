# BoxMesh

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PrimitiveMesh](class_primitivemesh.md)

**Generate an axis-aligned box [PrimitiveMesh](class_primitivemesh.md).**

## Description

Generate an axis-aligned box [PrimitiveMesh](class_primitivemesh.md).
		The box's UV layout is arranged in a 3×2 layout that allows texturing each face individually. To apply the same texture on all faces, change the material's UV property to `Vector3(3, 2, 1)`. This is equivalent to adding `UV *= vec2(3.0, 2.0)` in a vertex shader.
		**Note:** When using a large textured [BoxMesh](class_boxmesh.md) (e.g. as a floor), you may stumble upon UV jittering issues depending on the camera angle. To solve this, increase `subdivide_depth`, `subdivide_height` and `subdivide_width` until you no longer notice UV jittering.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector3](class_vector3.md) | `size` | `Vector3(1, 1, 1)` |
| [int](class_int.md) | `subdivide_depth` | `0` |
| [int](class_int.md) | `subdivide_height` | `0` |
| [int](class_int.md) | `subdivide_width` | `0` |

## Property Descriptions

### `size` (`Vector3`)

The box's width, height and depth.

### `subdivide_depth` (`int`)

Number of extra edge loops inserted along the Z axis.

### `subdivide_height` (`int`)

Number of extra edge loops inserted along the Y axis.

### `subdivide_width` (`int`)

Number of extra edge loops inserted along the X axis.

# PlaneMesh

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PrimitiveMesh](class_primitivemesh.md)

**Class representing a planar [PrimitiveMesh](class_primitivemesh.md).**

## Description

Class representing a planar [PrimitiveMesh](class_primitivemesh.md). This flat mesh does not have a thickness. By default, this mesh is aligned on the X and Z axes; this default rotation isn't suited for use with billboarded materials. For billboarded materials, change `orientation` to `FACE_Z`.
		**Note:** When using a large textured [PlaneMesh](class_planemesh.md) (e.g. as a floor), you may stumble upon UV jittering issues depending on the camera angle. To solve this, increase `subdivide_depth` and `subdivide_width` until you no longer notice UV jittering.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector3](class_vector3.md) | `center_offset` | `Vector3(0, 0, 0)` |
| [int](class_int.md) | `orientation` | `1` |
| [Vector2](class_vector2.md) | `size` | `Vector2(2, 2)` |
| [int](class_int.md) | `subdivide_depth` | `0` |
| [int](class_int.md) | `subdivide_width` | `0` |

## Enumerations & Constants

- [Orientation] `FACE_X = 0` — [PlaneMesh](class_planemesh.md) will face the positive X-axis.
- [Orientation] `FACE_Y = 1` — [PlaneMesh](class_planemesh.md) will face the positive Y-axis. This matches the behavior of the [PlaneMesh](class_planemesh.md) in Bolu 3.x.
- [Orientation] `FACE_Z = 2` — [PlaneMesh](class_planemesh.md) will face the positive Z-axis. This matches the behavior of the QuadMesh in Bolu 3.x.

## Property Descriptions

### `center_offset` (`Vector3`)

Offset of the generated plane. Useful for particles.

### `orientation` (`int`)

Direction that the [PlaneMesh](class_planemesh.md) is facing.

### `size` (`Vector2`)

Size of the generated plane.

### `subdivide_depth` (`int`)

Number of subdivision along the Z axis.

### `subdivide_width` (`int`)

Number of subdivision along the X axis.

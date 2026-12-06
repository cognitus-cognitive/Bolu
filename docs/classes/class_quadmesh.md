# QuadMesh

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PlaneMesh](class_planemesh.md)

**Class representing a square mesh facing the camera.**

## Description

Class representing a square [PrimitiveMesh](class_primitivemesh.md). This flat mesh does not have a thickness. By default, this mesh is aligned on the X and Y axes; this rotation is more suited for use with billboarded materials. A [QuadMesh](class_quadmesh.md) is equivalent to a [PlaneMesh](class_planemesh.md) except its default `PlaneMesh.orientation` is `PlaneMesh.FACE_Z`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `orientation` | `2` |
| [Vector2](class_vector2.md) | `size` | `Vector2(1, 1)` |

## Property Descriptions

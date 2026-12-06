# CSGSphere3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [CSGPrimitive3D](class_csgprimitive3d.md)

**A CSG Sphere shape.**

## Description

This node allows you to create a sphere for use with the CSG system.
		**Note:** CSG nodes are intended to be used for level prototyping. Creating CSG nodes has a significant CPU cost compared to creating a [MeshInstance3D](class_meshinstance3d.md) with a [PrimitiveMesh](class_primitivemesh.md). Moving a CSG node within another CSG node also has a significant CPU cost, so it should be avoided during gameplay.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Material](class_material.md) | `material` | `—` |
| [int](class_int.md) | `radial_segments` | `12` |
| [float](class_float.md) | `radius` | `0.5` |
| [int](class_int.md) | `rings` | `6` |
| [bool](class_bool.md) | `smooth_faces` | `true` |

## Property Descriptions

### `material` (`Material`)

The material used to render the sphere.

### `radial_segments` (`int`)

Number of vertical slices for the sphere.

### `radius` (`float`)

Radius of the sphere.

### `rings` (`int`)

Number of horizontal slices for the sphere.

### `smooth_faces` (`bool`)

If `true` the normals of the sphere are set to give a smooth effect making the sphere seem rounded. If `false` the sphere will have a flat shaded look.

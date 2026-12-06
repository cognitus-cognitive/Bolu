# CSGTorus3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [CSGPrimitive3D](class_csgprimitive3d.md)

**A CSG Torus shape.**

## Description

This node allows you to create a torus for use with the CSG system.
		**Note:** CSG nodes are intended to be used for level prototyping. Creating CSG nodes has a significant CPU cost compared to creating a [MeshInstance3D](class_meshinstance3d.md) with a [PrimitiveMesh](class_primitivemesh.md). Moving a CSG node within another CSG node also has a significant CPU cost, so it should be avoided during gameplay.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `inner_radius` | `0.5` |
| [Material](class_material.md) | `material` | `—` |
| [float](class_float.md) | `outer_radius` | `1.0` |
| [int](class_int.md) | `ring_sides` | `6` |
| [int](class_int.md) | `sides` | `8` |
| [bool](class_bool.md) | `smooth_faces` | `true` |

## Property Descriptions

### `inner_radius` (`float`)

The inner radius of the torus.

### `material` (`Material`)

The material used to render the torus.

### `outer_radius` (`float`)

The outer radius of the torus.

### `ring_sides` (`int`)

The number of edges each ring of the torus is constructed of.

### `sides` (`int`)

The number of slices the torus is constructed of.

### `smooth_faces` (`bool`)

If `true` the normals of the torus are set to give a smooth effect making the torus seem rounded. If `false` the torus will have a flat shaded look.

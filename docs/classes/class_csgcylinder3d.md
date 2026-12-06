# CSGCylinder3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [CSGPrimitive3D](class_csgprimitive3d.md)

**A CSG Cylinder shape.**

## Description

This node allows you to create a cylinder (or cone) for use with the CSG system.
		**Note:** CSG nodes are intended to be used for level prototyping. Creating CSG nodes has a significant CPU cost compared to creating a [MeshInstance3D](class_meshinstance3d.md) with a [PrimitiveMesh](class_primitivemesh.md). Moving a CSG node within another CSG node also has a significant CPU cost, so it should be avoided during gameplay.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `cone` | `false` |
| [float](class_float.md) | `height` | `2.0` |
| [Material](class_material.md) | `material` | `—` |
| [float](class_float.md) | `radius` | `0.5` |
| [int](class_int.md) | `sides` | `8` |
| [bool](class_bool.md) | `smooth_faces` | `true` |

## Property Descriptions

### `cone` (`bool`)

If `true` a cone is created, the `radius` will only apply to one side.

### `height` (`float`)

The height of the cylinder.

### `material` (`Material`)

The material used to render the cylinder.

### `radius` (`float`)

The radius of the cylinder.

### `sides` (`int`)

The number of sides of the cylinder, the higher this number the more detail there will be in the cylinder.

### `smooth_faces` (`bool`)

If `true` the normals of the cylinder are set to give a smooth effect making the cylinder seem rounded. If `false` the cylinder will have a flat shaded look.

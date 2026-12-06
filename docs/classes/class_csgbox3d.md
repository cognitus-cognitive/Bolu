# CSGBox3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [CSGPrimitive3D](class_csgprimitive3d.md)

**A CSG Box shape.**

## Description

This node allows you to create a box for use with the CSG system.
		**Note:** CSG nodes are intended to be used for level prototyping. Creating CSG nodes has a significant CPU cost compared to creating a [MeshInstance3D](class_meshinstance3d.md) with a [PrimitiveMesh](class_primitivemesh.md). Moving a CSG node within another CSG node also has a significant CPU cost, so it should be avoided during gameplay.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Material](class_material.md) | `material` | `—` |
| [Vector3](class_vector3.md) | `size` | `Vector3(1, 1, 1)` |

## Property Descriptions

### `material` (`Material`)

The material used to render the box.

### `size` (`Vector3`)

The box's width, height and depth.

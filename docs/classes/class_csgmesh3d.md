# CSGMesh3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [CSGPrimitive3D](class_csgprimitive3d.md)

**A CSG Mesh shape that uses a mesh resource.**

## Description

This CSG node allows you to use any mesh resource as a CSG shape, provided it is *manifold*. A manifold shape is closed, does not self-intersect, does not contain internal faces and has no edges that connect to more than two faces. See also [CSGPolygon3D](class_csgpolygon3d.md) for drawing 2D extruded polygons to be used as CSG nodes.
		**Note:** CSG nodes are intended to be used for level prototyping. Creating CSG nodes has a significant CPU cost compared to creating a [MeshInstance3D](class_meshinstance3d.md) with a [PrimitiveMesh](class_primitivemesh.md). Moving a CSG node within another CSG node also has a significant CPU cost, so it should be avoided during gameplay.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Material](class_material.md) | `material` | `—` |
| [Mesh](class_mesh.md) | `mesh` | `—` |

## Property Descriptions

### `material` (`Material`)

The [Material](class_material.md) used in drawing the CSG shape.

### `mesh` (`Mesh`)

The [Mesh](class_mesh.md) resource to use as a CSG shape.
			**Note:** Some [Mesh](class_mesh.md) types such as [PlaneMesh](class_planemesh.md), [PointMesh](class_pointmesh.md), [QuadMesh](class_quadmesh.md), and [RibbonTrailMesh](class_ribbontrailmesh.md) are excluded from the type hint for this property, as these primitives are non-*manifold* and thus not compatible with the CSG algorithm.
			**Note:** When using an [ArrayMesh](class_arraymesh.md), all vertex attributes except `Mesh.ARRAY_VERTEX`, `Mesh.ARRAY_NORMAL` and `Mesh.ARRAY_TEX_UV` are left unused. Only `Mesh.ARRAY_VERTEX` and `Mesh.ARRAY_TEX_UV` will be passed to the GPU.
			`Mesh.ARRAY_NORMAL` is only used to determine which faces require the use of flat shading. By default, CSGMesh will ignore the mesh's vertex normals, recalculate them for each vertex and use a smooth shader. If a flat shader is required for a face, ensure that all vertex normals of the face are approximately equal.

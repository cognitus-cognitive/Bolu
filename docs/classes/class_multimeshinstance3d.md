# MultiMeshInstance3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [GeometryInstance3D](class_geometryinstance3d.md)

**Node that instances a [MultiMesh](class_multimesh.md).**

## Description

[MultiMeshInstance3D](class_multimeshinstance3d.md) is a specialized node to instance [GeometryInstance3D](class_geometryinstance3d.md)s based on a [MultiMesh](class_multimesh.md) resource.
		This is useful to optimize the rendering of a high number of instances of a given mesh (for example trees in a forest or grass strands).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [MultiMesh](class_multimesh.md) | `multimesh` | `—` |

## Property Descriptions

### `multimesh` (`MultiMesh`)

The [MultiMesh](class_multimesh.md) resource that will be used and shared among all instances of the [MultiMeshInstance3D](class_multimeshinstance3d.md).

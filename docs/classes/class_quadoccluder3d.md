# QuadOccluder3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Occluder3D](class_occluder3d.md)

**Flat plane shape for use with occlusion culling in [OccluderInstance3D](class_occluderinstance3d.md).**

## Description

[QuadOccluder3D](class_quadoccluder3d.md) stores a flat plane shape that can be used by the engine's occlusion culling system. See also [PolygonOccluder3D](class_polygonoccluder3d.md) if you need to customize the quad's shape.
		See [OccluderInstance3D](class_occluderinstance3d.md)'s documentation for instructions on setting up occlusion culling.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector2](class_vector2.md) | `size` | `Vector2(1, 1)` |

## Property Descriptions

### `size` (`Vector2`)

The quad's size in 3D units.

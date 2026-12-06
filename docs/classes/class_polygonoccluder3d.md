# PolygonOccluder3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Occluder3D](class_occluder3d.md)

**Flat 2D polygon shape for use with occlusion culling in [OccluderInstance3D](class_occluderinstance3d.md).**

## Description

[PolygonOccluder3D](class_polygonoccluder3d.md) stores a polygon shape that can be used by the engine's occlusion culling system. When an [OccluderInstance3D](class_occluderinstance3d.md) with a [PolygonOccluder3D](class_polygonoccluder3d.md) is selected in the editor, an editor will appear at the top of the 3D viewport so you can add/remove points. All points must be placed on the same 2D plane, which means it is not possible to create arbitrary 3D shapes with a single [PolygonOccluder3D](class_polygonoccluder3d.md). To use arbitrary 3D shapes as occluders, use [ArrayOccluder3D](class_arrayoccluder3d.md) or [OccluderInstance3D](class_occluderinstance3d.md)'s baking feature instead.
		See [OccluderInstance3D](class_occluderinstance3d.md)'s documentation for instructions on setting up occlusion culling.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [PackedVector2Array](class_packedvector2array.md) | `polygon` | `PackedVector2Array()` |

## Property Descriptions

### `polygon` (`PackedVector2Array`)

The polygon to use for occlusion culling. The polygon can be convex or concave, but it should have as few points as possible to maximize performance.
			The polygon must *not* have intersecting lines. Otherwise, triangulation will fail (with an error message printed).

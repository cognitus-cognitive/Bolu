# ArrayOccluder3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Occluder3D](class_occluder3d.md)

**3D polygon shape for use with occlusion culling in [OccluderInstance3D](class_occluderinstance3d.md).**

## Description

[ArrayOccluder3D](class_arrayoccluder3d.md) stores an arbitrary 3D polygon shape that can be used by the engine's occlusion culling system. This is analogous to [ArrayMesh](class_arraymesh.md), but for occluders.
		See [OccluderInstance3D](class_occluderinstance3d.md)'s documentation for instructions on setting up occlusion culling.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [PackedInt32Array](class_packedint32array.md) | `indices` | `PackedInt32Array()` |
| [PackedVector3Array](class_packedvector3array.md) | `vertices` | `PackedVector3Array()` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `set_arrays(vertices: PackedVector3Array, indices: PackedInt32Array)` |

## Property Descriptions

### `indices` (`PackedInt32Array`)

The occluder's index position. Indices determine which points from the `vertices` array should be drawn, and in which order.
			**Note:** The occluder is always updated after setting this value. If creating occluders procedurally, consider using `set_arrays` instead to avoid updating the occluder twice when it's created.

### `vertices` (`PackedVector3Array`)

The occluder's vertex positions in local 3D coordinates.
			**Note:** The occluder is always updated after setting this value. If creating occluders procedurally, consider using `set_arrays` instead to avoid updating the occluder twice when it's created.

## Method Descriptions

### `set_arrays(vertices: PackedVector3Array, indices: PackedInt32Array)`

Sets `indices` and `vertices`, while updating the final occluder only once after both values are set.

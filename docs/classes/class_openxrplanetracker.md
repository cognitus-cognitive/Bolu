# OpenXRPlaneTracker

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [OpenXRSpatialEntityTracker](class_openxrspatialentitytracker.md)

**Spatial entity tracker for our spatial entity plane tracking extension.**

## Description

Spatial entity tracker for our OpenXR spatial entity plane tracking extension. These trackers identify entities in our real space such as walls, floors, tables, etc. and map their location to our virtual space.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector2](class_vector2.md) | `bounds_size` | `Vector2(0, 0)` |
| [int](class_int.md) | `plane_alignment` | `0` |
| [String](class_string.md) | `plane_label` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `clear_mesh_data()` |
| [Mesh](class_mesh.md) | `get_mesh()` |
| [Transform3D](class_transform3d.md) | `get_mesh_offset() const` |
| [Shape3D](class_shape3d.md) | `get_shape(thickness: float = 0.01)` |
| `void` | `set_mesh_data(origin: Transform3D, vertices: PackedVector2Array, indices: PackedInt32Array = PackedInt32Array())` |

## Signals

- **`mesh_changed()`** — Emitted when our mesh data has changed the mesh instance and collision needs to be updated.

## Property Descriptions

### `bounds_size` (`Vector2`)

The bounding size of the plane. This is a 2D size.

### `plane_alignment` (`int`)

The main alignment in space of this plane.

### `plane_label` (`String`)

The semantic label for this plane.

## Method Descriptions

### `clear_mesh_data()`

Clears the mesh data for this tracker. You should only call this if you are handling your own discovery logic.

### `get_mesh()`

Gets a mesh created from either the mesh data or from our bounding size for this plane.

### `get_mesh_offset() const`

Gets the transform by which to offset the mesh and collision shape from our pose to display these correctly.

### `get_shape(thickness: float = 0.01)`

Gets a collision shape built either from the mesh data or from our bounding size for this plane.

### `set_mesh_data(origin: Transform3D, vertices: PackedVector2Array, indices: PackedInt32Array = PackedInt32Array())`

Sets the mesh data for this plane. You should only call this if you are handling your own discovery logic.

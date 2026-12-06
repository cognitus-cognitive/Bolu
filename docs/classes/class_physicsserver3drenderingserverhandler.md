# PhysicsServer3DRenderingServerHandler

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**A class used to provide `PhysicsServer3DExtension._soft_body_update_rendering_server` with a rendering handler for soft bodies.**

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_set_aabb(aabb: AABB) virtual required` |
| `void` | `_set_normal(vertex_id: int, normal: Vector3) virtual required` |
| `void` | `_set_vertex(vertex_id: int, vertex: Vector3) virtual required` |
| `void` | `set_aabb(aabb: AABB)` |
| `void` | `set_normal(vertex_id: int, normal: Vector3)` |
| `void` | `set_vertex(vertex_id: int, vertex: Vector3)` |

## Method Descriptions

### `_set_aabb(aabb: AABB) virtual required`

Called by the [PhysicsServer3D](class_physicsserver3d.md) to set the bounding box for the [SoftBody3D](class_softbody3d.md).

### `_set_normal(vertex_id: int, normal: Vector3) virtual required`

Called by the [PhysicsServer3D](class_physicsserver3d.md) to set the normal for the [SoftBody3D](class_softbody3d.md) vertex at the index specified by `vertex_id`.
				**Note:** The `normal` parameter used to be of type `const void*` prior to Bolu 4.2.

### `_set_vertex(vertex_id: int, vertex: Vector3) virtual required`

Called by the [PhysicsServer3D](class_physicsserver3d.md) to set the position for the [SoftBody3D](class_softbody3d.md) vertex at the index specified by `vertex_id`.
				**Note:** The `vertex` parameter used to be of type `const void*` prior to Bolu 4.2.

### `set_aabb(aabb: AABB)`

Sets the bounding box for the [SoftBody3D](class_softbody3d.md).

### `set_normal(vertex_id: int, normal: Vector3)`

Sets the normal for the [SoftBody3D](class_softbody3d.md) vertex at the index specified by `vertex_id`.

### `set_vertex(vertex_id: int, vertex: Vector3)`

Sets the position for the [SoftBody3D](class_softbody3d.md) vertex at the index specified by `vertex_id`.

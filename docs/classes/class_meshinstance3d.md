# MeshInstance3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [GeometryInstance3D](class_geometryinstance3d.md)

**Node that instances meshes into a scenario.**

## Description

MeshInstance3D is a node that takes a [Mesh](class_mesh.md) resource and adds it to the current scenario by creating an instance of it. This is the class most often used to render 3D geometry and can be used to instance a single [Mesh](class_mesh.md) in many places. This allows reusing geometry, which can save on resources. When a [Mesh](class_mesh.md) has to be instantiated more than thousands of times at close proximity, consider using a [MultiMesh](class_multimesh.md) in a [MultiMeshInstance3D](class_multimeshinstance3d.md) instead.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Mesh](class_mesh.md) | `mesh` | `—` |
| [NodePath](class_nodepath.md) | `skeleton` | `NodePath("")` |
| [Skin](class_skin.md) | `skin` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| [ArrayMesh](class_arraymesh.md) | `bake_mesh_from_current_blend_shape_mix(existing: ArrayMesh = null)` |
| [ArrayMesh](class_arraymesh.md) | `bake_mesh_from_current_skeleton_pose(existing: ArrayMesh = null)` |
| `void` | `create_convex_collision(clean: bool = true, simplify: bool = false)` |
| `void` | `create_debug_tangents()` |
| `void` | `create_multiple_convex_collisions(settings: MeshConvexDecompositionSettings = null)` |
| `void` | `create_trimesh_collision()` |
| [int](class_int.md) | `find_blend_shape_by_name(name: StringName)` |
| [Material](class_material.md) | `get_active_material(surface: int) const` |
| [int](class_int.md) | `get_blend_shape_count() const` |
| [float](class_float.md) | `get_blend_shape_value(blend_shape_idx: int) const` |
| [SkinReference](class_skinreference.md) | `get_skin_reference() const` |
| [Material](class_material.md) | `get_surface_override_material(surface: int) const` |
| [int](class_int.md) | `get_surface_override_material_count() const` |
| `void` | `set_blend_shape_value(blend_shape_idx: int, value: float)` |
| `void` | `set_surface_override_material(surface: int, material: Material)` |

## Property Descriptions

### `mesh` (`Mesh`)

The [Mesh](class_mesh.md) resource for the instance.

### `skeleton` (`NodePath`)

[NodePath](class_nodepath.md) to the [Skeleton3D](class_skeleton3d.md) associated with the instance.
			**Note:** The default value of this property has changed in Bolu 4.6. Enable `ProjectSettings.animation/compatibility/default_parent_skeleton_in_mesh_instance_3d` if the old behavior is needed for compatibility.

### `skin` (`Skin`)

The [Skin](class_skin.md) to be used by this instance.

## Method Descriptions

### `bake_mesh_from_current_blend_shape_mix(existing: ArrayMesh = null)`

Takes a snapshot from the current [ArrayMesh](class_arraymesh.md) with all blend shapes applied according to their current weights and bakes it to the provided `existing` mesh. If no `existing` mesh is provided a new [ArrayMesh](class_arraymesh.md) is created, baked and returned. Mesh surface materials are not copied.
				**Performance:** [Mesh](class_mesh.md) data needs to be received from the GPU, stalling the [RenderingServer](class_renderingserver.md) in the process.

### `bake_mesh_from_current_skeleton_pose(existing: ArrayMesh = null)`

Takes a snapshot of the current animated skeleton pose of the skinned mesh and bakes it to the provided `existing` mesh. If no `existing` mesh is provided a new [ArrayMesh](class_arraymesh.md) is created, baked, and returned. Requires a skeleton with a registered skin to work. Blendshapes are ignored. Mesh surface materials are not copied.
				**Performance:** [Mesh](class_mesh.md) data needs to be retrieved from the GPU, stalling the [RenderingServer](class_renderingserver.md) in the process.

### `create_convex_collision(clean: bool = true, simplify: bool = false)`

This helper creates a [StaticBody3D](class_staticbody3d.md) child node with a [ConvexPolygonShape3D](class_convexpolygonshape3d.md) collision shape calculated from the mesh geometry. It's mainly used for testing.
				If `clean` is `true` (default), duplicate and interior vertices are removed automatically. You can set it to `false` to make the process faster if not needed.
				If `simplify` is `true`, the geometry can be further simplified to reduce the number of vertices. Disabled by default.

### `create_debug_tangents()`

This helper creates a [MeshInstance3D](class_meshinstance3d.md) child node with gizmos at every vertex calculated from the mesh geometry. It's mainly used for testing.

### `create_multiple_convex_collisions(settings: MeshConvexDecompositionSettings = null)`

This helper creates a [StaticBody3D](class_staticbody3d.md) child node with multiple [ConvexPolygonShape3D](class_convexpolygonshape3d.md) collision shapes calculated from the mesh geometry via convex decomposition. The convex decomposition operation can be controlled with parameters from the optional `settings`.

### `create_trimesh_collision()`

This helper creates a [StaticBody3D](class_staticbody3d.md) child node with a [ConcavePolygonShape3D](class_concavepolygonshape3d.md) collision shape calculated from the mesh geometry. It's mainly used for testing.

### `find_blend_shape_by_name(name: StringName)`

Returns the index of the blend shape with the given `name`. Returns `-1` if no blend shape with this name exists, including when `mesh` is `null`.

### `get_active_material(surface: int) const`

Returns the [Material](class_material.md) that will be used by the [Mesh](class_mesh.md) when drawing. This can return the `GeometryInstance3D.material_override`, the surface override [Material](class_material.md) defined in this [MeshInstance3D](class_meshinstance3d.md), or the surface [Material](class_material.md) defined in the `mesh`. For example, if `GeometryInstance3D.material_override` is used, all surfaces will return the override material.
				Returns `null` if no material is active, including when `mesh` is `null`.

### `get_blend_shape_count() const`

Returns the number of blend shapes available. Produces an error if `mesh` is `null`.

### `get_blend_shape_value(blend_shape_idx: int) const`

Returns the value of the blend shape at the given `blend_shape_idx`. Returns `0.0` and produces an error if `mesh` is `null` or doesn't have a blend shape at that index.

### `get_skin_reference() const`

Returns the internal [SkinReference](class_skinreference.md) containing the skeleton's [RID](class_rid.md) attached to this RID. See also `Resource.get_rid`, `SkinReference.get_skeleton`, and `RenderingServer.instance_attach_skeleton`.

### `get_surface_override_material(surface: int) const`

Returns the override [Material](class_material.md) for the specified `surface` of the [Mesh](class_mesh.md) resource. See also `get_surface_override_material_count`.
				**Note:** This returns the [Material](class_material.md) associated to the [MeshInstance3D](class_meshinstance3d.md)'s Surface Material Override properties, not the material within the [Mesh](class_mesh.md) resource. To get the material within the [Mesh](class_mesh.md) resource, use `Mesh.surface_get_material` instead.

### `get_surface_override_material_count() const`

Returns the number of surface override materials. This is equivalent to `Mesh.get_surface_count`. See also `get_surface_override_material`.

### `set_blend_shape_value(blend_shape_idx: int, value: float)`

Sets the value of the blend shape at `blend_shape_idx` to `value`. Produces an error if `mesh` is `null` or doesn't have a blend shape at that index.

### `set_surface_override_material(surface: int, material: Material)`

Sets the override `material` for the specified `surface` of the [Mesh](class_mesh.md) resource. This material is associated with this [MeshInstance3D](class_meshinstance3d.md) rather than with `mesh`.
				**Note:** This assigns the [Material](class_material.md) associated to the [MeshInstance3D](class_meshinstance3d.md)'s Surface Material Override properties, not the material within the [Mesh](class_mesh.md) resource. To set the material within the [Mesh](class_mesh.md) resource, use `Mesh.surface_set_material` instead.

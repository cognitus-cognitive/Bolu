# PrimitiveMesh

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Mesh](class_mesh.md)

**Base class for all primitive meshes. Handles applying a [Material](class_material.md) to a primitive mesh.**

## Description

Base class for all primitive meshes. Handles applying a [Material](class_material.md) to a primitive mesh. Examples include [BoxMesh](class_boxmesh.md), [CapsuleMesh](class_capsulemesh.md), [CylinderMesh](class_cylindermesh.md), [PlaneMesh](class_planemesh.md), [PrismMesh](class_prismmesh.md), and [SphereMesh](class_spheremesh.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `add_uv2` | `false` |
| [AABB](class_aabb.md) | `custom_aabb` | `AABB(0, 0, 0, 0, 0, 0)` |
| [bool](class_bool.md) | `flip_faces` | `false` |
| [Material](class_material.md) | `material` | `—` |
| [float](class_float.md) | `uv2_padding` | `2.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Array](class_array.md) | `_create_mesh_array() virtual const` |
| [Array](class_array.md) | `get_mesh_arrays() const` |
| `void` | `request_update()` |

## Property Descriptions

### `add_uv2` (`bool`)

If set, generates UV2 UV coordinates applying a padding using the `uv2_padding` setting. UV2 is needed for lightmapping.

### `custom_aabb` (`AABB`)

Overrides the [AABB](class_aabb.md) with one defined by user for use with frustum culling. Especially useful to avoid unexpected culling when using a shader to offset vertices.

### `flip_faces` (`bool`)

If `true`, the order of the vertices in each triangle is reversed, resulting in the backside of the mesh being drawn.
			This gives the same result as using `BaseMaterial3D.CULL_FRONT` in `BaseMaterial3D.cull_mode`.

### `material` (`Material`)

The current [Material](class_material.md) of the primitive mesh.

### `uv2_padding` (`float`)

If `add_uv2` is set, specifies the padding in pixels applied along seams of the mesh. Lower padding values allow making better use of the lightmap texture (resulting in higher texel density), but may introduce visible lightmap bleeding along edges.
			If the size of the lightmap texture can't be determined when generating the mesh, UV2 is calculated assuming a texture size of 1024x1024.

## Method Descriptions

### `_create_mesh_array() virtual const`

Override this method to customize how this primitive mesh should be generated. Should return an [Array](class_array.md) where each element is another Array of values required for the mesh (see the `Mesh.ArrayType` constants).

### `get_mesh_arrays() const`

Returns the mesh arrays used to make up the surface of this primitive mesh.
				**Example:** Pass the result to `ArrayMesh.add_surface_from_arrays` to create a new surface:
				

```gdscript
var c = CylinderMesh.new()
				var arr_mesh = ArrayMesh.new()
				arr_mesh.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, c.get_mesh_arrays())
```

				
```csharp
var c = new CylinderMesh();
				var arrMesh = new ArrayMesh();
				arrMesh.AddSurfaceFromArrays(Mesh.PrimitiveType.Triangles, c.GetMeshArrays());
```

### `request_update()`

Request an update of this primitive mesh based on its properties.

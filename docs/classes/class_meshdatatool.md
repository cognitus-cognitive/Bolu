# MeshDataTool

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Helper tool to access and edit [Mesh](class_mesh.md) data.**

## Description

MeshDataTool provides access to individual vertices in a [Mesh](class_mesh.md). It allows users to read and edit vertex data of meshes. It also creates an array of faces and edges.
		To use MeshDataTool, load a mesh with `create_from_surface`. When you are finished editing the data commit the data to a mesh with `commit_to_surface`.
		Below is an example of how MeshDataTool may be used.
		

```gdscript
var mesh = ArrayMesh.new()
		mesh.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, BoxMesh.new().get_mesh_arrays())
		var mdt = MeshDataTool.new()
		mdt.create_from_surface(mesh, 0)
		for i in range(mdt.get_vertex_count()):
			var vertex = mdt.get_vertex(i)
			# In this example we extend the mesh by one unit, which results in separated faces as it is flat shaded.
			vertex += mdt.get_vertex_normal(i)
			# Save your change.
			mdt.set_vertex(i, vertex)
		mesh.clear_surfaces()
		mdt.commit_to_surface(mesh)
		var mi = MeshInstance.new()
		mi.mesh = mesh
		add_child(mi)
```

		
```csharp
var mesh = new ArrayMesh();
		mesh.AddSurfaceFromArrays(Mesh.PrimitiveType.Triangles, new BoxMesh().GetMeshArrays());
		var mdt = new MeshDataTool();
		mdt.CreateFromSurface(mesh, 0);
		for (var i = 0; i < mdt.GetVertexCount(); i++)
		{
			Vector3 vertex = mdt.GetVertex(i);
			// In this example we extend the mesh by one unit, which results in separated faces as it is flat shaded.
			vertex += mdt.GetVertexNormal(i);
			// Save your change.
			mdt.SetVertex(i, vertex);
		}
		mesh.ClearSurfaces();
		mdt.CommitToSurface(mesh);
		var mi = new MeshInstance();
		mi.Mesh = mesh;
		AddChild(mi);
```

		See also [ArrayMesh](class_arraymesh.md), [ImmediateMesh](class_immediatemesh.md) and [SurfaceTool](class_surfacetool.md) for procedural geometry generation.
		**Note:** Bolu uses clockwise [winding order](https://learnopengl.com/Advanced-OpenGL/Face-culling) for front faces of triangle primitive modes.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `clear()` |
| [int](class_int.md) | `commit_to_surface(mesh: ArrayMesh, compression_flags: int = 0)` |
| [int](class_int.md) | `create_from_surface(mesh: ArrayMesh, surface: int)` |
| [int](class_int.md) | `get_edge_count() const` |
| [PackedInt32Array](class_packedint32array.md) | `get_edge_faces(idx: int) const` |
| [Variant](class_variant.md) | `get_edge_meta(idx: int) const` |
| [int](class_int.md) | `get_edge_vertex(idx: int, vertex: int) const` |
| [int](class_int.md) | `get_face_count() const` |
| [int](class_int.md) | `get_face_edge(idx: int, edge: int) const` |
| [Variant](class_variant.md) | `get_face_meta(idx: int) const` |
| [Vector3](class_vector3.md) | `get_face_normal(idx: int) const` |
| [int](class_int.md) | `get_face_vertex(idx: int, vertex: int) const` |
| [int](class_int.md) | `get_format() const` |
| [Material](class_material.md) | `get_material() const` |
| [Vector3](class_vector3.md) | `get_vertex(idx: int) const` |
| [PackedInt32Array](class_packedint32array.md) | `get_vertex_bones(idx: int) const` |
| [Color](class_color.md) | `get_vertex_color(idx: int) const` |
| [int](class_int.md) | `get_vertex_count() const` |
| [PackedInt32Array](class_packedint32array.md) | `get_vertex_edges(idx: int) const` |
| [PackedInt32Array](class_packedint32array.md) | `get_vertex_faces(idx: int) const` |
| [Variant](class_variant.md) | `get_vertex_meta(idx: int) const` |
| [Vector3](class_vector3.md) | `get_vertex_normal(idx: int) const` |
| [Plane](class_plane.md) | `get_vertex_tangent(idx: int) const` |
| [Vector2](class_vector2.md) | `get_vertex_uv(idx: int) const` |
| [Vector2](class_vector2.md) | `get_vertex_uv2(idx: int) const` |
| [PackedFloat32Array](class_packedfloat32array.md) | `get_vertex_weights(idx: int) const` |
| `void` | `set_edge_meta(idx: int, meta: Variant)` |
| `void` | `set_face_meta(idx: int, meta: Variant)` |
| `void` | `set_material(material: Material)` |
| `void` | `set_vertex(idx: int, vertex: Vector3)` |
| `void` | `set_vertex_bones(idx: int, bones: PackedInt32Array)` |
| `void` | `set_vertex_color(idx: int, color: Color)` |
| `void` | `set_vertex_meta(idx: int, meta: Variant)` |
| `void` | `set_vertex_normal(idx: int, normal: Vector3)` |
| `void` | `set_vertex_tangent(idx: int, tangent: Plane)` |
| `void` | `set_vertex_uv(idx: int, uv: Vector2)` |
| `void` | `set_vertex_uv2(idx: int, uv2: Vector2)` |
| `void` | `set_vertex_weights(idx: int, weights: PackedFloat32Array)` |

## Method Descriptions

### `clear()`

Clears all data currently in MeshDataTool.

### `commit_to_surface(mesh: ArrayMesh, compression_flags: int = 0)`

Adds a new surface to specified [Mesh](class_mesh.md) with edited data.

### `create_from_surface(mesh: ArrayMesh, surface: int)`

Uses specified surface of given [Mesh](class_mesh.md) to populate data for MeshDataTool.
				Requires [Mesh](class_mesh.md) with primitive type `Mesh.PRIMITIVE_TRIANGLES`.

### `get_edge_count() const`

Returns the number of edges in this [Mesh](class_mesh.md).

### `get_edge_faces(idx: int) const`

Returns array of faces that touch given edge.

### `get_edge_meta(idx: int) const`

Returns meta information assigned to given edge.

### `get_edge_vertex(idx: int, vertex: int) const`

Returns the index of the specified `vertex` connected to the edge at index `idx`.
				`vertex` can only be `0` or `1`, as edges are composed of two vertices.

### `get_face_count() const`

Returns the number of faces in this [Mesh](class_mesh.md).

### `get_face_edge(idx: int, edge: int) const`

Returns the edge associated with the face at index `idx`.
				`edge` argument must be either `0`, `1`, or `2` because a face only has three edges.

### `get_face_meta(idx: int) const`

Returns the metadata associated with the given face.

### `get_face_normal(idx: int) const`

Calculates and returns the face normal of the given face.

### `get_face_vertex(idx: int, vertex: int) const`

Returns the specified vertex index of the given face.
				`vertex` must be either `0`, `1`, or `2` because faces contain three vertices.
				

```gdscript
var index = mesh_data_tool.get_face_vertex(0, 1) # Gets the index of the second vertex of the first face.
				var position = mesh_data_tool.get_vertex(index)
				var normal = mesh_data_tool.get_vertex_normal(index)
```

				
```csharp
int index = meshDataTool.GetFaceVertex(0, 1); // Gets the index of the second vertex of the first face.
				Vector3 position = meshDataTool.GetVertex(index);
				Vector3 normal = meshDataTool.GetVertexNormal(index);
```

### `get_format() const`

Returns the [Mesh](class_mesh.md)'s format as a combination of the `Mesh.ArrayFormat` flags. For example, a mesh containing both vertices and normals would return a format of `3` because `Mesh.ARRAY_FORMAT_VERTEX` is `1` and `Mesh.ARRAY_FORMAT_NORMAL` is `2`.

### `get_material() const`

Returns the material assigned to the [Mesh](class_mesh.md).

### `get_vertex(idx: int) const`

Returns the position of the given vertex.

### `get_vertex_bones(idx: int) const`

Returns the bones of the given vertex.

### `get_vertex_color(idx: int) const`

Returns the color of the given vertex.

### `get_vertex_count() const`

Returns the total number of vertices in [Mesh](class_mesh.md).

### `get_vertex_edges(idx: int) const`

Returns an array of edges that share the given vertex.

### `get_vertex_faces(idx: int) const`

Returns an array of faces that share the given vertex.

### `get_vertex_meta(idx: int) const`

Returns the metadata associated with the given vertex.

### `get_vertex_normal(idx: int) const`

Returns the normal of the given vertex.

### `get_vertex_tangent(idx: int) const`

Returns the tangent of the given vertex.

### `get_vertex_uv(idx: int) const`

Returns the UV of the given vertex.

### `get_vertex_uv2(idx: int) const`

Returns the UV2 of the given vertex.

### `get_vertex_weights(idx: int) const`

Returns bone weights of the given vertex.

### `set_edge_meta(idx: int, meta: Variant)`

Sets the metadata of the given edge.

### `set_face_meta(idx: int, meta: Variant)`

Sets the metadata of the given face.

### `set_material(material: Material)`

Sets the material to be used by newly-constructed [Mesh](class_mesh.md).

### `set_vertex(idx: int, vertex: Vector3)`

Sets the position of the given vertex.

### `set_vertex_bones(idx: int, bones: PackedInt32Array)`

Sets the bones of the given vertex.

### `set_vertex_color(idx: int, color: Color)`

Sets the color of the given vertex.

### `set_vertex_meta(idx: int, meta: Variant)`

Sets the metadata associated with the given vertex.

### `set_vertex_normal(idx: int, normal: Vector3)`

Sets the normal of the given vertex.

### `set_vertex_tangent(idx: int, tangent: Plane)`

Sets the tangent of the given vertex.
				**Note:** Even though `tangent` is a [Plane](class_plane.md), it does not directly represent the tangent plane. Its `Plane.x`, `Plane.y`, and `Plane.z` represent the tangent vector and `Plane.d` should be either `-1` or `1`. See also `Mesh.ARRAY_TANGENT`.

### `set_vertex_uv(idx: int, uv: Vector2)`

Sets the UV of the given vertex.

### `set_vertex_uv2(idx: int, uv2: Vector2)`

Sets the UV2 of the given vertex.

### `set_vertex_weights(idx: int, weights: PackedFloat32Array)`

Sets the bone weights of the given vertex.

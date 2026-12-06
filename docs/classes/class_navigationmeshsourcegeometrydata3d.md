# NavigationMeshSourceGeometryData3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Container for parsed source geometry data used in navigation mesh baking.**

## Description

Container for parsed source geometry data used in navigation mesh baking.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_faces(faces: PackedVector3Array, xform: Transform3D)` |
| `void` | `add_mesh(mesh: Mesh, xform: Transform3D)` |
| `void` | `add_mesh_array(mesh_array: Array, xform: Transform3D)` |
| `void` | `add_projected_obstruction(vertices: PackedVector3Array, elevation: float, height: float, carve: bool)` |
| `void` | `append_arrays(vertices: PackedFloat32Array, indices: PackedInt32Array)` |
| `void` | `clear()` |
| `void` | `clear_projected_obstructions()` |
| [AABB](class_aabb.md) | `get_bounds()` |
| [PackedInt32Array](class_packedint32array.md) | `get_indices() const` |
| [Array](class_array.md) | `get_projected_obstructions() const` |
| [PackedFloat32Array](class_packedfloat32array.md) | `get_vertices() const` |
| [bool](class_bool.md) | `has_data()` |
| `void` | `merge(other_geometry: NavigationMeshSourceGeometryData3D)` |
| `void` | `set_indices(indices: PackedInt32Array)` |
| `void` | `set_projected_obstructions(projected_obstructions: Array)` |
| `void` | `set_vertices(vertices: PackedFloat32Array)` |

## Method Descriptions

### `add_faces(faces: PackedVector3Array, xform: Transform3D)`

Adds an array of vertex positions to the geometry data for navigation mesh baking to form triangulated faces. For each face the array must have three vertex positions in clockwise winding order. Since [NavigationMesh](class_navigationmesh.md) resources have no transform, all vertex positions need to be offset by the node's transform using `xform`.

### `add_mesh(mesh: Mesh, xform: Transform3D)`

Adds the geometry data of a [Mesh](class_mesh.md) resource to the navigation mesh baking data. The mesh must have valid triangulated mesh data to be considered. Since [NavigationMesh](class_navigationmesh.md) resources have no transform, all vertex positions need to be offset by the node's transform using `xform`.

### `add_mesh_array(mesh_array: Array, xform: Transform3D)`

Adds an [Array](class_array.md) the size of `Mesh.ARRAY_MAX` and with vertices at index `Mesh.ARRAY_VERTEX` and indices at index `Mesh.ARRAY_INDEX` to the navigation mesh baking data. The array must have valid triangulated mesh data to be considered. Since [NavigationMesh](class_navigationmesh.md) resources have no transform, all vertex positions need to be offset by the node's transform using `xform`.

### `add_projected_obstruction(vertices: PackedVector3Array, elevation: float, height: float, carve: bool)`

Adds a projected obstruction shape to the source geometry. The `vertices` are considered projected on an xz-axes plane, placed at the global y-axis `elevation` and extruded by `height`. If `carve` is `true` the carved shape will not be affected by additional offsets (e.g. agent radius) of the navigation mesh baking process.

### `append_arrays(vertices: PackedFloat32Array, indices: PackedInt32Array)`

Appends arrays of `vertices` and `indices` at the end of the existing arrays. Adds the existing index as an offset to the appended indices.

### `clear()`

Clears the internal data.

### `clear_projected_obstructions()`

Clears all projected obstructions.

### `get_bounds()`

Returns an axis-aligned bounding box that covers all the stored geometry data. The bounds are calculated when calling this function with the result cached until further geometry changes are made.

### `get_indices() const`

Returns the parsed source geometry data indices array.

### `get_projected_obstructions() const`

Returns the projected obstructions as an [Array](class_array.md) of dictionaries. Each [Dictionary](class_dictionary.md) contains the following entries:
				- `vertices` - A [PackedFloat32Array](class_packedfloat32array.md) that defines the outline points of the projected shape.
				- `elevation` - A [float](class_float.md) that defines the projected shape placement on the y-axis.
				- `height` - A [float](class_float.md) that defines how much the projected shape is extruded along the y-axis.
				- `carve` - A [bool](class_bool.md) that defines how the obstacle affects the navigation mesh baking. If `true` the projected shape will not be affected by addition offsets, e.g. agent radius.

### `get_vertices() const`

Returns the parsed source geometry data vertices array.

### `has_data()`

Returns `true` when parsed source geometry data exists.

### `merge(other_geometry: NavigationMeshSourceGeometryData3D)`

Adds the geometry data of another [NavigationMeshSourceGeometryData3D](class_navigationmeshsourcegeometrydata3d.md) to the navigation mesh baking data.

### `set_indices(indices: PackedInt32Array)`

Sets the parsed source geometry data indices. The indices need to be matched with appropriated vertices.
				**Warning:** Inappropriate data can crash the baking process of the involved third-party libraries.

### `set_projected_obstructions(projected_obstructions: Array)`

Sets the projected obstructions with an Array of Dictionaries with the following key value pairs:
				

```gdscript
"vertices" : PackedFloat32Array
				"elevation" : float
				"height" : float
				"carve" : bool
```

### `set_vertices(vertices: PackedFloat32Array)`

Sets the parsed source geometry data vertices. The vertices need to be matched with appropriated indices.
				**Warning:** Inappropriate data can crash the baking process of the involved third-party libraries.

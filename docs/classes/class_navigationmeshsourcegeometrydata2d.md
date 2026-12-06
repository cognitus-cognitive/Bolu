# NavigationMeshSourceGeometryData2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Container for parsed source geometry data used in navigation mesh baking.**

## Description

Container for parsed source geometry data used in navigation mesh baking.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_obstruction_outline(shape_outline: PackedVector2Array)` |
| `void` | `add_projected_obstruction(vertices: PackedVector2Array, carve: bool)` |
| `void` | `add_traversable_outline(shape_outline: PackedVector2Array)` |
| `void` | `append_obstruction_outlines(obstruction_outlines: PackedVector2Array[])` |
| `void` | `append_traversable_outlines(traversable_outlines: PackedVector2Array[])` |
| `void` | `clear()` |
| `void` | `clear_projected_obstructions()` |
| [Rect2](class_rect2.md) | `get_bounds()` |
| `PackedVector2Array[]` | `get_obstruction_outlines() const` |
| [Array](class_array.md) | `get_projected_obstructions() const` |
| `PackedVector2Array[]` | `get_traversable_outlines() const` |
| [bool](class_bool.md) | `has_data()` |
| `void` | `merge(other_geometry: NavigationMeshSourceGeometryData2D)` |
| `void` | `set_obstruction_outlines(obstruction_outlines: PackedVector2Array[])` |
| `void` | `set_projected_obstructions(projected_obstructions: Array)` |
| `void` | `set_traversable_outlines(traversable_outlines: PackedVector2Array[])` |

## Method Descriptions

### `add_obstruction_outline(shape_outline: PackedVector2Array)`

Adds the outline points of a shape as obstructed area.

### `add_projected_obstruction(vertices: PackedVector2Array, carve: bool)`

Adds a projected obstruction shape to the source geometry. If `carve` is `true` the carved shape will not be affected by additional offsets (e.g. agent radius) of the navigation mesh baking process.

### `add_traversable_outline(shape_outline: PackedVector2Array)`

Adds the outline points of a shape as traversable area.

### `append_obstruction_outlines(obstruction_outlines: PackedVector2Array[])`

Appends another array of `obstruction_outlines` at the end of the existing obstruction outlines array.

### `append_traversable_outlines(traversable_outlines: PackedVector2Array[])`

Appends another array of `traversable_outlines` at the end of the existing traversable outlines array.

### `clear()`

Clears the internal data.

### `clear_projected_obstructions()`

Clears all projected obstructions.

### `get_bounds()`

Returns an axis-aligned bounding box that covers all the stored geometry data. The bounds are calculated when calling this function with the result cached until further geometry changes are made.

### `get_obstruction_outlines() const`

Returns all the obstructed area outlines arrays.

### `get_projected_obstructions() const`

Returns the projected obstructions as an [Array](class_array.md) of dictionaries. Each [Dictionary](class_dictionary.md) contains the following entries:
				- `vertices` - A [PackedFloat32Array](class_packedfloat32array.md) that defines the outline points of the projected shape.
				- `carve` - A [bool](class_bool.md) that defines how the projected shape affects the navigation mesh baking. If `true` the projected shape will not be affected by addition offsets, e.g. agent radius.

### `get_traversable_outlines() const`

Returns all the traversable area outlines arrays.

### `has_data()`

Returns `true` when parsed source geometry data exists.

### `merge(other_geometry: NavigationMeshSourceGeometryData2D)`

Adds the geometry data of another [NavigationMeshSourceGeometryData2D](class_navigationmeshsourcegeometrydata2d.md) to the navigation mesh baking data.

### `set_obstruction_outlines(obstruction_outlines: PackedVector2Array[])`

Sets all the obstructed area outlines arrays.

### `set_projected_obstructions(projected_obstructions: Array)`

Sets the projected obstructions with an Array of Dictionaries with the following key value pairs:
				

```gdscript
"vertices" : PackedFloat32Array
				"carve" : bool
```

### `set_traversable_outlines(traversable_outlines: PackedVector2Array[])`

Sets all the traversable area outlines arrays.

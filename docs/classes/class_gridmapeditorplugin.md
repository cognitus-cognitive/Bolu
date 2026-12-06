# GridMapEditorPlugin

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [EditorPlugin](class_editorplugin.md)

**Editor for [GridMap](class_gridmap.md) nodes.**

## Description

GridMapEditorPlugin provides access to the [GridMap](class_gridmap.md) editor functionality.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `clear_selection()` |
| [GridMap](class_gridmap.md) | `get_current_grid_map() const` |
| [Array](class_array.md) | `get_selected_cells() const` |
| [int](class_int.md) | `get_selected_palette_item() const` |
| [AABB](class_aabb.md) | `get_selection() const` |
| [bool](class_bool.md) | `has_selection() const` |
| `void` | `set_selected_palette_item(item: int) const` |
| `void` | `set_selection(begin: Vector3i, end: Vector3i)` |

## Method Descriptions

### `clear_selection()`

Deselects any currently selected cells.

### `get_current_grid_map() const`

Returns the [GridMap](class_gridmap.md) node currently edited by the grid map editor.

### `get_selected_cells() const`

Returns an array of [Vector3i](class_vector3i.md)s with the selected cells' coordinates.

### `get_selected_palette_item() const`

Returns the index of the selected [MeshLibrary](class_meshlibrary.md) item in the grid map editor's palette or `-1` if no item is selected.
				**Note:** The indices might not be in the same order as they appear in the editor's interface.

### `get_selection() const`

Returns the cell coordinate bounds of the current selection. Use `has_selection` to check if there is an active selection.

### `has_selection() const`

Returns `true` if there are selected cells.

### `set_selected_palette_item(item: int) const`

Selects the [MeshLibrary](class_meshlibrary.md) item with the given index in the grid map editor's palette. If a negative index is given, no item will be selected. If a value greater than the last index is given, the last item will be selected.
				**Note:** The indices might not be in the same order as they appear in the editor's interface.

### `set_selection(begin: Vector3i, end: Vector3i)`

Selects the cells inside the given bounds from `begin` to `end`.

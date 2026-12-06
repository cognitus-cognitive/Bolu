# TileSetSource

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Exposes a set of tiles for a [TileSet](class_tileset.md) resource.**

## Description

Exposes a set of tiles for a [TileSet](class_tileset.md) resource.
		Tiles in a source are indexed with two IDs, coordinates ID (of type Vector2i) and an alternative ID (of type int), named according to their use in the [TileSetAtlasSource](class_tilesetatlassource.md) class.
		Depending on the TileSet source type, those IDs might have restrictions on their values, this is why the base [TileSetSource](class_tilesetsource.md) class only exposes getters for them.
		You can iterate over all tiles exposed by a TileSetSource by first iterating over coordinates IDs using `get_tiles_count` and `get_tile_id`, then over alternative IDs using `get_alternative_tiles_count` and `get_alternative_tile_id`.
		**Warning:** [TileSetSource](class_tilesetsource.md) can only be added to one TileSet at the same time. Calling `TileSet.add_source` on a second [TileSet](class_tileset.md) will remove the source from the first one.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_alternative_tile_id(atlas_coords: Vector2i, index: int) const` |
| [int](class_int.md) | `get_alternative_tiles_count(atlas_coords: Vector2i) const` |
| [Vector2i](class_vector2i.md) | `get_tile_id(index: int) const` |
| [int](class_int.md) | `get_tiles_count() const` |
| [bool](class_bool.md) | `has_alternative_tile(atlas_coords: Vector2i, alternative_tile: int) const` |
| [bool](class_bool.md) | `has_tile(atlas_coords: Vector2i) const` |

## Method Descriptions

### `get_alternative_tile_id(atlas_coords: Vector2i, index: int) const`

Returns the alternative ID for the tile with coordinates ID `atlas_coords` at index `index`.

### `get_alternative_tiles_count(atlas_coords: Vector2i) const`

Returns the number of alternatives tiles for the coordinates ID `atlas_coords`.
				For [TileSetAtlasSource](class_tilesetatlassource.md), this always return at least 1, as the base tile with ID 0 is always part of the alternatives list.
				Returns -1 if there is not tile at the given coords.

### `get_tile_id(index: int) const`

Returns the tile coordinates ID of the tile with index `index`.

### `get_tiles_count() const`

Returns how many tiles this atlas source defines (not including alternative tiles).

### `has_alternative_tile(atlas_coords: Vector2i, alternative_tile: int) const`

Returns if the base tile at coordinates `atlas_coords` has an alternative with ID `alternative_tile`.

### `has_tile(atlas_coords: Vector2i) const`

Returns if this atlas has a tile with coordinates ID `atlas_coords`.

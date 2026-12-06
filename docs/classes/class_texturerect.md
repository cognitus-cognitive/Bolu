# TextureRect

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Control](class_control.md)

**A control that displays a texture.**

## Description

A control that displays a texture, for example an icon inside a GUI. The texture's placement can be controlled with the `stretch_mode` property. It can scale, tile, or stay centered inside its bounding rectangle.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `expand_mode` | `0` |
| [bool](class_bool.md) | `flip_h` | `false` |
| [bool](class_bool.md) | `flip_v` | `false` |
| [int](class_int.md) | `mouse_filter` | `1` |
| [int](class_int.md) | `stretch_mode` | `0` |
| [Texture2D](class_texture2d.md) | `texture` | `—` |

## Enumerations & Constants

- [ExpandMode] `EXPAND_KEEP_SIZE = 0` — The minimum size will be equal to texture size, i.e. [TextureRect](class_texturerect.md) can't be smaller than the texture.
- [ExpandMode] `EXPAND_IGNORE_SIZE = 1` — The size of the texture won't be considered for minimum size calculation, so the [TextureRect](class_texturerect.md) can be shrunk down past the texture size.
- [ExpandMode] `EXPAND_FIT_WIDTH = 2` — The height of the texture will be ignored. Minimum width will be equal to the current height. Useful for horizontal layouts, e.g. inside [HBoxContainer](class_hboxcontainer.md).
- [ExpandMode] `EXPAND_FIT_WIDTH_PROPORTIONAL = 3` — Same as `EXPAND_FIT_WIDTH`, but keeps texture's aspect ratio.
- [ExpandMode] `EXPAND_FIT_HEIGHT = 4` — The width of the texture will be ignored. Minimum height will be equal to the current width. Useful for vertical layouts, e.g. inside [VBoxContainer](class_vboxcontainer.md).
- [ExpandMode] `EXPAND_FIT_HEIGHT_PROPORTIONAL = 5` — Same as `EXPAND_FIT_HEIGHT`, but keeps texture's aspect ratio.
- [StretchMode] `STRETCH_SCALE = 0` — Scale to fit the node's bounding rectangle.
- [StretchMode] `STRETCH_TILE = 1` — Tile inside the node's bounding rectangle.
			**Note:** `STRETCH_TILE` mode is not supported for `texture` set to an [AtlasTexture](class_atlastexture.md) with non-zero `AtlasTexture.margin`.
- [StretchMode] `STRETCH_KEEP = 2` — The texture keeps its original size and stays in the bounding rectangle's top-left corner.
- [StretchMode] `STRETCH_KEEP_CENTERED = 3` — The texture keeps its original size and stays centered in the node's bounding rectangle.
- [StretchMode] `STRETCH_KEEP_ASPECT = 4` — Scale the texture to fit the node's bounding rectangle, but maintain the texture's aspect ratio.
- [StretchMode] `STRETCH_KEEP_ASPECT_CENTERED = 5` — Scale the texture to fit the node's bounding rectangle, center it and maintain its aspect ratio.
- [StretchMode] `STRETCH_KEEP_ASPECT_COVERED = 6` — Scale the texture so that the shorter side fits the bounding rectangle. The other side clips to the node's limits.

## Property Descriptions

### `expand_mode` (`int`)

Defines how minimum size is determined based on the texture's size.

### `flip_h` (`bool`)

If `true`, texture is flipped horizontally.

### `flip_v` (`bool`)

If `true`, texture is flipped vertically.

### `stretch_mode` (`int`)

Controls the texture's behavior when resizing the node's bounding rectangle.

### `texture` (`Texture2D`)

The node's [Texture2D](class_texture2d.md) resource.

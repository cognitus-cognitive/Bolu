# Sprite3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SpriteBase3D](class_spritebase3d.md)

**2D sprite node in a 3D world.**

## Description

A node that displays a 2D texture in a 3D environment. The texture displayed can be a region from a larger atlas texture, or a frame from a sprite sheet animation. See also [SpriteBase3D](class_spritebase3d.md) where properties such as the billboard mode are defined.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `frame` | `0` |
| [Vector2i](class_vector2i.md) | `frame_coords` | `Vector2i(0, 0)` |
| [int](class_int.md) | `hframes` | `1` |
| [bool](class_bool.md) | `region_enabled` | `false` |
| [Rect2](class_rect2.md) | `region_rect` | `Rect2(0, 0, 0, 0)` |
| [Texture2D](class_texture2d.md) | `texture` | `—` |
| [int](class_int.md) | `vframes` | `1` |

## Signals

- **`frame_changed()`** — Emitted when the `frame` changes.
- **`texture_changed()`** — Emitted when the `texture` changes.

## Property Descriptions

### `frame` (`int`)

Current frame to display from sprite sheet. `hframes` or `vframes` must be greater than 1. This property is automatically adjusted when `hframes` or `vframes` are changed to keep pointing to the same visual frame (same column and row). If that's impossible, this value is reset to `0`.

### `frame_coords` (`Vector2i`)

Coordinates of the frame to display from sprite sheet. This is as an alias for the `frame` property. `hframes` or `vframes` must be greater than 1.

### `hframes` (`int`)

The number of columns in the sprite sheet. When this property is changed, `frame` is adjusted so that the same visual frame is maintained (same row and column). If that's impossible, `frame` is reset to `0`.

### `region_enabled` (`bool`)

If `true`, the sprite will use `region_rect` and display only the specified part of its texture.

### `region_rect` (`Rect2`)

The region of the atlas texture to display. `region_enabled` must be `true`.

### `texture` (`Texture2D`)

[Texture2D](class_texture2d.md) object to draw. If `GeometryInstance3D.material_override` is used, this will be overridden. The size information is still used.

### `vframes` (`int`)

The number of rows in the sprite sheet. When this property is changed, `frame` is adjusted so that the same visual frame is maintained (same row and column). If that's impossible, `frame` is reset to `0`.

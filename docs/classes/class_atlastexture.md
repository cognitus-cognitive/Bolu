# AtlasTexture

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture2D](class_texture2d.md)

**A texture that crops out part of another Texture2D.**

## Description

[Texture2D](class_texture2d.md) resource that draws only part of its `atlas` texture, as defined by the `region`. An additional `margin` can also be set, which is useful for small adjustments.
		Multiple [AtlasTexture](class_atlastexture.md) resources can be cropped from the same `atlas`. Packing many smaller textures into a singular large texture helps to optimize video memory costs and render calls.
		**Note:** [AtlasTexture](class_atlastexture.md) cannot be used in an [AnimatedTexture](class_animatedtexture.md), and will not tile properly in nodes such as [TextureRect](class_texturerect.md) or [Sprite2D](class_sprite2d.md). To tile an [AtlasTexture](class_atlastexture.md), modify its `region` instead.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Texture2D](class_texture2d.md) | `atlas` | `—` |
| [bool](class_bool.md) | `filter_clip` | `false` |
| [Rect2](class_rect2.md) | `margin` | `Rect2(0, 0, 0, 0)` |
| [Rect2](class_rect2.md) | `region` | `Rect2(0, 0, 0, 0)` |
| [bool](class_bool.md) | `resource_local_to_scene` | `false` |

## Property Descriptions

### `atlas` (`Texture2D`)

The texture that contains the atlas. Can be any type inheriting from [Texture2D](class_texture2d.md), including another [AtlasTexture](class_atlastexture.md).

### `filter_clip` (`bool`)

If `true`, the area outside of the `region` is clipped to avoid bleeding of the surrounding texture pixels.

### `margin` (`Rect2`)

The margin around the `region`. Useful for small adjustments. If the `Rect2.size` of this property ("w" and "h" in the editor) is set, the drawn texture is resized to fit within the margin.

### `region` (`Rect2`)

The region used to draw the `atlas`. If either dimension of the region's size is `0`, the value from `atlas` size will be used for that axis instead.
			**Note:** The image size is always an integer, so the actual region size is rounded down.

# Texture2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture](class_texture.md)

**Texture for 2D and 3D.**

## Description

A texture works by registering an image in the video hardware, which then can be used in 3D models or 2D [Sprite2D](class_sprite2d.md) or GUI [Control](class_control.md).
		Textures are often created by loading them from a file. See `@GDScript.load`.
		[Texture2D](class_texture2d.md) is a base for other resources. It cannot be used directly.
		**Note:** The maximum texture size is 16384×16384 pixels due to graphics hardware limitations. Larger textures may fail to import.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_draw(to_canvas_item: RID, pos: Vector2, modulate: Color, transpose: bool) virtual const` |
| `void` | `_draw_rect(to_canvas_item: RID, rect: Rect2, tile: bool, modulate: Color, transpose: bool) virtual const` |
| `void` | `_draw_rect_region(to_canvas_item: RID, rect: Rect2, src_rect: Rect2, modulate: Color, transpose: bool, clip_uv: bool) virtual const` |
| [int](class_int.md) | `_get_format() virtual const` |
| [int](class_int.md) | `_get_height() virtual required const` |
| [Image](class_image.md) | `_get_image() virtual const` |
| [int](class_int.md) | `_get_mipmap_count() virtual const` |
| [int](class_int.md) | `_get_width() virtual required const` |
| [bool](class_bool.md) | `_has_alpha() virtual const` |
| [bool](class_bool.md) | `_has_mipmaps() virtual const` |
| [bool](class_bool.md) | `_is_pixel_opaque(x: int, y: int) virtual const` |
| [Resource](class_resource.md) | `create_placeholder() const` |
| `void` | `draw(canvas_item: RID, position: Vector2, modulate: Color = Color(1, 1, 1, 1), transpose: bool = false) const` |
| `void` | `draw_rect(canvas_item: RID, rect: Rect2, tile: bool, modulate: Color = Color(1, 1, 1, 1), transpose: bool = false) const` |
| `void` | `draw_rect_region(canvas_item: RID, rect: Rect2, src_rect: Rect2, modulate: Color = Color(1, 1, 1, 1), transpose: bool = false, clip_uv: bool = true) const` |
| [int](class_int.md) | `get_format() const` |
| [int](class_int.md) | `get_height() const` |
| [Image](class_image.md) | `get_image() const` |
| [int](class_int.md) | `get_mipmap_count() const` |
| [Vector2](class_vector2.md) | `get_size() const` |
| [int](class_int.md) | `get_width() const` |
| [bool](class_bool.md) | `has_alpha() const` |
| [bool](class_bool.md) | `has_mipmaps() const` |

## Method Descriptions

### `_draw(to_canvas_item: RID, pos: Vector2, modulate: Color, transpose: bool) virtual const`

Called when the entire [Texture2D](class_texture2d.md) is requested to be drawn over a [CanvasItem](class_canvasitem.md), with the top-left offset specified in `pos`. `modulate` specifies a multiplier for the colors being drawn, while `transpose` specifies whether drawing should be performed in column-major order instead of row-major order (resulting in 90-degree clockwise rotation).
				**Note:** This is only used in 2D rendering, not 3D.

### `_draw_rect(to_canvas_item: RID, rect: Rect2, tile: bool, modulate: Color, transpose: bool) virtual const`

Called when the [Texture2D](class_texture2d.md) is requested to be drawn onto [CanvasItem](class_canvasitem.md)'s specified `rect`. `modulate` specifies a multiplier for the colors being drawn, while `transpose` specifies whether drawing should be performed in column-major order instead of row-major order (resulting in 90-degree clockwise rotation).
				**Note:** This is only used in 2D rendering, not 3D.

### `_draw_rect_region(to_canvas_item: RID, rect: Rect2, src_rect: Rect2, modulate: Color, transpose: bool, clip_uv: bool) virtual const`

Called when a part of the [Texture2D](class_texture2d.md) specified by `src_rect`'s coordinates is requested to be drawn onto [CanvasItem](class_canvasitem.md)'s specified `rect`. `modulate` specifies a multiplier for the colors being drawn, while `transpose` specifies whether drawing should be performed in column-major order instead of row-major order (resulting in 90-degree clockwise rotation).
				**Note:** This is only used in 2D rendering, not 3D.

### `_get_format() virtual const`

Called when `get_format` is called.

### `_get_height() virtual required const`

Called when the [Texture2D](class_texture2d.md)'s height is queried.

### `_get_image() virtual const`

Called when `get_image` is called.

### `_get_mipmap_count() virtual const`

Called when `get_mipmap_count` is called.

### `_get_width() virtual required const`

Called when the [Texture2D](class_texture2d.md)'s width is queried.

### `_has_alpha() virtual const`

Called when the presence of an alpha channel in the [Texture2D](class_texture2d.md) is queried.

### `_has_mipmaps() virtual const`

Called when `has_mipmaps` is called.

### `_is_pixel_opaque(x: int, y: int) virtual const`

Called when a pixel's opaque state in the [Texture2D](class_texture2d.md) is queried at the specified `(x, y)` position.

### `create_placeholder() const`

Creates a placeholder version of this resource ([PlaceholderTexture2D](class_placeholdertexture2d.md)).

### `draw(canvas_item: RID, position: Vector2, modulate: Color = Color(1, 1, 1, 1), transpose: bool = false) const`

Draws the texture using a [CanvasItem](class_canvasitem.md) with the [RenderingServer](class_renderingserver.md) API at the specified `position`.

### `draw_rect(canvas_item: RID, rect: Rect2, tile: bool, modulate: Color = Color(1, 1, 1, 1), transpose: bool = false) const`

Draws the texture using a [CanvasItem](class_canvasitem.md) with the [RenderingServer](class_renderingserver.md) API.

### `draw_rect_region(canvas_item: RID, rect: Rect2, src_rect: Rect2, modulate: Color = Color(1, 1, 1, 1), transpose: bool = false, clip_uv: bool = true) const`

Draws a part of the texture using a [CanvasItem](class_canvasitem.md) with the [RenderingServer](class_renderingserver.md) API.

### `get_format() const`

Returns the image format of the texture.

### `get_height() const`

Returns the texture height in pixels.

### `get_image() const`

Returns an [Image](class_image.md) that is a copy of data from this [Texture2D](class_texture2d.md) (a new [Image](class_image.md) is created each time). [Image](class_image.md)s can be accessed and manipulated directly.
				**Note:** This will return `null` if this [Texture2D](class_texture2d.md) is invalid.
				**Note:** This will fetch the texture data from the GPU, which might cause performance problems when overused. Avoid calling `get_image` every frame, especially on large textures.

### `get_mipmap_count() const`

Returns the number of mipmaps of the texture.

### `get_size() const`

Returns the texture size in pixels.

### `get_width() const`

Returns the texture width in pixels.

### `has_alpha() const`

Returns `true` if this [Texture2D](class_texture2d.md) has an alpha channel.

### `has_mipmaps() const`

Returns `true` if the texture has mipmaps.

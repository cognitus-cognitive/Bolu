# Sprite2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**General-purpose sprite node.**

## Description

A node that displays a 2D texture. The texture displayed can be a region from a larger atlas texture, or a frame from a sprite sheet animation.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `centered` | `true` |
| [bool](class_bool.md) | `flip_h` | `false` |
| [bool](class_bool.md) | `flip_v` | `false` |
| [int](class_int.md) | `frame` | `0` |
| [Vector2i](class_vector2i.md) | `frame_coords` | `Vector2i(0, 0)` |
| [int](class_int.md) | `hframes` | `1` |
| [Vector2](class_vector2.md) | `offset` | `Vector2(0, 0)` |
| [bool](class_bool.md) | `region_enabled` | `false` |
| [bool](class_bool.md) | `region_filter_clip_enabled` | `false` |
| [Rect2](class_rect2.md) | `region_rect` | `Rect2(0, 0, 0, 0)` |
| [Texture2D](class_texture2d.md) | `texture` | `—` |
| [int](class_int.md) | `vframes` | `1` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Rect2](class_rect2.md) | `get_rect() const` |
| [bool](class_bool.md) | `is_pixel_opaque(pos: Vector2) const` |

## Signals

- **`frame_changed()`** — Emitted when the `frame` changes.
- **`texture_changed()`** — Emitted when the `texture` changes.

## Property Descriptions

### `centered` (`bool`)

If `true`, texture is centered.
			**Note:** For games with a pixel art aesthetic, textures may appear deformed when centered. This is caused by their position being between pixels. To prevent this, set this property to `false`, or consider enabling `ProjectSettings.rendering/2d/snap/snap_2d_vertices_to_pixel` and `ProjectSettings.rendering/2d/snap/snap_2d_transforms_to_pixel`.

### `flip_h` (`bool`)

If `true`, texture is flipped horizontally.

### `flip_v` (`bool`)

If `true`, texture is flipped vertically.

### `frame` (`int`)

Current frame to display from sprite sheet. `hframes` or `vframes` must be greater than 1. This property is automatically adjusted when `hframes` or `vframes` are changed to keep pointing to the same visual frame (same column and row). If that's impossible, this value is reset to `0`.

### `frame_coords` (`Vector2i`)

Coordinates of the frame to display from sprite sheet. This is as an alias for the `frame` property. `hframes` or `vframes` must be greater than 1.

### `hframes` (`int`)

The number of columns in the sprite sheet. When this property is changed, `frame` is adjusted so that the same visual frame is maintained (same row and column). If that's impossible, `frame` is reset to `0`.

### `offset` (`Vector2`)

The texture's drawing offset.
			**Note:** When you increase `offset`.y in Sprite2D, the sprite moves downward on screen (i.e., +Y is down).

### `region_enabled` (`bool`)

If `true`, texture is cut from a larger atlas texture. See `region_rect`.
			**Note:** When using a custom [Shader](class_shader.md) on a [Sprite2D](class_sprite2d.md), the `UV` shader built-in will refer to the entire texture space. Use the `REGION_RECT` built-in to get the currently visible region defined in `region_rect` instead. See [CanvasItem shaders](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/shaders/shader_reference/canvas_item_shader.html) for details.

### `region_filter_clip_enabled` (`bool`)

If `true`, the area outside of the `region_rect` is clipped to avoid bleeding of the surrounding texture pixels. `region_enabled` must be `true`.

### `region_rect` (`Rect2`)

The region of the atlas texture to display. `region_enabled` must be `true`.

### `texture` (`Texture2D`)

[Texture2D](class_texture2d.md) object to draw.

### `vframes` (`int`)

The number of rows in the sprite sheet. When this property is changed, `frame` is adjusted so that the same visual frame is maintained (same row and column). If that's impossible, `frame` is reset to `0`.

## Method Descriptions

### `get_rect() const`

Returns a [Rect2](class_rect2.md) representing the Sprite2D's boundary in local coordinates.
				**Example:** Detect if the Sprite2D was clicked:
				

```gdscript
func _input(event):
					if event is InputEventMouseButton and event.pressed and event.button_index == MOUSE_BUTTON_LEFT:
						if get_rect().has_point(to_local(event.position)):
							print("A click!")
```

				
```csharp
public override void _Input(InputEvent @event)
				{
					if (@event is InputEventMouseButton inputEventMouse)
					{
						if (inputEventMouse.Pressed && inputEventMouse.ButtonIndex == MouseButton.Left)
						{
							if (GetRect().HasPoint(ToLocal(inputEventMouse.Position)))
							{
								GD.Print("A click!");
							}
						}
					}
				}
```

### `is_pixel_opaque(pos: Vector2) const`

Returns `true` if the pixel at the given position is opaque, `false` otherwise. Also returns `false` if the given position is out of bounds or this sprite's `texture` is `null`. `pos` is in local coordinates.

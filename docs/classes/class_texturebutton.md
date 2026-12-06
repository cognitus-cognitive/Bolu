# TextureButton

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [BaseButton](class_basebutton.md)

**Texture-based button. Supports Pressed, Hover, Disabled and Focused states.**

## Description

[TextureButton](class_texturebutton.md) has the same functionality as [Button](class_button.md), except it uses sprites instead of Bolu's [Theme](class_theme.md) resource. It is faster to create, but it doesn't support localization like more complex [Control](class_control.md)s.
		See also [BaseButton](class_basebutton.md) which contains common properties and methods associated with this node.
		**Note:** Setting a texture for the "normal" state (`texture_normal`) is recommended. If `texture_normal` is not set, the [TextureButton](class_texturebutton.md) will still receive input events and be clickable, but the user will not be able to see it unless they activate another one of its states with a texture assigned (e.g., hover over it to show `texture_hover`).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `flip_h` | `false` |
| [bool](class_bool.md) | `flip_v` | `false` |
| [bool](class_bool.md) | `ignore_texture_size` | `false` |
| [int](class_int.md) | `stretch_mode` | `2` |
| [BitMap](class_bitmap.md) | `texture_click_mask` | `—` |
| [Texture2D](class_texture2d.md) | `texture_disabled` | `—` |
| [Texture2D](class_texture2d.md) | `texture_focused` | `—` |
| [Texture2D](class_texture2d.md) | `texture_hover` | `—` |
| [Texture2D](class_texture2d.md) | `texture_normal` | `—` |
| [Texture2D](class_texture2d.md) | `texture_pressed` | `—` |

## Enumerations & Constants

- [StretchMode] `STRETCH_SCALE = 0` — Scale to fit the node's bounding rectangle.
- [StretchMode] `STRETCH_TILE = 1` — Tile inside the node's bounding rectangle.
- [StretchMode] `STRETCH_KEEP = 2` — The texture keeps its original size and stays in the bounding rectangle's top-left corner.
- [StretchMode] `STRETCH_KEEP_CENTERED = 3` — The texture keeps its original size and stays centered in the node's bounding rectangle.
- [StretchMode] `STRETCH_KEEP_ASPECT = 4` — Scale the texture to fit the node's bounding rectangle, but maintain the texture's aspect ratio.
- [StretchMode] `STRETCH_KEEP_ASPECT_CENTERED = 5` — Scale the texture to fit the node's bounding rectangle, center it, and maintain its aspect ratio.
- [StretchMode] `STRETCH_KEEP_ASPECT_COVERED = 6` — Scale the texture so that the shorter side fits the bounding rectangle. The other side clips to the node's limits.

## Property Descriptions

### `flip_h` (`bool`)

If `true`, texture is flipped horizontally.

### `flip_v` (`bool`)

If `true`, texture is flipped vertically.

### `ignore_texture_size` (`bool`)

If `true`, the size of the texture won't be considered for minimum size calculation, so the [TextureButton](class_texturebutton.md) can be shrunk down past the texture size.

### `stretch_mode` (`int`)

Controls the texture's behavior when you resize the node's bounding rectangle. See the `StretchMode` constants for available options.

### `texture_click_mask` (`BitMap`)

Pure black and white [BitMap](class_bitmap.md) image to use for click detection. On the mask, white pixels represent the button's clickable area. Use it to create buttons with curved shapes.

### `texture_disabled` (`Texture2D`)

Texture to display when the node is disabled. See `BaseButton.disabled`. If not assigned, the [TextureButton](class_texturebutton.md) displays `texture_normal` instead.

### `texture_focused` (`Texture2D`)

Texture to *overlay on the base texture* when the node has mouse or keyboard focus. Because `texture_focused` is displayed on top of the base texture, a partially transparent texture should be used to ensure the base texture remains visible. A texture that represents an outline or an underline works well for this purpose. To disable the focus visual effect, assign a fully transparent texture of any size. Note that disabling the focus visual effect will harm keyboard/controller navigation usability, so this is not recommended for accessibility reasons.

### `texture_hover` (`Texture2D`)

Texture to display when the mouse hovers over the node. If not assigned, the [TextureButton](class_texturebutton.md) displays `texture_normal` instead when hovered over.

### `texture_normal` (`Texture2D`)

Texture to display by default, when the node is **not** in the disabled, hover or pressed state. This texture is still displayed in the focused state, with `texture_focused` drawn on top.

### `texture_pressed` (`Texture2D`)

Texture to display on mouse down over the node, if the node has keyboard focus and the player presses the Enter key or if the player presses the `BaseButton.shortcut` key. If not assigned, the [TextureButton](class_texturebutton.md) displays `texture_hover` instead when pressed.

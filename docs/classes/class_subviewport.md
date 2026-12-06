# SubViewport

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Viewport](class_viewport.md)

**An interface to a game world that doesn't create a window or draw to the screen directly.**

## Description

[SubViewport](class_subviewport.md) Isolates a rectangular region of a scene to be displayed independently. This can be used, for example, to display UI in 3D space.
		**Note:** [SubViewport](class_subviewport.md) is a [Viewport](class_viewport.md) that isn't a [Window](class_window.md), i.e. it doesn't draw anything by itself. To display anything, [SubViewport](class_subviewport.md) must have a non-zero size and be either put inside a [SubViewportContainer](class_subviewportcontainer.md) or assigned to a [ViewportTexture](class_viewporttexture.md).
		**Note:** [InputEvent](class_inputevent.md)s are not passed to a standalone [SubViewport](class_subviewport.md) by default. To ensure [InputEvent](class_inputevent.md) propagation, a [SubViewport](class_subviewport.md) can be placed inside of a [SubViewportContainer](class_subviewportcontainer.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `render_target_clear_mode` | `0` |
| [int](class_int.md) | `render_target_update_mode` | `2` |
| [Vector2i](class_vector2i.md) | `size` | `Vector2i(512, 512)` |
| [Vector2i](class_vector2i.md) | `size_2d_override` | `Vector2i(0, 0)` |
| [bool](class_bool.md) | `size_2d_override_stretch` | `false` |
| [int](class_int.md) | `view_count` | `1` |

## Enumerations & Constants

- [ClearMode] `CLEAR_MODE_ALWAYS = 0` — Always clear the render target before drawing.
- [ClearMode] `CLEAR_MODE_NEVER = 1` — Never clear the render target.
- [ClearMode] `CLEAR_MODE_ONCE = 2` — Clear the render target on the next frame, then switch to `CLEAR_MODE_NEVER`.
- [UpdateMode] `UPDATE_DISABLED = 0` — Do not update the render target.
- [UpdateMode] `UPDATE_ONCE = 1` — Update the render target once, then switch to `UPDATE_DISABLED`.
- [UpdateMode] `UPDATE_WHEN_VISIBLE = 2` — Update the render target only when it is visible. This is the default value.
- [UpdateMode] `UPDATE_WHEN_PARENT_VISIBLE = 3` — Update the render target only when its parent is visible.
- [UpdateMode] `UPDATE_ALWAYS = 4` — Always update the render target.

## Property Descriptions

### `render_target_clear_mode` (`int`)

The clear mode when the sub-viewport is used as a render target.
			**Note:** This property is intended for 2D usage.

### `render_target_update_mode` (`int`)

The update mode when the sub-viewport is used as a render target.

### `size` (`Vector2i`)

The width and height of the sub-viewport. Must be set to a value greater than or equal to 2 pixels on both dimensions. Otherwise, nothing will be displayed.
			**Note:** If the parent node is a [SubViewportContainer](class_subviewportcontainer.md) and its `SubViewportContainer.stretch` is `true`, the viewport size cannot be changed manually.

### `size_2d_override` (`Vector2i`)

The 2D size override of the sub-viewport. If either the width or height is `0`, the override is disabled.

### `size_2d_override_stretch` (`bool`)

If `true`, the 2D size override affects stretch as well.

### `view_count` (`int`)

The number of view layers we are rendering to. Set this to `2` to enable stereo rendering.

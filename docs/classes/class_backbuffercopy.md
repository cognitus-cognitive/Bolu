# BackBufferCopy

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**A node that copies a region of the screen to a buffer for access in shader code.**

## Description

Node for back-buffering the currently-displayed screen. The region defined in the [BackBufferCopy](class_backbuffercopy.md) node is buffered with the content of the screen it covers, or the entire screen according to the `copy_mode`. It can be accessed in shader scripts using the screen texture (i.e. a uniform sampler with `hint_screen_texture`).
		**Note:** Since this node inherits from [Node2D](class_node2d.md) (and not [Control](class_control.md)), anchors and margins won't apply to child [Control](class_control.md)-derived nodes. This can be problematic when resizing the window. To avoid this, add [Control](class_control.md)-derived nodes as *siblings* to the [BackBufferCopy](class_backbuffercopy.md) node instead of adding them as children.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `copy_mode` | `1` |
| [Rect2](class_rect2.md) | `rect` | `Rect2(-100, -100, 200, 200)` |

## Enumerations & Constants

- [CopyMode] `COPY_MODE_DISABLED = 0` — Disables the buffering mode. This means the [BackBufferCopy](class_backbuffercopy.md) node will directly use the portion of screen it covers.
- [CopyMode] `COPY_MODE_RECT = 1` — [BackBufferCopy](class_backbuffercopy.md) buffers a rectangular region.
- [CopyMode] `COPY_MODE_VIEWPORT = 2` — [BackBufferCopy](class_backbuffercopy.md) buffers the entire screen.

## Property Descriptions

### `copy_mode` (`int`)

Buffer mode.

### `rect` (`Rect2`)

The area covered by the [BackBufferCopy](class_backbuffercopy.md). Only used if `copy_mode` is `COPY_MODE_RECT`.

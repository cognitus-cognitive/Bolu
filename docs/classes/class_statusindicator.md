# StatusIndicator

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node](class_node.md)

**Application status indicator (aka notification area icon).
		**Note:** Status indicator is implemented on macOS and Windows.**

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Texture2D](class_texture2d.md) | `icon` | `—` |
| [NodePath](class_nodepath.md) | `menu` | `NodePath("")` |
| [String](class_string.md) | `tooltip` | `""` |
| [bool](class_bool.md) | `visible` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Rect2](class_rect2.md) | `get_rect() const` |

## Signals

- **`pressed(mouse_button: int, mouse_position: Vector2i)`** — Emitted when the status indicator is pressed.

## Property Descriptions

### `icon` (`Texture2D`)

Status indicator icon.

### `menu` (`NodePath`)

Status indicator native popup menu. If this is set, the `pressed` signal is not emitted.
			**Note:** Native popup is only supported if [NativeMenu](class_nativemenu.md) supports `NativeMenu.FEATURE_POPUP_MENU` feature.

### `tooltip` (`String`)

Status indicator tooltip.

### `visible` (`bool`)

If `true`, the status indicator is visible.

## Method Descriptions

### `get_rect() const`

Returns the status indicator rectangle in screen coordinates. If this status indicator is not visible, returns an empty [Rect2](class_rect2.md).

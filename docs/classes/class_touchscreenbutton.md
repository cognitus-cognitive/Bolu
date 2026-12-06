# TouchScreenButton

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**Button for touch screen devices for gameplay use.**

## Description

TouchScreenButton allows you to create on-screen buttons for touch devices. It's intended for gameplay use, such as a unit you have to touch to move. Unlike [Button](class_button.md), TouchScreenButton supports multitouch out of the box. Several TouchScreenButtons can be pressed at the same time with touch input.
		This node inherits from [Node2D](class_node2d.md). Unlike with [Control](class_control.md) nodes, you cannot set anchors on it. If you want to create menus or user interfaces, you may want to use [Button](class_button.md) nodes instead. To make button nodes react to touch events, you can enable `ProjectSettings.input_devices/pointing/emulate_mouse_from_touch` in the Project Settings.
		You can configure TouchScreenButton to be visible only on touch devices, helping you develop your game both for desktop and mobile devices.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `action` | `""` |
| [BitMap](class_bitmap.md) | `bitmask` | `—` |
| [bool](class_bool.md) | `passby_press` | `false` |
| [Shape2D](class_shape2d.md) | `shape` | `—` |
| [bool](class_bool.md) | `shape_centered` | `true` |
| [bool](class_bool.md) | `shape_visible` | `true` |
| [Texture2D](class_texture2d.md) | `texture_normal` | `—` |
| [Texture2D](class_texture2d.md) | `texture_pressed` | `—` |
| [int](class_int.md) | `visibility_mode` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `is_pressed() const` |

## Signals

- **`pressed()`** — Emitted when the button is pressed (down).
- **`released()`** — Emitted when the button is released (up).

## Enumerations & Constants

- [VisibilityMode] `VISIBILITY_ALWAYS = 0` — Always visible.
- [VisibilityMode] `VISIBILITY_TOUCHSCREEN_ONLY = 1` — Visible on touch screens only.

## Property Descriptions

### `action` (`String`)

The button's action. Actions can be handled with [InputEventAction](class_inputeventaction.md).

### `bitmask` (`BitMap`)

The button's bitmask.

### `passby_press` (`bool`)

If `true`, the `pressed` and `released` signals are emitted whenever a pressed finger goes in and out of the button, even if the pressure started outside the active area of the button.
			**Note:** This is a "pass-by" (not "bypass") press mode.

### `shape` (`Shape2D`)

The button's shape.

### `shape_centered` (`bool`)

If `true`, the button's shape is centered in the provided texture. If no texture is used, this property has no effect.

### `shape_visible` (`bool`)

If `true`, the button's shape is visible in the editor.

### `texture_normal` (`Texture2D`)

The button's texture for the normal state.

### `texture_pressed` (`Texture2D`)

The button's texture for the pressed state.

### `visibility_mode` (`int`)

The button's visibility mode.

## Method Descriptions

### `is_pressed() const`

Returns `true` if this button is currently pressed.

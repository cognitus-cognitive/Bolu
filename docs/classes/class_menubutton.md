# MenuButton

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Button](class_button.md)

**A button that brings up a [PopupMenu](class_popupmenu.md) when clicked.**

## Description

A button that brings up a [PopupMenu](class_popupmenu.md) when clicked. To create new items inside this [PopupMenu](class_popupmenu.md), use `get_popup().add_item("My Item Name")`. You can also create them directly from Bolu editor's inspector.
		See also [BaseButton](class_basebutton.md) which contains common properties and methods associated with this node.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `action_mode` | `0` |
| [bool](class_bool.md) | `flat` | `true` |
| [int](class_int.md) | `focus_mode` | `3` |
| [int](class_int.md) | `item_count` | `0` |
| [int](class_int.md) | `popup/item_{index}/checkable` | `0` |
| [bool](class_bool.md) | `popup/item_{index}/checked` | `false` |
| [bool](class_bool.md) | `popup/item_{index}/disabled` | `false` |
| [Texture2D](class_texture2d.md) | `popup/item_{index}/icon` | `—` |
| [int](class_int.md) | `popup/item_{index}/id` | `0` |
| [bool](class_bool.md) | `popup/item_{index}/separator` | `false` |
| [String](class_string.md) | `popup/item_{index}/text` | `""` |
| [bool](class_bool.md) | `switch_on_hover` | `false` |
| [bool](class_bool.md) | `toggle_mode` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| [PopupMenu](class_popupmenu.md) | `get_popup() const` |
| `void` | `set_disable_shortcuts(disabled: bool)` |
| `void` | `show_popup()` |

## Signals

- **`about_to_popup()`** — Emitted when the [PopupMenu](class_popupmenu.md) of this MenuButton is about to show.

## Property Descriptions

### `item_count` (`int`)

The number of items currently in the list.

### `popup/item_{index}/checkable` (`int`)

The checkable item type of the item at `index`.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `popup/item_{index}/checked` (`bool`)

If `true`, the item at `index` is checked.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `popup/item_{index}/disabled` (`bool`)

If `true`, the item at `index` is disabled.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `popup/item_{index}/icon` (`Texture2D`)

The icon of the item at `index`.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `popup/item_{index}/id` (`int`)

The ID of the item at `index`.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `popup/item_{index}/separator` (`bool`)

If `true`, the item at `index` is a separator.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `popup/item_{index}/text` (`String`)

The text of the item at `index`.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `switch_on_hover` (`bool`)

If `true`, when the cursor hovers above another [MenuButton](class_menubutton.md) within the same parent which also has `switch_on_hover` enabled, it will close the current [MenuButton](class_menubutton.md) and open the other one.

## Method Descriptions

### `get_popup() const`

Returns the [PopupMenu](class_popupmenu.md) contained in this button.
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `Window.visible` property.

### `set_disable_shortcuts(disabled: bool)`

If `true`, shortcuts are disabled and cannot be used to trigger the button.

### `show_popup()`

Adjusts popup position and sizing for the [MenuButton](class_menubutton.md), then shows the [PopupMenu](class_popupmenu.md). Prefer this over using `get_popup().popup()`.

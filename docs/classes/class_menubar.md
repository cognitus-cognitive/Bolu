# MenuBar

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Control](class_control.md)

**A horizontal menu bar that creates a menu for each [PopupMenu](class_popupmenu.md) child.**

## Description

A horizontal menu bar that creates a menu for each [PopupMenu](class_popupmenu.md) child. New items are created by adding [PopupMenu](class_popupmenu.md)s to this node. Item title is determined by `Window.title`, or node name if `Window.title` is empty. Item title can be overridden using `set_menu_title`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `flat` | `false` |
| [int](class_int.md) | `focus_mode` | `3` |
| [String](class_string.md) | `language` | `""` |
| [bool](class_bool.md) | `prefer_global_menu` | `true` |
| [int](class_int.md) | `start_index` | `-1` |
| [bool](class_bool.md) | `switch_on_hover` | `true` |
| [int](class_int.md) | `text_direction` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_menu_count() const` |
| [PopupMenu](class_popupmenu.md) | `get_menu_popup(menu: int) const` |
| [String](class_string.md) | `get_menu_title(menu: int) const` |
| [String](class_string.md) | `get_menu_tooltip(menu: int) const` |
| [bool](class_bool.md) | `is_menu_disabled(menu: int) const` |
| [bool](class_bool.md) | `is_menu_hidden(menu: int) const` |
| [bool](class_bool.md) | `is_native_menu() const` |
| `void` | `set_disable_shortcuts(disabled: bool)` |
| `void` | `set_menu_disabled(menu: int, disabled: bool)` |
| `void` | `set_menu_hidden(menu: int, hidden: bool)` |
| `void` | `set_menu_title(menu: int, title: String)` |
| `void` | `set_menu_tooltip(menu: int, tooltip: String)` |

## Property Descriptions

### `flat` (`bool`)

Flat [MenuBar](class_menubar.md) don't display item decoration.

### `language` (`String`)

Language code used for line-breaking and text shaping algorithms. If left empty, the current locale is used instead.

### `prefer_global_menu` (`bool`)

If `true`, [MenuBar](class_menubar.md) will use system global menu when supported.
			**Note:** If `true` and global menu is supported, this node is not displayed, has zero size, and all its child nodes except [PopupMenu](class_popupmenu.md)s are inaccessible.
			**Note:** This property overrides the value of the `PopupMenu.prefer_native_menu` property of the child nodes.

### `start_index` (`int`)

Position order in the global menu to insert [MenuBar](class_menubar.md) items at. All menu items in the [MenuBar](class_menubar.md) are always inserted as a continuous range. Menus with lower `start_index` are inserted first. Menus with `start_index` equal to `-1` are inserted last.

### `switch_on_hover` (`bool`)

If `true`, when the cursor hovers above menu item, it will close the current [PopupMenu](class_popupmenu.md) and open the other one.

### `text_direction` (`int`)

Base text writing direction.

## Method Descriptions

### `get_menu_count() const`

Returns number of menu items.

### `get_menu_popup(menu: int) const`

Returns [PopupMenu](class_popupmenu.md) associated with menu item.

### `get_menu_title(menu: int) const`

Returns menu item title.

### `get_menu_tooltip(menu: int) const`

Returns menu item tooltip.

### `is_menu_disabled(menu: int) const`

Returns `true` if the menu item is disabled.

### `is_menu_hidden(menu: int) const`

Returns `true` if the menu item is hidden.

### `is_native_menu() const`

Returns `true` if the current system's global menu is supported and used by this [MenuBar](class_menubar.md).

### `set_disable_shortcuts(disabled: bool)`

If `true`, shortcuts are disabled and cannot be used to trigger the button.

### `set_menu_disabled(menu: int, disabled: bool)`

If `true`, menu item is disabled.

### `set_menu_hidden(menu: int, hidden: bool)`

If `true`, menu item is hidden.

### `set_menu_title(menu: int, title: String)`

Sets menu item title.

### `set_menu_tooltip(menu: int, tooltip: String)`

Sets menu item tooltip.

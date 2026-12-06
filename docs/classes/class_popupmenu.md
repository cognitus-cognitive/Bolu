# PopupMenu

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Popup](class_popup.md)

**A modal window used to display a list of options.**

## Description

[PopupMenu](class_popupmenu.md) is a modal window used to display a list of options. Useful for toolbars and context menus.
		The size of a [PopupMenu](class_popupmenu.md) can be limited by using `Window.max_size`. If the height of the list of items is larger than the maximum height of the [PopupMenu](class_popupmenu.md), a [ScrollContainer](class_scrollcontainer.md) within the popup will allow the user to scroll the contents. If no maximum size is set, or if it is set to `0`, the [PopupMenu](class_popupmenu.md) height will be limited by its parent rect.
		All `set_*` methods allow negative item indices, i.e. `-1` to access the last item, `-2` to select the second-to-last item, and so on.
		**Incremental search:** Like [ItemList](class_itemlist.md) and [Tree](class_tree.md), [PopupMenu](class_popupmenu.md) supports searching within the list while the control is focused. Press a key that matches the first letter of an item's name to select the first item starting with the given letter. After that point, there are two ways to perform incremental search: 1) Press the same key again before the timeout duration to select the next item starting with the same letter. 2) Press letter keys that match the rest of the word before the timeout duration to match to select the item in question directly. Both of these actions will be reset to the beginning of the list if the timeout duration has passed since the last keystroke was registered. You can adjust the timeout duration by changing `ProjectSettings.gui/timers/incremental_search_max_interval_msec`.
		**Note:** [PopupMenu](class_popupmenu.md) is invisible by default. To make it visible, call one of the `popup_*` methods from [Window](class_window.md) on the node, such as `Window.popup_centered_clamped`.
		**Note:** The ID values used for items are limited to 32 bits, not full 64 bits of [int](class_int.md). This has a range of `-2^32` to `2^32 - 1`, i.e. `-2147483648` to `2147483647`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `allow_search` | `true` |
| [int](class_int.md) | `canvas_item_default_texture_filter` | `4` |
| [int](class_int.md) | `canvas_item_default_texture_repeat` | `3` |
| [bool](class_bool.md) | `hide_on_checkable_item_selection` | `true` |
| [bool](class_bool.md) | `hide_on_item_selection` | `true` |
| [bool](class_bool.md) | `hide_on_state_item_selection` | `false` |
| [int](class_int.md) | `item_count` | `0` |
| [int](class_int.md) | `item_{index}/checkable` | `0` |
| [bool](class_bool.md) | `item_{index}/checked` | `false` |
| [bool](class_bool.md) | `item_{index}/disabled` | `false` |
| [Texture2D](class_texture2d.md) | `item_{index}/icon` | `—` |
| [int](class_int.md) | `item_{index}/id` | `0` |
| [bool](class_bool.md) | `item_{index}/separator` | `false` |
| [String](class_string.md) | `item_{index}/text` | `""` |
| [bool](class_bool.md) | `prefer_native_menu` | `false` |
| [bool](class_bool.md) | `search_bar_enabled` | `false` |
| [bool](class_bool.md) | `search_bar_fuzzy_search_enabled` | `true` |
| [int](class_int.md) | `search_bar_fuzzy_search_max_misses` | `2` |
| [int](class_int.md) | `search_bar_min_item_count` | `0` |
| [bool](class_bool.md) | `shrink_height` | `true` |
| [bool](class_bool.md) | `shrink_width` | `true` |
| [float](class_float.md) | `submenu_popup_delay` | `0.2` |
| [int](class_int.md) | `system_menu_id` | `0` |
| [bool](class_bool.md) | `transparent` | `true` |
| [bool](class_bool.md) | `transparent_bg` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `activate_item_by_event(event: InputEvent, for_global_only: bool = false)` |
| `void` | `add_check_item(label: String, id: int = -1, accel: int = 0)` |
| `void` | `add_check_shortcut(shortcut: Shortcut, id: int = -1, global: bool = false)` |
| `void` | `add_icon_check_item(texture: Texture2D, label: String, id: int = -1, accel: int = 0)` |
| `void` | `add_icon_check_shortcut(texture: Texture2D, shortcut: Shortcut, id: int = -1, global: bool = false)` |
| `void` | `add_icon_item(texture: Texture2D, label: String, id: int = -1, accel: int = 0)` |
| `void` | `add_icon_radio_check_item(texture: Texture2D, label: String, id: int = -1, accel: int = 0)` |
| `void` | `add_icon_radio_check_shortcut(texture: Texture2D, shortcut: Shortcut, id: int = -1, global: bool = false)` |
| `void` | `add_icon_shortcut(texture: Texture2D, shortcut: Shortcut, id: int = -1, global: bool = false, allow_echo: bool = false)` |
| `void` | `add_item(label: String, id: int = -1, accel: int = 0)` |
| `void` | `add_multistate_item(label: String, max_states: int, default_state: int = 0, id: int = -1, accel: int = 0)` |
| `void` | `add_radio_check_item(label: String, id: int = -1, accel: int = 0)` |
| `void` | `add_radio_check_shortcut(shortcut: Shortcut, id: int = -1, global: bool = false)` |
| `void` | `add_separator(label: String = "", id: int = -1)` |
| `void` | `add_shortcut(shortcut: Shortcut, id: int = -1, global: bool = false, allow_echo: bool = false)` |
| `void` | `add_submenu_item(label: String, submenu: String, id: int = -1)` |
| `void` | `add_submenu_node_item(label: String, submenu: PopupMenu, id: int = -1)` |
| `void` | `clear(free_submenus: bool = false)` |
| [int](class_int.md) | `get_focused_item() const` |
| [int](class_int.md) | `get_item_accelerator(index: int) const` |
| [int](class_int.md) | `get_item_auto_translate_mode(index: int) const` |
| [Texture2D](class_texture2d.md) | `get_item_icon(index: int) const` |
| [int](class_int.md) | `get_item_icon_max_width(index: int) const` |
| [Color](class_color.md) | `get_item_icon_modulate(index: int) const` |
| [int](class_int.md) | `get_item_id(index: int) const` |
| [int](class_int.md) | `get_item_indent(index: int) const` |
| [int](class_int.md) | `get_item_index(id: int) const` |
| [String](class_string.md) | `get_item_language(index: int) const` |
| [Variant](class_variant.md) | `get_item_metadata(index: int) const` |
| [int](class_int.md) | `get_item_multistate(index: int) const` |
| [int](class_int.md) | `get_item_multistate_max(index: int) const` |
| [Shortcut](class_shortcut.md) | `get_item_shortcut(index: int) const` |
| [String](class_string.md) | `get_item_submenu(index: int) const` |
| [PopupMenu](class_popupmenu.md) | `get_item_submenu_node(index: int) const` |
| [String](class_string.md) | `get_item_text(index: int) const` |
| [int](class_int.md) | `get_item_text_direction(index: int) const` |
| [String](class_string.md) | `get_item_tooltip(index: int) const` |
| [bool](class_bool.md) | `is_item_checkable(index: int) const` |
| [bool](class_bool.md) | `is_item_checked(index: int) const` |
| [bool](class_bool.md) | `is_item_disabled(index: int) const` |
| [bool](class_bool.md) | `is_item_radio_checkable(index: int) const` |
| [bool](class_bool.md) | `is_item_separator(index: int) const` |
| [bool](class_bool.md) | `is_item_shortcut_disabled(index: int) const` |
| [bool](class_bool.md) | `is_native_menu() const` |
| [bool](class_bool.md) | `is_system_menu() const` |
| `void` | `remove_item(index: int)` |
| `void` | `scroll_to_item(index: int)` |
| `void` | `set_focused_item(index: int)` |
| `void` | `set_item_accelerator(index: int, accel: int)` |
| `void` | `set_item_as_checkable(index: int, enable: bool)` |
| `void` | `set_item_as_radio_checkable(index: int, enable: bool)` |
| `void` | `set_item_as_separator(index: int, enable: bool)` |
| `void` | `set_item_auto_translate_mode(index: int, mode: int)` |
| `void` | `set_item_checked(index: int, checked: bool)` |
| `void` | `set_item_disabled(index: int, disabled: bool)` |
| `void` | `set_item_icon(index: int, icon: Texture2D)` |
| `void` | `set_item_icon_max_width(index: int, width: int)` |
| `void` | `set_item_icon_modulate(index: int, modulate: Color)` |
| `void` | `set_item_id(index: int, id: int)` |
| `void` | `set_item_indent(index: int, indent: int)` |
| `void` | `set_item_index(index: int, target_index: int)` |
| `void` | `set_item_language(index: int, language: String)` |
| `void` | `set_item_metadata(index: int, metadata: Variant)` |
| `void` | `set_item_multistate(index: int, state: int)` |
| `void` | `set_item_multistate_max(index: int, max_states: int)` |
| `void` | `set_item_shortcut(index: int, shortcut: Shortcut, global: bool = false)` |
| `void` | `set_item_shortcut_disabled(index: int, disabled: bool)` |
| `void` | `set_item_submenu(index: int, submenu: String)` |
| `void` | `set_item_submenu_node(index: int, submenu: PopupMenu)` |
| `void` | `set_item_text(index: int, text: String)` |
| `void` | `set_item_text_direction(index: int, direction: int)` |
| `void` | `set_item_tooltip(index: int, tooltip: String)` |
| `void` | `toggle_item_checked(index: int)` |
| `void` | `toggle_item_multistate(index: int)` |

## Signals

- **`id_focused(id: int)`** — Emitted when the user navigated to an item of some `id` using the `ProjectSettings.input/ui_up` or `ProjectSettings.input/ui_down` input action.
- **`id_pressed(id: int)`** — Emitted when an item of some `id` is pressed. Also emitted when its accelerator is activated on macOS.
				**Note:** If `id` is negative (either explicitly or due to overflow), this will return the corresponding index instead.
- **`index_pressed(index: int)`** — Emitted when an item of some `index` is pressed. Also emitted when its accelerator is activated on macOS.
- **`menu_changed()`** — Emitted when any item is added, modified or removed.

## Property Descriptions

### `allow_search` (`bool`)

If `true`, allows navigating [PopupMenu](class_popupmenu.md) with letter keys.

### `hide_on_checkable_item_selection` (`bool`)

If `true`, hides the [PopupMenu](class_popupmenu.md) when a checkbox or radio button is selected.

### `hide_on_item_selection` (`bool`)

If `true`, hides the [PopupMenu](class_popupmenu.md) when an item is selected.

### `hide_on_state_item_selection` (`bool`)

If `true`, hides the [PopupMenu](class_popupmenu.md) when a state item is selected.

### `item_count` (`int`)

The number of items currently in the list.

### `item_{index}/checkable` (`int`)

The checkable item type of the item at `index`.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `item_{index}/checked` (`bool`)

If `true`, the item at `index` is checked.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `item_{index}/disabled` (`bool`)

If `true`, the item at `index` is disabled.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `item_{index}/icon` (`Texture2D`)

The icon of the item at `index`.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `item_{index}/id` (`int`)

The ID of the item at `index`.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `item_{index}/separator` (`bool`)

If `true`, the item at `index` is a separator.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `item_{index}/text` (`String`)

The text of the item at `index`.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `prefer_native_menu` (`bool`)

If `true`, [MenuBar](class_menubar.md) will use native menu when supported.
			**Note:** If [PopupMenu](class_popupmenu.md) is linked to [StatusIndicator](class_statusindicator.md), [MenuBar](class_menubar.md), or another [PopupMenu](class_popupmenu.md) item it can use native menu regardless of this property, use `is_native_menu` to check it.

### `search_bar_enabled` (`bool`)

If `true`, shows a search bar at the top of the [PopupMenu](class_popupmenu.md) for filtering items. See `search_bar_min_item_count` for dynamically controlling its visibility based on the number of items.
			**Note:** When enabled, `allow_search` is ignored.

### `search_bar_fuzzy_search_enabled` (`bool`)

If `true`, enables fuzzy searching in the [PopupMenu](class_popupmenu.md) search bar. This allows the search results to include items that almost match the search query, as well items that match the individual characters of the search query, but not in sequence.
			Use `search_bar_fuzzy_search_max_misses` to set the maximum number of mismatches allowed in the search results.

### `search_bar_fuzzy_search_max_misses` (`int`)

Sets the maximum number of mismatches allowed in each search result when fuzzy searching is enabled for the [PopupMenu](class_popupmenu.md) search bar. Any item with more mismatches will be hidden from the search results.

### `search_bar_min_item_count` (`int`)

Sets the minimum number of items required for the search bar to be visible. `search_bar_enabled` must be `true` for this to have any effect. Separator items are not counted.

### `shrink_height` (`bool`)

If `true`, shrinks [PopupMenu](class_popupmenu.md) to minimum height when it's shown.

### `shrink_width` (`bool`)

If `true`, shrinks [PopupMenu](class_popupmenu.md) to minimum width when it's shown.

### `submenu_popup_delay` (`float`)

Sets the delay time in seconds for the submenu item to popup on mouse hovering. If the popup menu is added as a child of another (acting as a submenu), it will inherit the delay time of the parent menu item.
			**Note:** If the mouse is exiting a submenu item with an open submenu and enters a different submenu item, the submenu popup delay time is affected by the direction of the mouse movement toward the open submenu. If the mouse is moving toward the submenu, the open submenu will wait approximately `0.5` seconds before closing, which then allows the hovered submenu item to open. This additional delay allows the mouse time to move to the open submenu across other menu items without prematurely closing. If the mouse is not moving toward the open submenu, for example in a downward direction, the open submenu will close immediately.

### `system_menu_id` (`int`)

If set to one of the values of `NativeMenu.SystemMenus`, this [PopupMenu](class_popupmenu.md) is bound to the special system menu. Only one [PopupMenu](class_popupmenu.md) can be bound to each special menu at a time.

## Method Descriptions

### `activate_item_by_event(event: InputEvent, for_global_only: bool = false)`

Checks the provided `event` against the [PopupMenu](class_popupmenu.md)'s shortcuts and accelerators, and activates the first item with matching events. If `for_global_only` is `true`, only shortcuts and accelerators with `global` set to `true` will be called.
				Returns `true` if an item was successfully activated.
				**Note:** Certain [Control](class_control.md)s, such as [MenuButton](class_menubutton.md), will call this method automatically.

### `add_check_item(label: String, id: int = -1, accel: int = 0)`

Adds a new checkable item with text `label`.
				An `id` can optionally be provided, as well as an accelerator (`accel`). If no `id` is provided, one will be created from the index. If no `accel` is provided, then the default value of 0 (corresponding to `@GlobalScope.KEY_NONE`) will be assigned to the item (which means it won't have any accelerator). See `get_item_accelerator` for more info on accelerators.
				**Note:** Checkable items just display a checkmark, but don't have any built-in checking behavior and must be checked/unchecked manually. See `set_item_checked` for more info on how to control it.

### `add_check_shortcut(shortcut: Shortcut, id: int = -1, global: bool = false)`

Adds a new checkable item and assigns the specified [Shortcut](class_shortcut.md) to it. Sets the label of the checkbox to the [Shortcut](class_shortcut.md)'s name.
				An `id` can optionally be provided. If no `id` is provided, one will be created from the index.
				**Note:** Checkable items just display a checkmark, but don't have any built-in checking behavior and must be checked/unchecked manually. See `set_item_checked` for more info on how to control it.

### `add_icon_check_item(texture: Texture2D, label: String, id: int = -1, accel: int = 0)`

Adds a new checkable item with text `label` and icon `texture`.
				An `id` can optionally be provided, as well as an accelerator (`accel`). If no `id` is provided, one will be created from the index. If no `accel` is provided, then the default value of 0 (corresponding to `@GlobalScope.KEY_NONE`) will be assigned to the item (which means it won't have any accelerator). See `get_item_accelerator` for more info on accelerators.
				**Note:** Checkable items just display a checkmark, but don't have any built-in checking behavior and must be checked/unchecked manually. See `set_item_checked` for more info on how to control it.

### `add_icon_check_shortcut(texture: Texture2D, shortcut: Shortcut, id: int = -1, global: bool = false)`

Adds a new checkable item and assigns the specified [Shortcut](class_shortcut.md) and icon `texture` to it. Sets the label of the checkbox to the [Shortcut](class_shortcut.md)'s name.
				An `id` can optionally be provided. If no `id` is provided, one will be created from the index.
				**Note:** Checkable items just display a checkmark, but don't have any built-in checking behavior and must be checked/unchecked manually. See `set_item_checked` for more info on how to control it.

### `add_icon_item(texture: Texture2D, label: String, id: int = -1, accel: int = 0)`

Adds a new item with text `label` and icon `texture`.
				An `id` can optionally be provided, as well as an accelerator (`accel`). If no `id` is provided, one will be created from the index. If no `accel` is provided, then the default value of 0 (corresponding to `@GlobalScope.KEY_NONE`) will be assigned to the item (which means it won't have any accelerator). See `get_item_accelerator` for more info on accelerators.

### `add_icon_radio_check_item(texture: Texture2D, label: String, id: int = -1, accel: int = 0)`

Same as `add_icon_check_item`, but uses a radio check button.

### `add_icon_radio_check_shortcut(texture: Texture2D, shortcut: Shortcut, id: int = -1, global: bool = false)`

Same as `add_icon_check_shortcut`, but uses a radio check button.

### `add_icon_shortcut(texture: Texture2D, shortcut: Shortcut, id: int = -1, global: bool = false, allow_echo: bool = false)`

Adds a new item and assigns the specified [Shortcut](class_shortcut.md) and icon `texture` to it. Sets the label of the checkbox to the [Shortcut](class_shortcut.md)'s name.
				An `id` can optionally be provided. If no `id` is provided, one will be created from the index.
				If `allow_echo` is `true`, the shortcut can be activated with echo events.

### `add_item(label: String, id: int = -1, accel: int = 0)`

Adds a new item with text `label`.
				An `id` can optionally be provided, as well as an accelerator (`accel`). If no `id` is provided, one will be created from the index. If no `accel` is provided, then the default value of 0 (corresponding to `@GlobalScope.KEY_NONE`) will be assigned to the item (which means it won't have any accelerator). See `get_item_accelerator` for more info on accelerators.
				**Note:** The provided `id` is used only in `id_pressed` and `id_focused` signals. It's not related to the `index` arguments in e.g. `set_item_checked`.

### `add_multistate_item(label: String, max_states: int, default_state: int = 0, id: int = -1, accel: int = 0)`

Adds a new multistate item with text `label`.
				Contrarily to normal binary items, multistate items can have more than two states, as defined by `max_states`. The default value is defined by `default_state`.
				An `id` can optionally be provided, as well as an accelerator (`accel`). If no `id` is provided, one will be created from the index. If no `accel` is provided, then the default value of 0 (corresponding to `@GlobalScope.KEY_NONE`) will be assigned to the item (which means it won't have any accelerator). See `get_item_accelerator` for more info on accelerators.
				
func _ready():
					add_multistate_item("Item", 3, 0)

					index_pressed.connect(func(index: int):
							toggle_item_multistate(index)
							match get_item_multistate(index):
								0:
									print("First state")
								1:
									print("Second state")
								2:
									print("Third state")
						)

				**Note:** Multistate items don't update their state automatically and must be done manually. See `toggle_item_multistate`, `set_item_multistate` and `get_item_multistate` for more info on how to control it.

### `add_radio_check_item(label: String, id: int = -1, accel: int = 0)`

Adds a new radio check button with text `label`.
				An `id` can optionally be provided, as well as an accelerator (`accel`). If no `id` is provided, one will be created from the index. If no `accel` is provided, then the default value of 0 (corresponding to `@GlobalScope.KEY_NONE`) will be assigned to the item (which means it won't have any accelerator). See `get_item_accelerator` for more info on accelerators.
				**Note:** Checkable items just display a checkmark, but don't have any built-in checking behavior and must be checked/unchecked manually. See `set_item_checked` for more info on how to control it.

### `add_radio_check_shortcut(shortcut: Shortcut, id: int = -1, global: bool = false)`

Adds a new radio check button and assigns a [Shortcut](class_shortcut.md) to it. Sets the label of the checkbox to the [Shortcut](class_shortcut.md)'s name.
				An `id` can optionally be provided. If no `id` is provided, one will be created from the index.
				**Note:** Checkable items just display a checkmark, but don't have any built-in checking behavior and must be checked/unchecked manually. See `set_item_checked` for more info on how to control it.

### `add_separator(label: String = "", id: int = -1)`

Adds a separator between items. Separators also occupy an index, which you can set by using the `id` parameter.
				A `label` can optionally be provided, which will appear at the center of the separator.

### `add_shortcut(shortcut: Shortcut, id: int = -1, global: bool = false, allow_echo: bool = false)`

Adds a [Shortcut](class_shortcut.md).
				An `id` can optionally be provided. If no `id` is provided, one will be created from the index.
				If `allow_echo` is `true`, the shortcut can be activated with echo events.

### `add_submenu_item(label: String, submenu: String, id: int = -1)`

Adds an item that will act as a submenu of the parent [PopupMenu](class_popupmenu.md) node when clicked. The `submenu` argument must be the name of an existing [PopupMenu](class_popupmenu.md) that has been added as a child to this node. This submenu will be shown when the item is clicked, hovered for long enough, or activated using the `ui_select` or `ui_right` input actions.
				An `id` can optionally be provided. If no `id` is provided, one will be created from the index.

### `add_submenu_node_item(label: String, submenu: PopupMenu, id: int = -1)`

Adds an item that will act as a submenu of the parent [PopupMenu](class_popupmenu.md) node when clicked. This submenu will be shown when the item is clicked, hovered for long enough, or activated using the `ui_select` or `ui_right` input actions.
				`submenu` must be either child of this [PopupMenu](class_popupmenu.md) or has no parent node (in which case it will be automatically added as a child). If the `submenu` popup has another parent, this method will fail.
				An `id` can optionally be provided. If no `id` is provided, one will be created from the index.

### `clear(free_submenus: bool = false)`

Removes all items from the [PopupMenu](class_popupmenu.md). If `free_submenus` is `true`, the submenu nodes are automatically freed.

### `get_focused_item() const`

Returns the index of the currently focused item. Returns `-1` if no item is focused.

### `get_item_accelerator(index: int) const`

Returns the accelerator of the item at the given `index`. An accelerator is a keyboard shortcut that can be pressed to trigger the menu button even if it's not currently open. The return value is an integer which is generally a combination of `KeyModifierMask`s and `Key`s using bitwise OR such as `KEY_MASK_CTRL | KEY_A` (`Ctrl + A`). If no accelerator is defined for the specified `index`, `get_item_accelerator` returns `0` (corresponding to `@GlobalScope.KEY_NONE`).

### `get_item_auto_translate_mode(index: int) const`

Returns the auto translate mode of the item at the given `index`.

### `get_item_icon(index: int) const`

Returns the icon of the item at the given `index`.

### `get_item_icon_max_width(index: int) const`

Returns the maximum allowed width of the icon for the item at the given `index`.

### `get_item_icon_modulate(index: int) const`

Returns a [Color](class_color.md) modulating the item's icon at the given `index`.

### `get_item_id(index: int) const`

Returns the ID of the item at the given `index`.

### `get_item_indent(index: int) const`

Returns the horizontal offset of the item at the given `index`.

### `get_item_index(id: int) const`

Returns the index of the item containing the specified `id`. The index is automatically assigned to each item by the engine when added and represents the order items will be displayed.

### `get_item_language(index: int) const`

Returns item's text language code.

### `get_item_metadata(index: int) const`

Returns the metadata of the specified item, which might be of any type. You can set it with `set_item_metadata`, which provides a simple way of assigning context data to items.

### `get_item_multistate(index: int) const`

Returns the state of the item at the given `index`.

### `get_item_multistate_max(index: int) const`

Returns the max states of the item at the given `index`.

### `get_item_shortcut(index: int) const`

Returns the [Shortcut](class_shortcut.md) associated with the item at the given `index`.

### `get_item_submenu(index: int) const`

Returns the submenu name of the item at the given `index`. See `add_submenu_item` for more info on how to add a submenu.

### `get_item_submenu_node(index: int) const`

Returns the submenu of the item at the given `index`, or `null` if no submenu was added. See `add_submenu_node_item` for more info on how to add a submenu.

### `get_item_text(index: int) const`

Returns the text of the item at the given `index`.

### `get_item_text_direction(index: int) const`

Returns item's text base writing direction.

### `get_item_tooltip(index: int) const`

Returns the tooltip associated with the item at the given `index`.

### `is_item_checkable(index: int) const`

Returns `true` if the item at the given `index` is checkable in some way, i.e. if it has a checkbox or radio button.
				**Note:** Checkable items just display a checkmark or radio button, but don't have any built-in checking behavior and must be checked/unchecked manually.

### `is_item_checked(index: int) const`

Returns `true` if the item at the given `index` is checked.

### `is_item_disabled(index: int) const`

Returns `true` if the item at the given `index` is disabled. When it is disabled it can't be selected, or its action invoked.
				See `set_item_disabled` for more info on how to disable an item.

### `is_item_radio_checkable(index: int) const`

Returns `true` if the item at the given `index` has radio button-style checkability.
				**Note:** This is purely cosmetic; you must add the logic for checking/unchecking items in radio groups.

### `is_item_separator(index: int) const`

Returns `true` if the item is a separator. If it is, it will be displayed as a line. See `add_separator` for more info on how to add a separator.

### `is_item_shortcut_disabled(index: int) const`

Returns `true` if the specified item's shortcut is disabled.

### `is_native_menu() const`

Returns `true` if the system native menu is supported and currently used by this [PopupMenu](class_popupmenu.md).

### `is_system_menu() const`

Returns `true` if the menu is bound to the special system menu.

### `remove_item(index: int)`

Removes the item at the given `index` from the menu.
				**Note:** The indices of items after the removed item will be shifted by one.

### `scroll_to_item(index: int)`

Moves the scroll view to make the item at the given `index` visible.

### `set_focused_item(index: int)`

Sets the currently focused item as the given `index`.
				Passing `-1` as the index makes so that no item is focused.

### `set_item_accelerator(index: int, accel: int)`

Sets the accelerator of the item at the given `index`. An accelerator is a keyboard shortcut that can be pressed to trigger the menu button even if it's not currently open. `accel` is generally a combination of `KeyModifierMask`s and `Key`s using bitwise OR such as `KEY_MASK_CTRL | KEY_A` (`Ctrl + A`).

### `set_item_as_checkable(index: int, enable: bool)`

Sets whether the item at the given `index` has a checkbox. If `false`, sets the type of the item to plain text.
				**Note:** Checkable items just display a checkmark, but don't have any built-in checking behavior and must be checked/unchecked manually.

### `set_item_as_radio_checkable(index: int, enable: bool)`

Sets the type of the item at the given `index` to radio button. If `false`, sets the type of the item to plain text.

### `set_item_as_separator(index: int, enable: bool)`

Mark the item at the given `index` as a separator, which means that it would be displayed as a line. If `false`, sets the type of the item to plain text.

### `set_item_auto_translate_mode(index: int, mode: int)`

Sets the auto translate mode of the item at the given `index`.
				Items use `Node.AUTO_TRANSLATE_MODE_INHERIT` by default, which uses the same auto translate mode as the [PopupMenu](class_popupmenu.md) itself.

### `set_item_checked(index: int, checked: bool)`

Sets the checkstate status of the item at the given `index`.

### `set_item_disabled(index: int, disabled: bool)`

Enables/disables the item at the given `index`. When it is disabled, it can't be selected and its action can't be invoked.

### `set_item_icon(index: int, icon: Texture2D)`

Replaces the [Texture2D](class_texture2d.md) icon of the item at the given `index`.

### `set_item_icon_max_width(index: int, width: int)`

Sets the maximum allowed width of the icon for the item at the given `index`. This limit is applied on top of the default size of the icon and on top of `icon_max_width`. The height is adjusted according to the icon's ratio.

### `set_item_icon_modulate(index: int, modulate: Color)`

Sets a modulating [Color](class_color.md) of the item's icon at the given `index`.

### `set_item_id(index: int, id: int)`

Sets the `id` of the item at the given `index`.
				The `id` is used in `id_pressed` and `id_focused` signals.

### `set_item_indent(index: int, indent: int)`

Sets the horizontal offset of the item at the given `index`.

### `set_item_index(index: int, target_index: int)`

Changes the index of the item at index `index` to be at index `target_index`. This can be used to move an item above other items. The moved item will keep the same ID, even if it was generated from the original index.
				**Note:** The indices of any items between index `index` and index `target_index` will be shifted by one.

### `set_item_language(index: int, language: String)`

Sets the language code of the text for the item at the given index to `language`. This is used for line-breaking and text shaping algorithms. If `language` is empty, the current locale is used.

### `set_item_metadata(index: int, metadata: Variant)`

Sets the metadata of an item, which may be of any type. You can later get it with `get_item_metadata`, which provides a simple way of assigning context data to items.

### `set_item_multistate(index: int, state: int)`

Sets the state of a multistate item. See `add_multistate_item` for details.

### `set_item_multistate_max(index: int, max_states: int)`

Sets the max states of a multistate item. See `add_multistate_item` for details.

### `set_item_shortcut(index: int, shortcut: Shortcut, global: bool = false)`

Sets a [Shortcut](class_shortcut.md) for the item at the given `index`.

### `set_item_shortcut_disabled(index: int, disabled: bool)`

Disables the [Shortcut](class_shortcut.md) of the item at the given `index`.

### `set_item_submenu(index: int, submenu: String)`

Sets the submenu of the item at the given `index`. The submenu is the name of a child [PopupMenu](class_popupmenu.md) node that would be shown when the item is clicked.

### `set_item_submenu_node(index: int, submenu: PopupMenu)`

Sets the submenu of the item at the given `index`. The submenu is a [PopupMenu](class_popupmenu.md) node that would be shown when the item is clicked. It must either be a child of this [PopupMenu](class_popupmenu.md) or has no parent (in which case it will be automatically added as a child). If the `submenu` popup has another parent, this method will fail.

### `set_item_text(index: int, text: String)`

Sets the text of the item at the given `index`.

### `set_item_text_direction(index: int, direction: int)`

Sets item's text base writing direction.

### `set_item_tooltip(index: int, tooltip: String)`

Sets the [String](class_string.md) tooltip of the item at the given `index`.

### `toggle_item_checked(index: int)`

Toggles the check state of the item at the given `index`.

### `toggle_item_multistate(index: int)`

Cycle to the next state of a multistate item. See `add_multistate_item` for details.

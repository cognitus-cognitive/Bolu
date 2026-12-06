# OptionButton

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Button](class_button.md)

**A button that brings up a dropdown with selectable options when pressed.**

## Description

[OptionButton](class_optionbutton.md) is a type of button that brings up a dropdown with selectable items when pressed. The item selected becomes the "current" item and is displayed as the button text.
		See also [BaseButton](class_basebutton.md) which contains common properties and methods associated with this node.
		**Note:** The IDs used for items are limited to signed 32-bit integers, not the full 64 bits of [int](class_int.md). These have a range of `-2^31` to `2^31 - 1`, that is, `-2147483648` to `2147483647`.
		**Note:** The `Button.text` and `Button.icon` properties are set automatically based on the selected item. They shouldn't be changed manually.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `action_mode` | `0` |
| [int](class_int.md) | `alignment` | `0` |
| [bool](class_bool.md) | `allow_reselect` | `false` |
| [bool](class_bool.md) | `fit_to_longest_item` | `true` |
| [int](class_int.md) | `item_count` | `0` |
| [bool](class_bool.md) | `popup/item_{index}/disabled` | `false` |
| [Texture2D](class_texture2d.md) | `popup/item_{index}/icon` | `—` |
| [int](class_int.md) | `popup/item_{index}/id` | `0` |
| [bool](class_bool.md) | `popup/item_{index}/separator` | `false` |
| [String](class_string.md) | `popup/item_{index}/text` | `""` |
| [bool](class_bool.md) | `search_bar_enabled` | `false` |
| [bool](class_bool.md) | `search_bar_fuzzy_search_enabled` | `true` |
| [int](class_int.md) | `search_bar_fuzzy_search_max_misses` | `2` |
| [int](class_int.md) | `search_bar_min_item_count` | `0` |
| [int](class_int.md) | `selected` | `-1` |
| [bool](class_bool.md) | `toggle_mode` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_icon_item(texture: Texture2D, label: String, id: int = -1)` |
| `void` | `add_item(label: String, id: int = -1)` |
| `void` | `add_separator(text: String = "")` |
| `void` | `clear()` |
| [int](class_int.md) | `get_item_auto_translate_mode(idx: int) const` |
| [Texture2D](class_texture2d.md) | `get_item_icon(idx: int) const` |
| [int](class_int.md) | `get_item_id(idx: int) const` |
| [int](class_int.md) | `get_item_index(id: int) const` |
| [Variant](class_variant.md) | `get_item_metadata(idx: int) const` |
| [String](class_string.md) | `get_item_text(idx: int) const` |
| [String](class_string.md) | `get_item_tooltip(idx: int) const` |
| [PopupMenu](class_popupmenu.md) | `get_popup() const` |
| [int](class_int.md) | `get_selectable_item(from_last: bool = false) const` |
| [int](class_int.md) | `get_selected_id() const` |
| [Variant](class_variant.md) | `get_selected_metadata() const` |
| [bool](class_bool.md) | `has_selectable_items() const` |
| [bool](class_bool.md) | `is_item_disabled(idx: int) const` |
| [bool](class_bool.md) | `is_item_separator(idx: int) const` |
| `void` | `remove_item(idx: int)` |
| `void` | `select(idx: int)` |
| `void` | `set_disable_shortcuts(disabled: bool)` |
| `void` | `set_item_auto_translate_mode(idx: int, mode: int)` |
| `void` | `set_item_disabled(idx: int, disabled: bool)` |
| `void` | `set_item_icon(idx: int, texture: Texture2D)` |
| `void` | `set_item_id(idx: int, id: int)` |
| `void` | `set_item_metadata(idx: int, metadata: Variant)` |
| `void` | `set_item_text(idx: int, text: String)` |
| `void` | `set_item_tooltip(idx: int, tooltip: String)` |
| `void` | `show_popup()` |

## Signals

- **`item_focused(index: int)`** — Emitted when the user navigates to an item using the `ProjectSettings.input/ui_up` or `ProjectSettings.input/ui_down` input actions. The index of the item focused is passed as argument.
- **`item_selected(index: int)`** — Emitted when the current item has been changed by the user. The index of the item selected is passed as argument.
				`allow_reselect` must be enabled to reselect an item.

## Property Descriptions

### `allow_reselect` (`bool`)

If `true`, the currently selected item can be selected again.

### `fit_to_longest_item` (`bool`)

If `true`, minimum size will be determined by the longest item's width, instead of the currently selected one's. It will also take the popup's margins into account, making the button match its total width.
			**Note:** For performance reasons, the minimum size doesn't update immediately when adding, removing or modifying items.

### `item_count` (`int`)

The number of items to select from.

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

### `search_bar_enabled` (`bool`)

If `true`, shows a search bar at the top of the [PopupMenu](class_popupmenu.md) for filtering items. See `search_bar_min_item_count` for dynamically controlling its visibility based on the number of items.

### `search_bar_fuzzy_search_enabled` (`bool`)

If `true`, enables fuzzy searching in the [PopupMenu](class_popupmenu.md) search bar. This allows the search results to include items that almost match the search query, as well items that match the individual characters of the search query, but not in sequence.
			Use `search_bar_fuzzy_search_max_misses` to set the maximum number of mismatches allowed in the search results.

### `search_bar_fuzzy_search_max_misses` (`int`)

Sets the maximum number of mismatches allowed in each search result when fuzzy searching is enabled for the [PopupMenu](class_popupmenu.md) search bar. Any item with more mismatches will be hidden from the search results.

### `search_bar_min_item_count` (`int`)

Sets the minimum number of items required for the [PopupMenu](class_popupmenu.md) search bar to be visible. `search_bar_enabled` must be `true` for this to have any effect.

### `selected` (`int`)

The index of the currently selected item, or `-1` if no item is selected.

## Method Descriptions

### `add_icon_item(texture: Texture2D, label: String, id: int = -1)`

Adds an item, with a `texture` icon, text `label` and (optionally) `id`. If no `id` is passed, the item index will be used as the item's ID. New items are appended at the end.
				**Note:** The item will be selected if there are no other items.

### `add_item(label: String, id: int = -1)`

Adds an item, with text `label` and (optionally) `id`. If no `id` is passed, the item index will be used as the item's ID. New items are appended at the end.
				**Note:** The item will be selected if there are no other items.

### `add_separator(text: String = "")`

Adds a separator to the list of items. Separators help to group items, and can optionally be given a `text` header. A separator also gets an index assigned, and is appended at the end of the item list.

### `clear()`

Clears all the items in the [OptionButton](class_optionbutton.md).

### `get_item_auto_translate_mode(idx: int) const`

Returns the auto translate mode of the item at index `idx`.

### `get_item_icon(idx: int) const`

Returns the icon of the item at index `idx`.

### `get_item_id(idx: int) const`

Returns the ID of the item at index `idx`.

### `get_item_index(id: int) const`

Returns the index of the item with the given `id`.

### `get_item_metadata(idx: int) const`

Retrieves the metadata of an item. Metadata may be any type and can be used to store extra information about an item, such as an external string ID.

### `get_item_text(idx: int) const`

Returns the text of the item at index `idx`.

### `get_item_tooltip(idx: int) const`

Returns the tooltip of the item at index `idx`.

### `get_popup() const`

Returns the [PopupMenu](class_popupmenu.md) contained in this button.
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `Window.visible` property.

### `get_selectable_item(from_last: bool = false) const`

Returns the index of the first item which is not disabled, or marked as a separator. If `from_last` is `true`, the items will be searched in reverse order.
				Returns `-1` if no item is found.

### `get_selected_id() const`

Returns the ID of the selected item, or `-1` if no item is selected.

### `get_selected_metadata() const`

Gets the metadata of the selected item. Metadata for items can be set using `set_item_metadata`.

### `has_selectable_items() const`

Returns `true` if this button contains at least one item which is not disabled, or marked as a separator.

### `is_item_disabled(idx: int) const`

Returns `true` if the item at index `idx` is disabled.

### `is_item_separator(idx: int) const`

Returns `true` if the item at index `idx` is marked as a separator.

### `remove_item(idx: int)`

Removes the item at index `idx`.

### `select(idx: int)`

Selects an item by index and makes it the current item. This will work even if the item is disabled.
				Passing `-1` as the index deselects any currently selected item.

### `set_disable_shortcuts(disabled: bool)`

If `true`, shortcuts are disabled and cannot be used to trigger the button.

### `set_item_auto_translate_mode(idx: int, mode: int)`

Sets the auto translate mode of the item at index `idx`.
				Items use `Node.AUTO_TRANSLATE_MODE_INHERIT` by default, which uses the same auto translate mode as the [OptionButton](class_optionbutton.md) itself.

### `set_item_disabled(idx: int, disabled: bool)`

Sets whether the item at index `idx` is disabled.
				Disabled items are drawn differently in the dropdown and are not selectable by the user. If the current selected item is set as disabled, it will remain selected.

### `set_item_icon(idx: int, texture: Texture2D)`

Sets the icon of the item at index `idx`.

### `set_item_id(idx: int, id: int)`

Sets the ID of the item at index `idx`.

### `set_item_metadata(idx: int, metadata: Variant)`

Sets the metadata of an item. Metadata may be of any type and can be used to store extra information about an item, such as an external string ID.

### `set_item_text(idx: int, text: String)`

Sets the text of the item at index `idx`.

### `set_item_tooltip(idx: int, tooltip: String)`

Sets the tooltip of the item at index `idx`.

### `show_popup()`

Adjusts popup position and sizing for the [OptionButton](class_optionbutton.md), then shows the [PopupMenu](class_popupmenu.md). Prefer this over using `get_popup().popup()`.

# ItemList

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Control](class_control.md)

**A vertical list of selectable items with one or multiple columns.**

## Description

This control provides a vertical list of selectable items that may be in a single or in multiple columns, with each item having options for text and an icon. Tooltips are supported and may be different for every item in the list.
		Selectable items in the list may be selected or deselected and multiple selection may be enabled. Selection with right mouse button may also be enabled to allow use of popup context menus. Items may also be "activated" by double-clicking them or by pressing `Enter`.
		Item text only supports single-line strings. Newline characters (e.g. `\n`) in the string won't produce a newline. Text wrapping is enabled in `ICON_MODE_TOP` mode, but the column's width is adjusted to fully fit its content by default. You need to set `fixed_column_width` greater than zero to wrap the text.
		All `set_*` methods allow negative item indices, i.e. `-1` to access the last item, `-2` to select the second-to-last item, and so on.
		**Incremental search:** Like [PopupMenu](class_popupmenu.md) and [Tree](class_tree.md), [ItemList](class_itemlist.md) supports searching within the list while the control is focused. Press a key that matches the first letter of an item's name to select the first item starting with the given letter. After that point, there are two ways to perform incremental search: 1) Press the same key again before the timeout duration to select the next item starting with the same letter. 2) Press letter keys that match the rest of the word before the timeout duration to match to select the item in question directly. Both of these actions will be reset to the beginning of the list if the timeout duration has passed since the last keystroke was registered. You can adjust the timeout duration by changing `ProjectSettings.gui/timers/incremental_search_max_interval_msec`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `allow_reselect` | `false` |
| [bool](class_bool.md) | `allow_rmb_select` | `false` |
| [bool](class_bool.md) | `allow_search` | `true` |
| [bool](class_bool.md) | `auto_height` | `false` |
| [bool](class_bool.md) | `auto_width` | `false` |
| [bool](class_bool.md) | `clip_contents` | `true` |
| [int](class_int.md) | `fixed_column_width` | `0` |
| [Vector2i](class_vector2i.md) | `fixed_icon_size` | `Vector2i(0, 0)` |
| [int](class_int.md) | `focus_mode` | `2` |
| [int](class_int.md) | `icon_mode` | `1` |
| [float](class_float.md) | `icon_scale` | `1.0` |
| [int](class_int.md) | `item_count` | `0` |
| [bool](class_bool.md) | `item_{index}/disabled` | `false` |
| [Texture2D](class_texture2d.md) | `item_{index}/icon` | `—` |
| [bool](class_bool.md) | `item_{index}/selectable` | `true` |
| [String](class_string.md) | `item_{index}/text` | `""` |
| [int](class_int.md) | `max_columns` | `1` |
| [int](class_int.md) | `max_text_lines` | `1` |
| [bool](class_bool.md) | `same_column_width` | `false` |
| [int](class_int.md) | `scroll_hint_mode` | `0` |
| [int](class_int.md) | `select_mode` | `0` |
| [int](class_int.md) | `text_overrun_behavior` | `3` |
| [bool](class_bool.md) | `tile_scroll_hint` | `false` |
| [bool](class_bool.md) | `wraparound_items` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `add_icon_item(icon: Texture2D, selectable: bool = true)` |
| [int](class_int.md) | `add_item(text: String, icon: Texture2D = null, selectable: bool = true)` |
| `void` | `center_on_current(center_verically: bool = true, center_horizontally: bool = true)` |
| `void` | `clear()` |
| `void` | `deselect(idx: int)` |
| `void` | `deselect_all()` |
| `void` | `ensure_current_is_visible()` |
| `void` | `force_update_list_size()` |
| [HScrollBar](class_hscrollbar.md) | `get_h_scroll_bar()` |
| [int](class_int.md) | `get_item_at_position(position: Vector2, exact: bool = false) const` |
| [int](class_int.md) | `get_item_auto_translate_mode(idx: int) const` |
| [Color](class_color.md) | `get_item_custom_bg_color(idx: int) const` |
| [Color](class_color.md) | `get_item_custom_fg_color(idx: int) const` |
| [Texture2D](class_texture2d.md) | `get_item_icon(idx: int) const` |
| [Color](class_color.md) | `get_item_icon_modulate(idx: int) const` |
| [Rect2](class_rect2.md) | `get_item_icon_region(idx: int) const` |
| [String](class_string.md) | `get_item_language(idx: int) const` |
| [Variant](class_variant.md) | `get_item_metadata(idx: int) const` |
| [Rect2](class_rect2.md) | `get_item_rect(idx: int, expand: bool = true) const` |
| [String](class_string.md) | `get_item_text(idx: int) const` |
| [int](class_int.md) | `get_item_text_direction(idx: int) const` |
| [String](class_string.md) | `get_item_tooltip(idx: int) const` |
| [PackedInt32Array](class_packedint32array.md) | `get_selected_items()` |
| [VScrollBar](class_vscrollbar.md) | `get_v_scroll_bar()` |
| [bool](class_bool.md) | `is_anything_selected()` |
| [bool](class_bool.md) | `is_item_disabled(idx: int) const` |
| [bool](class_bool.md) | `is_item_icon_transposed(idx: int) const` |
| [bool](class_bool.md) | `is_item_selectable(idx: int) const` |
| [bool](class_bool.md) | `is_item_tooltip_enabled(idx: int) const` |
| [bool](class_bool.md) | `is_selected(idx: int) const` |
| `void` | `move_item(from_idx: int, to_idx: int)` |
| `void` | `remove_item(idx: int)` |
| `void` | `select(idx: int, single: bool = true)` |
| `void` | `set_item_auto_translate_mode(idx: int, mode: int)` |
| `void` | `set_item_custom_bg_color(idx: int, custom_bg_color: Color)` |
| `void` | `set_item_custom_fg_color(idx: int, custom_fg_color: Color)` |
| `void` | `set_item_disabled(idx: int, disabled: bool)` |
| `void` | `set_item_icon(idx: int, icon: Texture2D)` |
| `void` | `set_item_icon_modulate(idx: int, modulate: Color)` |
| `void` | `set_item_icon_region(idx: int, rect: Rect2)` |
| `void` | `set_item_icon_transposed(idx: int, transposed: bool)` |
| `void` | `set_item_language(idx: int, language: String)` |
| `void` | `set_item_metadata(idx: int, metadata: Variant)` |
| `void` | `set_item_selectable(idx: int, selectable: bool)` |
| `void` | `set_item_text(idx: int, text: String)` |
| `void` | `set_item_text_direction(idx: int, direction: int)` |
| `void` | `set_item_tooltip(idx: int, tooltip: String)` |
| `void` | `set_item_tooltip_enabled(idx: int, enable: bool)` |
| `void` | `sort_items_by_text()` |

## Signals

- **`empty_clicked(at_position: Vector2, mouse_button_index: int)`** — Emitted when any mouse click is issued within the rect of the list but on empty space.
				`at_position` is the click position in this control's local coordinate system.
- **`item_activated(index: int)`** — Emitted when specified list item is activated via double-clicking or by pressing `Enter`.
- **`item_clicked(index: int, at_position: Vector2, mouse_button_index: int)`** — Emitted when specified list item has been clicked with any mouse button.
				`at_position` is the click position in this control's local coordinate system.
- **`item_selected(index: int)`** — Emitted when specified item has been selected. Only applicable in single selection mode.
				`allow_reselect` must be enabled to reselect an item.
- **`multi_selected(index: int, selected: bool)`** — Emitted when a multiple selection is altered on a list allowing multiple selection.

## Enumerations & Constants

- [IconMode] `ICON_MODE_TOP = 0` — Icon is drawn above the text.
- [IconMode] `ICON_MODE_LEFT = 1` — Icon is drawn to the left of the text.
- [SelectMode] `SELECT_SINGLE = 0` — Only allow selecting a single item.
- [SelectMode] `SELECT_MULTI = 1` — Allows selecting multiple items by holding `Ctrl` or `Shift`.
- [SelectMode] `SELECT_TOGGLE = 2` — Allows selecting multiple items by toggling them on and off.
- [ScrollHintMode] `SCROLL_HINT_MODE_DISABLED = 0` — Scroll hints will never be shown.
- [ScrollHintMode] `SCROLL_HINT_MODE_BOTH = 1` — Scroll hints will be shown at the top and bottom.
- [ScrollHintMode] `SCROLL_HINT_MODE_TOP = 2` — Only the top scroll hint will be shown.
- [ScrollHintMode] `SCROLL_HINT_MODE_BOTTOM = 3` — Only the bottom scroll hint will be shown.

## Property Descriptions

### `allow_reselect` (`bool`)

If `true`, the currently selected item can be selected again.

### `allow_rmb_select` (`bool`)

If `true`, right mouse button click can select items.

### `allow_search` (`bool`)

If `true`, allows navigating the [ItemList](class_itemlist.md) with letter keys through incremental search.

### `auto_height` (`bool`)

If `true`, the control will automatically resize the height to fit its content.

### `auto_width` (`bool`)

If `true`, the control will automatically resize the width to fit its content.

### `fixed_column_width` (`int`)

The width all columns will be adjusted to.
			A value of zero disables the adjustment, each item will have a width equal to the width of its content and the columns will have an uneven width.

### `fixed_icon_size` (`Vector2i`)

The size all icons will be adjusted to.
			If either X or Y component is not greater than zero, icon size won't be affected.

### `icon_mode` (`int`)

The icon position, whether above or to the left of the text. See the `IconMode` constants.

### `icon_scale` (`float`)

The scale of icon applied after `fixed_icon_size` and transposing takes effect.

### `item_count` (`int`)

The number of items currently in the list.

### `item_{index}/disabled` (`bool`)

If `true`, the item at `index` is disabled.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `item_{index}/icon` (`Texture2D`)

The icon of the item at `index`.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `item_{index}/selectable` (`bool`)

If `true`, the item at `index` is selectable.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `item_{index}/text` (`String`)

The text of the item at `index`.
			**Note:** `index` is a value in the `0 .. item_count - 1` range.

### `max_columns` (`int`)

Maximum columns the list will have.
			If greater than zero, the content will be split among the specified columns.
			A value of zero means unlimited columns, i.e. all items will be put in the same row.

### `max_text_lines` (`int`)

Maximum lines of text allowed in each item. Space will be reserved even when there is not enough lines of text to display.
			**Note:** This property takes effect only when `icon_mode` is `ICON_MODE_TOP`. To make the text wrap, `fixed_column_width` should be greater than zero.

### `same_column_width` (`bool`)

Whether all columns will have the same width.
			If `true`, the width is equal to the largest column width of all columns.

### `scroll_hint_mode` (`int`)

The way which scroll hints (indicators that show that the content can still be scrolled in a certain direction) will be shown.

### `select_mode` (`int`)

Allows single or multiple item selection. See the `SelectMode` constants.

### `text_overrun_behavior` (`int`)

The clipping behavior when the text exceeds an item's bounding rectangle.

### `tile_scroll_hint` (`bool`)

If `true`, the scroll hint texture will be tiled instead of stretched. See `scroll_hint_mode`.

### `wraparound_items` (`bool`)

If `true`, the control will automatically move items into a new row to fit its content. See also [HFlowContainer](class_hflowcontainer.md) for this behavior.
			If `false`, the control will add a horizontal scrollbar to make all items visible.

## Method Descriptions

### `add_icon_item(icon: Texture2D, selectable: bool = true)`

Adds an item to the item list with no text, only an icon. Returns the index of an added item.

### `add_item(text: String, icon: Texture2D = null, selectable: bool = true)`

Adds an item to the item list with specified text. Returns the index of an added item.
				Specify an `icon`, or use `null` as the `icon` for a list item with no icon.
				If `selectable` is `true`, the list item will be selectable.

### `center_on_current(center_verically: bool = true, center_horizontally: bool = true)`

Ensures the currently selected item (the first selected item if multiple selection is enabled) is visible, adjusting the scroll position as necessary to place the item at the center of the list if possible. See also `ensure_current_is_visible`.
				Fails and prints an error if both arguments are `false`.

### `clear()`

Removes all items from the list.

### `deselect(idx: int)`

Ensures the item associated with the specified index is not selected.

### `deselect_all()`

Ensures there are no items selected.

### `ensure_current_is_visible()`

Ensures the currently selected item (the first selected item if multiple selection is enabled) is visible, adjusting the scroll position as necessary. See also `center_on_current`.

### `force_update_list_size()`

Forces an update to the list size based on its items. This happens automatically whenever size of the items, or other relevant settings like `auto_height`, change. The method can be used to trigger the update ahead of next drawing pass.

### `get_h_scroll_bar()`

Returns the horizontal scrollbar.
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `CanvasItem.visible` property.

### `get_item_at_position(position: Vector2, exact: bool = false) const`

Returns the item index at the given `position`.
				When there is no item at that point, -1 will be returned if `exact` is `true`, and the closest item index will be returned otherwise.
				**Note:** The returned value is unreliable if called right after modifying the [ItemList](class_itemlist.md), before it redraws in the next frame.

### `get_item_auto_translate_mode(idx: int) const`

Returns item's auto translate mode.

### `get_item_custom_bg_color(idx: int) const`

Returns the custom background color of the item specified by `idx` index.

### `get_item_custom_fg_color(idx: int) const`

Returns the custom foreground color of the item specified by `idx` index.

### `get_item_icon(idx: int) const`

Returns the icon associated with the specified index.

### `get_item_icon_modulate(idx: int) const`

Returns a [Color](class_color.md) modulating item's icon at the specified index.

### `get_item_icon_region(idx: int) const`

Returns the region of item's icon used. The whole icon will be used if the region has no area.

### `get_item_language(idx: int) const`

Returns item's text language code.

### `get_item_metadata(idx: int) const`

Returns the metadata value of the specified index.

### `get_item_rect(idx: int, expand: bool = true) const`

Returns the position and size of the item with the specified index, in the coordinate system of the [ItemList](class_itemlist.md) node. If `expand` is `true` the last column expands to fill the rest of the row.
				**Note:** The returned value is unreliable if called right after modifying the [ItemList](class_itemlist.md), before it redraws in the next frame.

### `get_item_text(idx: int) const`

Returns the text associated with the specified index.

### `get_item_text_direction(idx: int) const`

Returns item's text base writing direction.

### `get_item_tooltip(idx: int) const`

Returns the tooltip hint associated with the specified index.

### `get_selected_items()`

Returns an array with the indexes of the selected items.

### `get_v_scroll_bar()`

Returns the vertical scrollbar.
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `CanvasItem.visible` property.

### `is_anything_selected()`

Returns `true` if one or more items are selected.

### `is_item_disabled(idx: int) const`

Returns `true` if the item at the specified index is disabled.

### `is_item_icon_transposed(idx: int) const`

Returns `true` if the item icon will be drawn transposed, i.e. the X and Y axes are swapped.

### `is_item_selectable(idx: int) const`

Returns `true` if the item at the specified index is selectable.

### `is_item_tooltip_enabled(idx: int) const`

Returns `true` if the tooltip is enabled for specified item index.

### `is_selected(idx: int) const`

Returns `true` if the item at the specified index is currently selected.

### `move_item(from_idx: int, to_idx: int)`

Moves item from index `from_idx` to `to_idx`.

### `remove_item(idx: int)`

Removes the item specified by `idx` index from the list.

### `select(idx: int, single: bool = true)`

Selects the item at the specified index.
				**Note:** This method does not trigger the item selection signal.

### `set_item_auto_translate_mode(idx: int, mode: int)`

Sets the auto translate mode of the item associated with the specified index.
				Items use `Node.AUTO_TRANSLATE_MODE_INHERIT` by default, which uses the same auto translate mode as the [ItemList](class_itemlist.md) itself.

### `set_item_custom_bg_color(idx: int, custom_bg_color: Color)`

Sets the background color of the item specified by `idx` index to the specified [Color](class_color.md).

### `set_item_custom_fg_color(idx: int, custom_fg_color: Color)`

Sets the foreground color of the item specified by `idx` index to the specified [Color](class_color.md).

### `set_item_disabled(idx: int, disabled: bool)`

Disables (or enables) the item at the specified index.
				Disabled items cannot be selected and do not trigger activation signals (when double-clicking or pressing `Enter`).

### `set_item_icon(idx: int, icon: Texture2D)`

Sets (or replaces) the icon's [Texture2D](class_texture2d.md) associated with the specified index.

### `set_item_icon_modulate(idx: int, modulate: Color)`

Sets a modulating [Color](class_color.md) of the item associated with the specified index.

### `set_item_icon_region(idx: int, rect: Rect2)`

Sets the region of item's icon used. The whole icon will be used if the region has no area.

### `set_item_icon_transposed(idx: int, transposed: bool)`

Sets whether the item icon will be drawn transposed.

### `set_item_language(idx: int, language: String)`

Sets the language code of the text for the item at the given index to `language`. This is used for line-breaking and text shaping algorithms. If `language` is empty, the current locale is used.

### `set_item_metadata(idx: int, metadata: Variant)`

Sets a value (of any type) to be stored with the item associated with the specified index.

### `set_item_selectable(idx: int, selectable: bool)`

Allows or disallows selection of the item associated with the specified index.

### `set_item_text(idx: int, text: String)`

Sets text of the item associated with the specified index.

### `set_item_text_direction(idx: int, direction: int)`

Sets item's text base writing direction.

### `set_item_tooltip(idx: int, tooltip: String)`

Sets the tooltip hint for the item associated with the specified index.

### `set_item_tooltip_enabled(idx: int, enable: bool)`

Sets whether the tooltip hint is enabled for specified item index.

### `sort_items_by_text()`

Sorts items in the list by their text.

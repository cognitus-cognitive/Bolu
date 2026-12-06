# TabBar

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Control](class_control.md)

**A control that provides a horizontal bar with tabs.**

## Description

A control that provides a horizontal bar with tabs. Similar to [TabContainer](class_tabcontainer.md) but is only in charge of drawing tabs, not interacting with children.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `clip_tabs` | `true` |
| [bool](class_bool.md) | `close_with_middle_mouse` | `true` |
| [int](class_int.md) | `current_tab` | `-1` |
| [bool](class_bool.md) | `deselect_enabled` | `false` |
| [bool](class_bool.md) | `drag_to_rearrange_enabled` | `false` |
| [int](class_int.md) | `focus_mode` | `2` |
| [int](class_int.md) | `max_tab_width` | `0` |
| [bool](class_bool.md) | `scroll_to_selected` | `true` |
| [bool](class_bool.md) | `scrolling_enabled` | `true` |
| [bool](class_bool.md) | `select_with_rmb` | `false` |
| [bool](class_bool.md) | `switch_on_drag_hover` | `true` |
| [int](class_int.md) | `tab_alignment` | `0` |
| [int](class_int.md) | `tab_close_display_policy` | `0` |
| [int](class_int.md) | `tab_count` | `0` |
| [bool](class_bool.md) | `tab_{index}/disabled` | `false` |
| [Texture2D](class_texture2d.md) | `tab_{index}/icon` | `—` |
| [String](class_string.md) | `tab_{index}/title` | `""` |
| [String](class_string.md) | `tab_{index}/tooltip` | `""` |
| [int](class_int.md) | `tabs_rearrange_group` | `-1` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_tab(title: String = "", icon: Texture2D = null)` |
| `void` | `clear_tabs()` |
| `void` | `ensure_tab_visible(idx: int)` |
| [bool](class_bool.md) | `get_offset_buttons_visible() const` |
| [int](class_int.md) | `get_previous_tab() const` |
| [Texture2D](class_texture2d.md) | `get_tab_button_icon(tab_idx: int) const` |
| [Texture2D](class_texture2d.md) | `get_tab_icon(tab_idx: int) const` |
| [int](class_int.md) | `get_tab_icon_max_width(tab_idx: int) const` |
| [int](class_int.md) | `get_tab_idx_at_point(point: Vector2) const` |
| [String](class_string.md) | `get_tab_language(tab_idx: int) const` |
| [Variant](class_variant.md) | `get_tab_metadata(tab_idx: int) const` |
| [int](class_int.md) | `get_tab_offset() const` |
| [Rect2](class_rect2.md) | `get_tab_rect(tab_idx: int) const` |
| [int](class_int.md) | `get_tab_text_direction(tab_idx: int) const` |
| [String](class_string.md) | `get_tab_title(tab_idx: int) const` |
| [String](class_string.md) | `get_tab_tooltip(tab_idx: int) const` |
| [bool](class_bool.md) | `is_tab_disabled(tab_idx: int) const` |
| [bool](class_bool.md) | `is_tab_hidden(tab_idx: int) const` |
| `void` | `move_tab(from: int, to: int)` |
| `void` | `remove_tab(tab_idx: int)` |
| [bool](class_bool.md) | `select_next_available()` |
| [bool](class_bool.md) | `select_previous_available()` |
| `void` | `set_tab_button_icon(tab_idx: int, icon: Texture2D)` |
| `void` | `set_tab_disabled(tab_idx: int, disabled: bool)` |
| `void` | `set_tab_hidden(tab_idx: int, hidden: bool)` |
| `void` | `set_tab_icon(tab_idx: int, icon: Texture2D)` |
| `void` | `set_tab_icon_max_width(tab_idx: int, width: int)` |
| `void` | `set_tab_language(tab_idx: int, language: String)` |
| `void` | `set_tab_metadata(tab_idx: int, metadata: Variant)` |
| `void` | `set_tab_text_direction(tab_idx: int, direction: int)` |
| `void` | `set_tab_title(tab_idx: int, title: String)` |
| `void` | `set_tab_tooltip(tab_idx: int, tooltip: String)` |

## Signals

- **`active_tab_rearranged(idx_to: int)`** — Emitted when the active tab is rearranged via mouse drag. See `drag_to_rearrange_enabled`.
- **`tab_button_pressed(tab: int)`** — Emitted when a tab's right button is pressed. See `set_tab_button_icon`.
- **`tab_changed(tab: int)`** — Emitted when switching to another tab.
- **`tab_clicked(tab: int)`** — Emitted when a tab is clicked, even if it is the current tab.
- **`tab_close_pressed(tab: int)`** — Emitted when a tab's close button is pressed or, if `close_with_middle_mouse` is `true`, when middle-clicking on a tab.
				**Note:** Tabs are not removed automatically; this behavior needs to be coded manually. For example:
				

```gdscript
$TabBar.tab_close_pressed.connect($TabBar.remove_tab)
```

				
```csharp
GetNode<TabBar>("TabBar").TabClosePressed += GetNode<TabBar>("TabBar").RemoveTab;
```
- **`tab_hovered(tab: int)`** — Emitted when a tab is hovered by the mouse.
- **`tab_rmb_clicked(tab: int)`** — Emitted when a tab is right-clicked.
- **`tab_selected(tab: int)`** — Emitted when a tab is selected via click, directional input, or script, even if it is the current tab.

## Enumerations & Constants

- [AlignmentMode] `ALIGNMENT_LEFT = 0` — Aligns tabs to the left.
- [AlignmentMode] `ALIGNMENT_CENTER = 1` — Aligns tabs in the middle.
- [AlignmentMode] `ALIGNMENT_RIGHT = 2` — Aligns tabs to the right.
- [AlignmentMode] `ALIGNMENT_MAX = 3` — Represents the size of the `AlignmentMode` enum.
- [CloseButtonDisplayPolicy] `CLOSE_BUTTON_SHOW_NEVER = 0` — Never show the close buttons.
- [CloseButtonDisplayPolicy] `CLOSE_BUTTON_SHOW_ACTIVE_ONLY = 1` — Only show the close button on the currently active tab.
- [CloseButtonDisplayPolicy] `CLOSE_BUTTON_SHOW_ALWAYS = 2` — Show the close button on all tabs.
- [CloseButtonDisplayPolicy] `CLOSE_BUTTON_MAX = 3` — Represents the size of the `CloseButtonDisplayPolicy` enum.

## Property Descriptions

### `clip_tabs` (`bool`)

If `true`, tabs overflowing this node's width will be hidden, displaying two navigation buttons instead. Otherwise, this node's minimum size is updated so that all tabs are visible.

### `close_with_middle_mouse` (`bool`)

If `true`, middle-clicking on a tab will emit the `tab_close_pressed` signal.

### `current_tab` (`int`)

The index of the current selected tab. A value of `-1` means that no tab is selected and can only be set when `deselect_enabled` is `true` or if all tabs are hidden or disabled.

### `deselect_enabled` (`bool`)

If `true`, all tabs can be deselected so that no tab is selected. Click on the current tab to deselect it.

### `drag_to_rearrange_enabled` (`bool`)

If `true`, tabs can be rearranged with mouse drag.

### `max_tab_width` (`int`)

Sets the maximum width which all tabs should be limited to. Unlimited if set to `0`.

### `scroll_to_selected` (`bool`)

If `true`, the tab offset will be changed to keep the currently selected tab visible.

### `scrolling_enabled` (`bool`)

if `true`, the mouse's scroll wheel can be used to navigate the scroll view.

### `select_with_rmb` (`bool`)

If `true`, enables selecting a tab with the right mouse button.

### `switch_on_drag_hover` (`bool`)

If `true`, hovering over a tab while dragging something will switch to that tab. Does not have effect when hovering another tab to rearrange. The delay for when this happens is dictated by `hover_switch_wait_msec`.

### `tab_alignment` (`int`)

The horizontal alignment of the tabs.

### `tab_close_display_policy` (`int`)

When the close button will appear on the tabs.

### `tab_count` (`int`)

The number of tabs currently in the bar.

### `tab_{index}/disabled` (`bool`)

If `true`, the tab at `index` is disabled.
			**Note:** `index` is a value in the `0 .. tab_count - 1` range.

### `tab_{index}/icon` (`Texture2D`)

If `true`, the tab at `index` is hidden.
			**Note:** `index` is a value in the `0 .. tab_count - 1` range.

### `tab_{index}/title` (`String`)

The title text of the tab at `index`.
			**Note:** `index` is a value in the `0 .. tab_count - 1` range.

### `tab_{index}/tooltip` (`String`)

The tooltip text of the tab at `index`.
			**Note:** `index` is a value in the `0 .. tab_count - 1` range.

### `tabs_rearrange_group` (`int`)

[TabBar](class_tabbar.md)s with the same rearrange group ID will allow dragging the tabs between them. Enable drag with `drag_to_rearrange_enabled`.
			Setting this to `-1` will disable rearranging between [TabBar](class_tabbar.md)s.

## Method Descriptions

### `add_tab(title: String = "", icon: Texture2D = null)`

Adds a new tab.

### `clear_tabs()`

Clears all tabs.

### `ensure_tab_visible(idx: int)`

Moves the scroll view to make the tab visible.

### `get_offset_buttons_visible() const`

Returns `true` if the offset buttons (the ones that appear when there's not enough space for all tabs) are visible.

### `get_previous_tab() const`

Returns the previously active tab index.

### `get_tab_button_icon(tab_idx: int) const`

Returns the icon for the right button of the tab at index `tab_idx` or `null` if the right button has no icon.

### `get_tab_icon(tab_idx: int) const`

Returns the icon for the tab at index `tab_idx` or `null` if the tab has no icon.

### `get_tab_icon_max_width(tab_idx: int) const`

Returns the maximum allowed width of the icon for the tab at index `tab_idx`.

### `get_tab_idx_at_point(point: Vector2) const`

Returns the index of the tab at local coordinates `point`. Returns `-1` if the point is outside the control boundaries or if there's no tab at the queried position.

### `get_tab_language(tab_idx: int) const`

Returns tab title language code.

### `get_tab_metadata(tab_idx: int) const`

Returns the metadata value set to the tab at index `tab_idx` using `set_tab_metadata`. If no metadata was previously set, returns `null` by default.

### `get_tab_offset() const`

Returns the number of hidden tabs offsetted to the left.

### `get_tab_rect(tab_idx: int) const`

Returns tab [Rect2](class_rect2.md) with local position and size.

### `get_tab_text_direction(tab_idx: int) const`

Returns tab title text base writing direction.

### `get_tab_title(tab_idx: int) const`

Returns the title of the tab at index `tab_idx`.

### `get_tab_tooltip(tab_idx: int) const`

Returns the tooltip text of the tab at index `tab_idx`.

### `is_tab_disabled(tab_idx: int) const`

Returns `true` if the tab at index `tab_idx` is disabled.

### `is_tab_hidden(tab_idx: int) const`

Returns `true` if the tab at index `tab_idx` is hidden.

### `move_tab(from: int, to: int)`

Moves a tab from `from` to `to`.

### `remove_tab(tab_idx: int)`

Removes the tab at index `tab_idx`.

### `select_next_available()`

Selects the first available tab with greater index than the currently selected. Returns `true` if tab selection changed.

### `select_previous_available()`

Selects the first available tab with lower index than the currently selected. Returns `true` if tab selection changed.

### `set_tab_button_icon(tab_idx: int, icon: Texture2D)`

Sets an `icon` for the button of the tab at index `tab_idx` (located to the right, before the close button), making it visible and clickable (See `tab_button_pressed`). Giving it a `null` value will hide the button.

### `set_tab_disabled(tab_idx: int, disabled: bool)`

If `disabled` is `true`, disables the tab at index `tab_idx`, making it non-interactable.

### `set_tab_hidden(tab_idx: int, hidden: bool)`

If `hidden` is `true`, hides the tab at index `tab_idx`, making it disappear from the tab area.

### `set_tab_icon(tab_idx: int, icon: Texture2D)`

Sets an `icon` for the tab at index `tab_idx`.

### `set_tab_icon_max_width(tab_idx: int, width: int)`

Sets the maximum allowed width of the icon for the tab at index `tab_idx`. This limit is applied on top of the default size of the icon and on top of `icon_max_width`. The height is adjusted according to the icon's ratio.

### `set_tab_language(tab_idx: int, language: String)`

Sets the language code of the title for the tab at index `tab_idx` to `language`. This is used for line-breaking and text shaping algorithms. If `language` is empty, the current locale is used.

### `set_tab_metadata(tab_idx: int, metadata: Variant)`

Sets the metadata value for the tab at index `tab_idx`, which can be retrieved later using `get_tab_metadata`.

### `set_tab_text_direction(tab_idx: int, direction: int)`

Sets tab title base writing direction.

### `set_tab_title(tab_idx: int, title: String)`

Sets a `title` for the tab at index `tab_idx`.

### `set_tab_tooltip(tab_idx: int, tooltip: String)`

Sets a `tooltip` for tab at index `tab_idx`.
				**Note:** By default, if the `tooltip` is empty and the tab text is truncated (not all characters fit into the tab), the title will be displayed as a tooltip. To hide the tooltip, assign `" "` as the `tooltip` text.

# TextEdit

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Control](class_control.md)

**A multiline text editor.**

## Description

A multiline text editor. It also has limited facilities for editing code, such as syntax highlighting support. For more advanced facilities for editing code, see [CodeEdit](class_codeedit.md).
		While entering text, it is possible to insert special characters using Unicode, OEM or Windows alt codes:
		- To enter Unicode codepoints, hold `Alt` and type the codepoint on the numpad. For example, to enter the character `á` (U+00E1), hold `Alt` and type `+E1` on the numpad (the leading zeroes can be omitted).
		- To enter OEM codepoints, hold `Alt` and type the code on the numpad. For example, to enter the character `á` (OEM 160), hold `Alt` and type `160` on the numpad.
		- To enter Windows codepoints, hold `Alt` and type the code on the numpad. For example, to enter the character `á` (Windows 0225), hold `Alt` and type `0`, `2`, `2`, `5` on the numpad. The leading zero here must **not** be omitted, as this is how Windows codepoints are distinguished from OEM codepoints.
		**Note:** Most viewport, caret, and edit methods contain a `caret_index` argument for `caret_multiple` support. The argument should be one of the following: `-1` for all carets, `0` for the main caret, or greater than `0` for secondary carets in the order they were created.
		**Note:** When holding down `Alt`, the vertical scroll wheel will scroll 5 times as fast as it would normally do. This also works in the Bolu script editor.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `autowrap_mode` | `3` |
| [bool](class_bool.md) | `backspace_deletes_composite_character_enabled` | `false` |
| [bool](class_bool.md) | `caret_blink` | `false` |
| [float](class_float.md) | `caret_blink_interval` | `0.65` |
| [bool](class_bool.md) | `caret_draw_when_editable_disabled` | `false` |
| [bool](class_bool.md) | `caret_mid_grapheme` | `false` |
| [bool](class_bool.md) | `caret_move_on_right_click` | `true` |
| [bool](class_bool.md) | `caret_multiple` | `true` |
| [int](class_int.md) | `caret_type` | `0` |
| [bool](class_bool.md) | `context_menu_enabled` | `true` |
| [String](class_string.md) | `custom_word_separators` | `""` |
| [bool](class_bool.md) | `deselect_on_focus_loss_enabled` | `true` |
| [bool](class_bool.md) | `drag_and_drop_selection_enabled` | `true` |
| [bool](class_bool.md) | `draw_control_chars` | `false` |
| [bool](class_bool.md) | `draw_spaces` | `false` |
| [bool](class_bool.md) | `draw_tabs` | `false` |
| [bool](class_bool.md) | `editable` | `true` |
| [bool](class_bool.md) | `emoji_menu_enabled` | `true` |
| [bool](class_bool.md) | `empty_selection_clipboard_enabled` | `true` |
| [int](class_int.md) | `focus_mode` | `2` |
| [bool](class_bool.md) | `highlight_all_occurrences` | `false` |
| [bool](class_bool.md) | `highlight_current_line` | `false` |
| [bool](class_bool.md) | `indent_wrapped_lines` | `false` |
| [String](class_string.md) | `language` | `""` |
| [bool](class_bool.md) | `middle_mouse_paste_enabled` | `true` |
| [bool](class_bool.md) | `minimap_draw` | `false` |
| [int](class_int.md) | `minimap_width` | `80` |
| [int](class_int.md) | `mouse_default_cursor_shape` | `1` |
| [String](class_string.md) | `placeholder_text` | `""` |
| [bool](class_bool.md) | `scroll_fit_content_height` | `false` |
| [bool](class_bool.md) | `scroll_fit_content_width` | `false` |
| [int](class_int.md) | `scroll_horizontal` | `0` |
| [bool](class_bool.md) | `scroll_past_end_of_file` | `false` |
| [bool](class_bool.md) | `scroll_smooth` | `false` |
| [float](class_float.md) | `scroll_v_scroll_speed` | `80.0` |
| [float](class_float.md) | `scroll_vertical` | `0.0` |
| [bool](class_bool.md) | `selecting_enabled` | `true` |
| [bool](class_bool.md) | `shortcut_keys_enabled` | `true` |
| [int](class_int.md) | `structured_text_bidi_override` | `0` |
| [Array](class_array.md) | `structured_text_bidi_override_options` | `[]` |
| [SyntaxHighlighter](class_syntaxhighlighter.md) | `syntax_highlighter` | `—` |
| [bool](class_bool.md) | `tab_input_mode` | `true` |
| [String](class_string.md) | `text` | `""` |
| [int](class_int.md) | `text_direction` | `0` |
| [bool](class_bool.md) | `use_custom_word_separators` | `false` |
| [bool](class_bool.md) | `use_default_word_separators` | `true` |
| [bool](class_bool.md) | `virtual_keyboard_enabled` | `true` |
| [bool](class_bool.md) | `virtual_keyboard_show_on_focus` | `true` |
| [int](class_int.md) | `wrap_mode` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_backspace(caret_index: int) virtual` |
| `void` | `_copy(caret_index: int) virtual` |
| `void` | `_cut(caret_index: int) virtual` |
| `void` | `_handle_unicode_input(unicode_char: int, caret_index: int) virtual` |
| `void` | `_paste(caret_index: int) virtual` |
| `void` | `_paste_primary_clipboard(caret_index: int) virtual` |
| [int](class_int.md) | `add_caret(line: int, column: int)` |
| `void` | `add_caret_at_carets(below: bool)` |
| `void` | `add_gutter(at: int = -1)` |
| `void` | `add_selection_for_next_occurrence()` |
| `void` | `adjust_carets_after_edit(caret: int, from_line: int, from_col: int, to_line: int, to_col: int)` |
| `void` | `adjust_viewport_to_caret(caret_index: int = 0)` |
| `void` | `apply_ime()` |
| `void` | `backspace(caret_index: int = -1)` |
| `void` | `begin_complex_operation()` |
| `void` | `begin_multicaret_edit()` |
| `void` | `cancel_ime()` |
| `void` | `center_viewport_to_caret(caret_index: int = 0)` |
| `void` | `clear()` |
| `void` | `clear_undo_history()` |
| `void` | `collapse_carets(from_line: int, from_column: int, to_line: int, to_column: int, inclusive: bool = false)` |
| `void` | `copy(caret_index: int = -1)` |
| `void` | `cut(caret_index: int = -1)` |
| `void` | `delete_selection(caret_index: int = -1)` |
| `void` | `deselect(caret_index: int = -1)` |
| `void` | `end_action()` |
| `void` | `end_complex_operation()` |
| `void` | `end_multicaret_edit()` |
| [int](class_int.md) | `get_caret_column(caret_index: int = 0) const` |
| [int](class_int.md) | `get_caret_count() const` |
| [Vector2](class_vector2.md) | `get_caret_draw_pos(caret_index: int = 0) const` |
| [PackedInt32Array](class_packedint32array.md) | `get_caret_index_edit_order()` |
| [int](class_int.md) | `get_caret_line(caret_index: int = 0) const` |
| [int](class_int.md) | `get_caret_wrap_index(caret_index: int = 0) const` |
| [int](class_int.md) | `get_first_non_whitespace_column(line: int) const` |
| [int](class_int.md) | `get_first_visible_line() const` |
| [int](class_int.md) | `get_gutter_count() const` |
| [String](class_string.md) | `get_gutter_name(gutter: int) const` |
| [int](class_int.md) | `get_gutter_type(gutter: int) const` |
| [int](class_int.md) | `get_gutter_width(gutter: int) const` |
| [HScrollBar](class_hscrollbar.md) | `get_h_scroll_bar() const` |
| [int](class_int.md) | `get_indent_level(line: int) const` |
| [int](class_int.md) | `get_last_full_visible_line() const` |
| [int](class_int.md) | `get_last_full_visible_line_wrap_index() const` |
| [int](class_int.md) | `get_last_unhidden_line() const` |
| [String](class_string.md) | `get_line(line: int) const` |
| [Color](class_color.md) | `get_line_background_color(line: int) const` |
| [Vector2i](class_vector2i.md) | `get_line_column_at_pos(position: Vector2i, clamp_line: bool = true, clamp_column: bool = true) const` |
| [int](class_int.md) | `get_line_count() const` |
| [Texture2D](class_texture2d.md) | `get_line_gutter_icon(line: int, gutter: int) const` |
| [Color](class_color.md) | `get_line_gutter_item_color(line: int, gutter: int) const` |
| [Variant](class_variant.md) | `get_line_gutter_metadata(line: int, gutter: int) const` |
| [String](class_string.md) | `get_line_gutter_text(line: int, gutter: int) const` |
| [int](class_int.md) | `get_line_height() const` |
| `Vector2i[]` | `get_line_ranges_from_carets(only_selections: bool = false, merge_adjacent: bool = true) const` |
| [int](class_int.md) | `get_line_width(line: int, wrap_index: int = -1) const` |
| [String](class_string.md) | `get_line_with_ime(line: int) const` |
| [int](class_int.md) | `get_line_wrap_count(line: int) const` |
| [int](class_int.md) | `get_line_wrap_index_at_column(line: int, column: int) const` |
| [PackedStringArray](class_packedstringarray.md) | `get_line_wrapped_text(line: int) const` |
| [Vector2](class_vector2.md) | `get_local_mouse_pos() const` |
| [PopupMenu](class_popupmenu.md) | `get_menu() const` |
| [int](class_int.md) | `get_minimap_line_at_pos(position: Vector2i) const` |
| [int](class_int.md) | `get_minimap_visible_lines() const` |
| [int](class_int.md) | `get_next_composite_character_column(line: int, column: int) const` |
| [Vector2i](class_vector2i.md) | `get_next_visible_line_index_offset_from(line: int, wrap_index: int, visible_amount: int) const` |
| [int](class_int.md) | `get_next_visible_line_offset_from(line: int, visible_amount: int) const` |
| [Vector2i](class_vector2i.md) | `get_pos_at_line_column(line: int, column: int) const` |
| [int](class_int.md) | `get_previous_composite_character_column(line: int, column: int) const` |
| [Rect2i](class_rect2i.md) | `get_rect_at_line_column(line: int, column: int) const` |
| [int](class_int.md) | `get_saved_version() const` |
| [float](class_float.md) | `get_scroll_pos_for_line(line: int, wrap_index: int = 0) const` |
| [String](class_string.md) | `get_selected_text(caret_index: int = -1)` |
| [int](class_int.md) | `get_selection_at_line_column(line: int, column: int, include_edges: bool = true, only_selections: bool = true) const` |
| [int](class_int.md) | `get_selection_column(caret_index: int = 0) const` |
| [int](class_int.md) | `get_selection_from_column(caret_index: int = 0) const` |
| [int](class_int.md) | `get_selection_from_line(caret_index: int = 0) const` |
| [int](class_int.md) | `get_selection_line(caret_index: int = 0) const` |
| [int](class_int.md) | `get_selection_mode() const` |
| [int](class_int.md) | `get_selection_origin_column(caret_index: int = 0) const` |
| [int](class_int.md) | `get_selection_origin_line(caret_index: int = 0) const` |
| [int](class_int.md) | `get_selection_to_column(caret_index: int = 0) const` |
| [int](class_int.md) | `get_selection_to_line(caret_index: int = 0) const` |
| [PackedInt32Array](class_packedint32array.md) | `get_sorted_carets(include_ignored_carets: bool = false) const` |
| [int](class_int.md) | `get_tab_size() const` |
| [int](class_int.md) | `get_total_gutter_width() const` |
| [int](class_int.md) | `get_total_visible_line_count() const` |
| [VScrollBar](class_vscrollbar.md) | `get_v_scroll_bar() const` |
| [int](class_int.md) | `get_version() const` |
| [int](class_int.md) | `get_visible_line_count() const` |
| [int](class_int.md) | `get_visible_line_count_in_range(from_line: int, to_line: int) const` |
| [String](class_string.md) | `get_word_at_pos(position: Vector2) const` |
| [String](class_string.md) | `get_word_under_caret(caret_index: int = -1) const` |
| [bool](class_bool.md) | `has_ime_text() const` |
| [bool](class_bool.md) | `has_redo() const` |
| [bool](class_bool.md) | `has_selection(caret_index: int = -1) const` |
| [bool](class_bool.md) | `has_undo() const` |
| `void` | `insert_line_at(line: int, text: String)` |
| `void` | `insert_text(text: String, line: int, column: int, before_selection_begin: bool = true, before_selection_end: bool = false)` |
| `void` | `insert_text_at_caret(text: String, caret_index: int = -1)` |
| [bool](class_bool.md) | `is_caret_after_selection_origin(caret_index: int = 0) const` |
| [bool](class_bool.md) | `is_caret_visible(caret_index: int = 0) const` |
| [bool](class_bool.md) | `is_dragging_cursor() const` |
| [bool](class_bool.md) | `is_gutter_clickable(gutter: int) const` |
| [bool](class_bool.md) | `is_gutter_drawn(gutter: int) const` |
| [bool](class_bool.md) | `is_gutter_overwritable(gutter: int) const` |
| [bool](class_bool.md) | `is_in_mulitcaret_edit() const` |
| [bool](class_bool.md) | `is_line_gutter_clickable(line: int, gutter: int) const` |
| [bool](class_bool.md) | `is_line_in_viewport(line: int) const` |
| [bool](class_bool.md) | `is_line_wrapped(line: int) const` |
| [bool](class_bool.md) | `is_menu_visible() const` |
| [bool](class_bool.md) | `is_mouse_over_selection(edges: bool, caret_index: int = -1) const` |
| [bool](class_bool.md) | `is_overtype_mode_enabled() const` |
| `void` | `menu_option(option: int)` |
| `void` | `merge_gutters(from_line: int, to_line: int)` |
| `void` | `merge_overlapping_carets()` |
| [bool](class_bool.md) | `multicaret_edit_ignore_caret(caret_index: int) const` |
| `void` | `paste(caret_index: int = -1)` |
| `void` | `paste_primary_clipboard(caret_index: int = -1)` |
| `void` | `redo()` |
| `void` | `remove_caret(caret: int)` |
| `void` | `remove_gutter(gutter: int)` |
| `void` | `remove_line_at(line: int, move_carets_down: bool = true)` |
| `void` | `remove_secondary_carets()` |
| `void` | `remove_text(from_line: int, from_column: int, to_line: int, to_column: int)` |
| [Vector2i](class_vector2i.md) | `search(text: String, flags: int, from_line: int, from_column: int) const` |
| `void` | `select(origin_line: int, origin_column: int, caret_line: int, caret_column: int, caret_index: int = 0)` |
| `void` | `select_all()` |
| `void` | `select_word_under_caret(caret_index: int = -1)` |
| `void` | `set_caret_column(column: int, adjust_viewport: bool = true, caret_index: int = 0)` |
| `void` | `set_caret_line(line: int, adjust_viewport: bool = true, can_be_hidden: bool = true, wrap_index: int = 0, caret_index: int = 0)` |
| `void` | `set_gutter_clickable(gutter: int, clickable: bool)` |
| `void` | `set_gutter_custom_draw(column: int, draw_callback: Callable)` |
| `void` | `set_gutter_draw(gutter: int, draw: bool)` |
| `void` | `set_gutter_name(gutter: int, name: String)` |
| `void` | `set_gutter_overwritable(gutter: int, overwritable: bool)` |
| `void` | `set_gutter_type(gutter: int, type: int)` |
| `void` | `set_gutter_width(gutter: int, width: int)` |
| `void` | `set_line(line: int, new_text: String)` |
| `void` | `set_line_as_center_visible(line: int, wrap_index: int = 0)` |
| `void` | `set_line_as_first_visible(line: int, wrap_index: int = 0)` |
| `void` | `set_line_as_last_visible(line: int, wrap_index: int = 0)` |
| `void` | `set_line_background_color(line: int, color: Color)` |
| `void` | `set_line_gutter_clickable(line: int, gutter: int, clickable: bool)` |
| `void` | `set_line_gutter_icon(line: int, gutter: int, icon: Texture2D)` |
| `void` | `set_line_gutter_item_color(line: int, gutter: int, color: Color)` |
| `void` | `set_line_gutter_metadata(line: int, gutter: int, metadata: Variant)` |
| `void` | `set_line_gutter_text(line: int, gutter: int, text: String)` |
| `void` | `set_overtype_mode_enabled(enabled: bool)` |
| `void` | `set_search_flags(flags: int)` |
| `void` | `set_search_text(search_text: String)` |
| `void` | `set_selection_mode(mode: int)` |
| `void` | `set_selection_origin_column(column: int, caret_index: int = 0)` |
| `void` | `set_selection_origin_line(line: int, can_be_hidden: bool = true, wrap_index: int = -1, caret_index: int = 0)` |
| `void` | `set_tab_size(size: int)` |
| `void` | `set_tooltip_request_func(callback: Callable)` |
| `void` | `skip_selection_for_next_occurrence()` |
| `void` | `start_action(action: int)` |
| `void` | `swap_lines(from_line: int, to_line: int)` |
| `void` | `tag_saved_version()` |
| `void` | `undo()` |

## Signals

- **`caret_changed()`** — Emitted when any caret changes position.
- **`gutter_added()`** — Emitted when a gutter is added.
- **`gutter_clicked(line: int, gutter: int)`** — Emitted when a gutter is clicked.
- **`gutter_removed()`** — Emitted when a gutter is removed.
- **`lines_edited_from(from_line: int, to_line: int)`** — Emitted immediately when the text changes.
				When text is added `from_line` will be less than `to_line`. On a remove `to_line` will be less than `from_line`.
- **`text_changed()`** — Emitted when the text changes.
- **`text_set()`** — Emitted when `clear` is called or `text` is set.

## Enumerations & Constants

- [MenuItems] `MENU_CUT = 0` — Cuts (copies and clears) the selected text.
- [MenuItems] `MENU_COPY = 1` — Copies the selected text.
- [MenuItems] `MENU_PASTE = 2` — Pastes the clipboard text over the selected text (or at the cursor's position).
- [MenuItems] `MENU_CLEAR = 3` — Erases the whole [TextEdit](class_textedit.md) text.
- [MenuItems] `MENU_SELECT_ALL = 4` — Selects the whole [TextEdit](class_textedit.md) text.
- [MenuItems] `MENU_UNDO = 5` — Undoes the previous action.
- [MenuItems] `MENU_REDO = 6` — Redoes the previous action.
- [MenuItems] `MENU_SUBMENU_TEXT_DIR = 7` — ID of "Text Writing Direction" submenu.
- [MenuItems] `MENU_DIR_INHERITED = 8` — Sets text direction to inherited.
- [MenuItems] `MENU_DIR_AUTO = 9` — Sets text direction to automatic.
- [MenuItems] `MENU_DIR_LTR = 10` — Sets text direction to left-to-right.
- [MenuItems] `MENU_DIR_RTL = 11` — Sets text direction to right-to-left.
- [MenuItems] `MENU_DISPLAY_UCC = 12` — Toggles control character display.
- [MenuItems] `MENU_SUBMENU_INSERT_UCC = 13` — ID of "Insert Control Character" submenu.
- [MenuItems] `MENU_INSERT_LRM = 14` — Inserts left-to-right mark (LRM) character.
- [MenuItems] `MENU_INSERT_RLM = 15` — Inserts right-to-left mark (RLM) character.
- [MenuItems] `MENU_INSERT_LRE = 16` — Inserts start of left-to-right embedding (LRE) character.
- [MenuItems] `MENU_INSERT_RLE = 17` — Inserts start of right-to-left embedding (RLE) character.
- [MenuItems] `MENU_INSERT_LRO = 18` — Inserts start of left-to-right override (LRO) character.
- [MenuItems] `MENU_INSERT_RLO = 19` — Inserts start of right-to-left override (RLO) character.
- [MenuItems] `MENU_INSERT_PDF = 20` — Inserts pop direction formatting (PDF) character.
- [MenuItems] `MENU_INSERT_ALM = 21` — Inserts Arabic letter mark (ALM) character.
- [MenuItems] `MENU_INSERT_LRI = 22` — Inserts left-to-right isolate (LRI) character.
- [MenuItems] `MENU_INSERT_RLI = 23` — Inserts right-to-left isolate (RLI) character.
- [MenuItems] `MENU_INSERT_FSI = 24` — Inserts first strong isolate (FSI) character.
- [MenuItems] `MENU_INSERT_PDI = 25` — Inserts pop direction isolate (PDI) character.
- [MenuItems] `MENU_INSERT_ZWJ = 26` — Inserts zero width joiner (ZWJ) character.
- [MenuItems] `MENU_INSERT_ZWNJ = 27` — Inserts zero width non-joiner (ZWNJ) character.
- [MenuItems] `MENU_INSERT_WJ = 28` — Inserts word joiner (WJ) character.
- [MenuItems] `MENU_INSERT_SHY = 29` — Inserts soft hyphen (SHY) character.
- [MenuItems] `MENU_EMOJI_AND_SYMBOL = 30` — Opens system emoji and symbol picker.
- [MenuItems] `MENU_MAX = 31` — Represents the size of the `MenuItems` enum.
- [EditAction] `ACTION_NONE = 0` — No current action.
- [EditAction] `ACTION_TYPING = 1` — A typing action.
- [EditAction] `ACTION_BACKSPACE = 2` — A backwards delete action.
- [EditAction] `ACTION_DELETE = 3` — A forward delete action.
- [SearchFlags] `SEARCH_MATCH_CASE = 1` — Match case when searching.
- [SearchFlags] `SEARCH_WHOLE_WORDS = 2` — Match whole words when searching.
- [SearchFlags] `SEARCH_BACKWARDS = 4` — Search from end to beginning.
- [CaretType] `CARET_TYPE_LINE = 0` — Vertical line caret.
- [CaretType] `CARET_TYPE_BLOCK = 1` — Block caret.
- [SelectionMode] `SELECTION_MODE_NONE = 0` — Not selecting.
- [SelectionMode] `SELECTION_MODE_SHIFT = 1` — Select as if `shift` is pressed.
- [SelectionMode] `SELECTION_MODE_POINTER = 2` — Select single characters as if the user single clicked.
- [SelectionMode] `SELECTION_MODE_WORD = 3` — Select whole words as if the user double clicked.
- [SelectionMode] `SELECTION_MODE_LINE = 4` — Select whole lines as if the user triple clicked.
- [LineWrappingMode] `LINE_WRAPPING_NONE = 0` — Line wrapping is disabled.
- [LineWrappingMode] `LINE_WRAPPING_BOUNDARY = 1` — Line wrapping occurs at the control boundary, beyond what would normally be visible.
- [GutterType] `GUTTER_TYPE_STRING = 0` — When a gutter is set to string using `set_gutter_type`, it is used to contain text set via the `set_line_gutter_text` method.
- [GutterType] `GUTTER_TYPE_ICON = 1` — When a gutter is set to icon using `set_gutter_type`, it is used to contain an icon set via the `set_line_gutter_icon` method.
- [GutterType] `GUTTER_TYPE_CUSTOM = 2` — When a gutter is set to custom using `set_gutter_type`, it is used to contain custom visuals controlled by a callback method set via the `set_gutter_custom_draw` method.

## Property Descriptions

### `autowrap_mode` (`int`)

If `wrap_mode` is set to `LINE_WRAPPING_BOUNDARY`, sets text wrapping mode.

### `backspace_deletes_composite_character_enabled` (`bool`)

If `true` and `caret_mid_grapheme` is `false`, backspace deletes an entire composite character such as ❤️‍🩹, instead of deleting part of the composite character.

### `caret_blink` (`bool`)

If `true`, makes the caret blink.

### `caret_blink_interval` (`float`)

The interval at which the caret blinks (in seconds).

### `caret_draw_when_editable_disabled` (`bool`)

If `true`, caret will be visible when `editable` is disabled.

### `caret_mid_grapheme` (`bool`)

Allow moving caret, selecting and removing the individual composite character components.
			**Note:** `Backspace` is always removing individual composite character components.

### `caret_move_on_right_click` (`bool`)

If `true`, a right-click moves the caret at the mouse position before displaying the context menu.
			If `false`, the context menu ignores mouse location.

### `caret_multiple` (`bool`)

If `true`, multiple carets are allowed. Left-clicking with `Alt` adds a new caret. See `add_caret` and `get_caret_count`.

### `caret_type` (`int`)

Set the type of caret to draw.

### `context_menu_enabled` (`bool`)

If `true`, a right-click displays the context menu.

### `custom_word_separators` (`String`)

The characters to consider as word delimiters if `use_custom_word_separators` is `true`. The characters should be defined without separation, for example `#_!`.

### `deselect_on_focus_loss_enabled` (`bool`)

If `true`, the selected text will be deselected when focus is lost.

### `drag_and_drop_selection_enabled` (`bool`)

If `true`, allow drag and drop of selected text. Text can still be dropped from other sources.

### `draw_control_chars` (`bool`)

If `true`, control characters are displayed.

### `draw_spaces` (`bool`)

If `true`, the "space" character will have a visible representation.

### `draw_tabs` (`bool`)

If `true`, the "tab" character will have a visible representation.

### `editable` (`bool`)

If `false`, existing text cannot be modified and new text cannot be added.

### `emoji_menu_enabled` (`bool`)

If `true`, "Emoji and Symbols" menu is enabled.

### `empty_selection_clipboard_enabled` (`bool`)

If `true`, copying or cutting without a selection is performed on all lines with a caret. Otherwise, copy and cut require a selection.

### `highlight_all_occurrences` (`bool`)

If `true`, all occurrences of the selected text will be highlighted.

### `highlight_current_line` (`bool`)

If `true`, the line containing the cursor is highlighted.

### `indent_wrapped_lines` (`bool`)

If `true`, all wrapped lines are indented to the same amount as the unwrapped line.

### `language` (`String`)

Language code used for line-breaking and text shaping algorithms. If left empty, the current locale is used instead.

### `middle_mouse_paste_enabled` (`bool`)

If `false`, using middle mouse button to paste clipboard will be disabled.
			**Note:** This method is only implemented on Linux.

### `minimap_draw` (`bool`)

If `true`, a minimap is shown, providing an outline of your source code. The minimap uses a fixed-width text size.

### `minimap_width` (`int`)

The width, in pixels, of the minimap.

### `placeholder_text` (`String`)

Text shown when the [TextEdit](class_textedit.md) is empty. It is **not** the [TextEdit](class_textedit.md)'s default value (see `text`).

### `scroll_fit_content_height` (`bool`)

If `true`, [TextEdit](class_textedit.md) fits its minimum height to the number of visible lines instead of scrolling vertically. If a maximum height is set (for example via `Control.custom_maximum_size`) and content exceeds it, a vertical scrollbar is shown.

### `scroll_fit_content_width` (`bool`)

If `true`, [TextEdit](class_textedit.md) fits its minimum width to the widest line instead of scrolling horizontally. If a maximum width is set (for example via `Control.custom_maximum_size`) and content exceeds it, a horizontal scrollbar is shown.

### `scroll_horizontal` (`int`)

If there is a horizontal scrollbar, this determines the current horizontal scroll value in pixels.

### `scroll_past_end_of_file` (`bool`)

Allow scrolling past the last line into "virtual" space.

### `scroll_smooth` (`bool`)

Scroll smoothly over the text rather than jumping to the next location.

### `scroll_v_scroll_speed` (`float`)

Sets the scroll speed with the minimap or when `scroll_smooth` is enabled.

### `scroll_vertical` (`float`)

If there is a vertical scrollbar, this determines the current vertical scroll value in line numbers, starting at 0 for the top line.

### `selecting_enabled` (`bool`)

If `true`, text can be selected.
			If `false`, text can not be selected by the user or by the `select` or `select_all` methods.

### `shortcut_keys_enabled` (`bool`)

If `true`, shortcut keys for context menu items are enabled, even if the context menu is disabled.

### `structured_text_bidi_override` (`int`)

Set BiDi algorithm override for the structured text.

### `structured_text_bidi_override_options` (`Array`)

Set additional options for BiDi override.

### `syntax_highlighter` (`SyntaxHighlighter`)

The syntax highlighter to use.
			**Note:** A [SyntaxHighlighter](class_syntaxhighlighter.md) instance should not be used across multiple [TextEdit](class_textedit.md) nodes.

### `tab_input_mode` (`bool`)

If `true`, `ProjectSettings.input/ui_text_indent` input `Tab` character, otherwise it moves keyboard focus to the next [Control](class_control.md) in the scene.

### `text` (`String`)

String value of the [TextEdit](class_textedit.md).

### `text_direction` (`int`)

Base text writing direction.

### `use_custom_word_separators` (`bool`)

If `false`, using `Ctrl + Left` or `Ctrl + Right` (`Cmd + Left` or `Cmd + Right` on macOS) bindings will use the behavior of `use_default_word_separators`. If `true`, it will also stop the caret if a character within `custom_word_separators` is detected. Useful for subword moving. This behavior also will be applied to the behavior of text selection.

### `use_default_word_separators` (`bool`)

If `false`, using `Ctrl + Left` or `Ctrl + Right` (`Cmd + Left` or `Cmd + Right` on macOS) bindings will stop moving caret only if a space or punctuation is detected. If `true`, it will also stop the caret if a character is part of `!"#$%&'()*+,-./:;<=>?@[\]^`{|}~`, the Unicode General Punctuation table, or the Unicode CJK Punctuation table. Useful for subword moving. This behavior also will be applied to the behavior of text selection.

### `virtual_keyboard_enabled` (`bool`)

If `true`, the native virtual keyboard is enabled on platforms that support it.

### `virtual_keyboard_show_on_focus` (`bool`)

If `true`, the native virtual keyboard is shown on focus events on platforms that support it.

### `wrap_mode` (`int`)

Sets the line wrapping mode to use.

## Method Descriptions

### `_backspace(caret_index: int) virtual`

Override this method to define what happens when the user presses the backspace key.

### `_copy(caret_index: int) virtual`

Override this method to define what happens when the user performs a copy operation.

### `_cut(caret_index: int) virtual`

Override this method to define what happens when the user performs a cut operation.

### `_handle_unicode_input(unicode_char: int, caret_index: int) virtual`

Override this method to define what happens when the user types in the provided key `unicode_char`.

### `_paste(caret_index: int) virtual`

Override this method to define what happens when the user performs a paste operation.

### `_paste_primary_clipboard(caret_index: int) virtual`

Override this method to define what happens when the user performs a paste operation with middle mouse button.
				**Note:** This method is only implemented on Linux.

### `add_caret(line: int, column: int)`

Adds a new caret at the given location. Returns the index of the new caret, or `-1` if the location is invalid.

### `add_caret_at_carets(below: bool)`

Adds an additional caret above or below every caret. If `below` is `true` the new caret will be added below and above otherwise.

### `add_gutter(at: int = -1)`

Register a new gutter to this [TextEdit](class_textedit.md). Use `at` to have a specific gutter order. A value of `-1` appends the gutter to the right.

### `add_selection_for_next_occurrence()`

Adds a selection and a caret for the next occurrence of the current selection. If there is no active selection, selects word under caret.

### `adjust_carets_after_edit(caret: int, from_line: int, from_col: int, to_line: int, to_col: int)`

This method does nothing.

### `adjust_viewport_to_caret(caret_index: int = 0)`

Adjust the viewport so the caret is visible.

### `apply_ime()`

Applies text from the [Input Method Editor](https://en.wikipedia.org/wiki/Input_method) (IME) to each caret and closes the IME if it is open.

### `backspace(caret_index: int = -1)`

Called when the user presses the backspace key. Can be overridden with `_backspace`.

### `begin_complex_operation()`

Starts a multipart edit. All edits will be treated as one action until `end_complex_operation` is called.

### `begin_multicaret_edit()`

Starts an edit for multiple carets. The edit must be ended with `end_multicaret_edit`. Multicaret edits can be used to edit text at multiple carets and delay merging the carets until the end, so the caret indexes aren't affected immediately. `begin_multicaret_edit` and `end_multicaret_edit` can be nested, and the merge will happen at the last `end_multicaret_edit`.
				
begin_complex_operation()
				begin_multicaret_edit()
				for i in range(get_caret_count()):
					if multicaret_edit_ignore_caret(i):
						continue
					# Logic here.
				end_multicaret_edit()
				end_complex_operation()

### `cancel_ime()`

Closes the [Input Method Editor](https://en.wikipedia.org/wiki/Input_method) (IME) if it is open. Any text in the IME will be lost.

### `center_viewport_to_caret(caret_index: int = 0)`

Centers the viewport on the line the editing caret is at. This also resets the `scroll_horizontal` value to `0`.

### `clear()`

Performs a full reset of [TextEdit](class_textedit.md), including undo history.

### `clear_undo_history()`

Clears the undo history.

### `collapse_carets(from_line: int, from_column: int, to_line: int, to_column: int, inclusive: bool = false)`

Collapse all carets in the given range to the `from_line` and `from_column` position.
				`inclusive` applies to both ends.
				If `is_in_mulitcaret_edit` is `true`, carets that are collapsed will be `true` for `multicaret_edit_ignore_caret`.
				`merge_overlapping_carets` will be called if any carets were collapsed.

### `copy(caret_index: int = -1)`

Copies the current text selection. Can be overridden with `_copy`.

### `cut(caret_index: int = -1)`

Cut's the current selection. Can be overridden with `_cut`.

### `delete_selection(caret_index: int = -1)`

Deletes the selected text.

### `deselect(caret_index: int = -1)`

Deselects the current selection.

### `end_action()`

Marks the end of steps in the current action started with `start_action`.

### `end_complex_operation()`

Ends a multipart edit, started with `begin_complex_operation`. If called outside a complex operation, the current operation is pushed onto the undo/redo stack.

### `end_multicaret_edit()`

Ends an edit for multiple carets, that was started with `begin_multicaret_edit`. If this was the last `end_multicaret_edit` and `merge_overlapping_carets` was called, carets will be merged.

### `get_caret_column(caret_index: int = 0) const`

Returns the column the editing caret is at.

### `get_caret_count() const`

Returns the number of carets in this [TextEdit](class_textedit.md).

### `get_caret_draw_pos(caret_index: int = 0) const`

Returns the caret pixel draw position.

### `get_caret_index_edit_order()`

Returns a list of caret indexes in their edit order, this done from bottom to top. Edit order refers to the way actions such as `insert_text_at_caret` are applied.

### `get_caret_line(caret_index: int = 0) const`

Returns the line the editing caret is on.

### `get_caret_wrap_index(caret_index: int = 0) const`

Returns the wrap index the editing caret is on.

### `get_first_non_whitespace_column(line: int) const`

Returns the first column containing a non-whitespace character on the given line. If there is only whitespace, returns the number of characters.

### `get_first_visible_line() const`

Returns the first visible line.

### `get_gutter_count() const`

Returns the number of gutters registered.

### `get_gutter_name(gutter: int) const`

Returns the name of the gutter at the given index.

### `get_gutter_type(gutter: int) const`

Returns the type of the gutter at the given index. Gutters can contain icons, text, or custom visuals.

### `get_gutter_width(gutter: int) const`

Returns the width of the gutter at the given index.

### `get_h_scroll_bar() const`

Returns the [HScrollBar](class_hscrollbar.md) used by [TextEdit](class_textedit.md).

### `get_indent_level(line: int) const`

Returns the indent level of the given line. This is the number of spaces and tabs at the beginning of the line, with the tabs taking the tab size into account (see `get_tab_size`).

### `get_last_full_visible_line() const`

Returns the last visible line. Use `get_last_full_visible_line_wrap_index` for the wrap index.

### `get_last_full_visible_line_wrap_index() const`

Returns the last visible wrap index of the last visible line.

### `get_last_unhidden_line() const`

Returns the last unhidden line in the entire [TextEdit](class_textedit.md).

### `get_line(line: int) const`

Returns the text of a specific line.

### `get_line_background_color(line: int) const`

Returns the custom background color of the given line. If no color is set, returns `Color(0, 0, 0, 0)`.

### `get_line_column_at_pos(position: Vector2i, clamp_line: bool = true, clamp_column: bool = true) const`

Returns the line and column at the given position. In the returned vector, `x` is the column and `y` is the line.
				If `clamp_line` is `false` and `position` is below the last line, `Vector2i(-1, -1)` is returned.
				If `clamp_column` is `false` and `position` is outside the column range of the line, `Vector2i(-1, -1)` is returned.

### `get_line_count() const`

Returns the number of lines in the text.

### `get_line_gutter_icon(line: int, gutter: int) const`

Returns the icon currently in `gutter` at `line`. This only works when the gutter type is `GUTTER_TYPE_ICON` (see `set_gutter_type`).

### `get_line_gutter_item_color(line: int, gutter: int) const`

Returns the color currently in `gutter` at `line`.

### `get_line_gutter_metadata(line: int, gutter: int) const`

Returns the metadata currently in `gutter` at `line`.

### `get_line_gutter_text(line: int, gutter: int) const`

Returns the text currently in `gutter` at `line`. This only works when the gutter type is `GUTTER_TYPE_STRING` (see `set_gutter_type`).

### `get_line_height() const`

Returns the maximum value of the line height among all lines.
				**Note:** The return value is influenced by `line_spacing` and `font_size`. And it will not be less than `1`.

### `get_line_ranges_from_carets(only_selections: bool = false, merge_adjacent: bool = true) const`

Returns an [Array](class_array.md) of line ranges where `x` is the first line and `y` is the last line. All lines within these ranges will have a caret on them or be part of a selection. Each line will only be part of one line range, even if it has multiple carets on it.
				If a selection's end column (`get_selection_to_column`) is at column `0`, that line will not be included. If a selection begins on the line after another selection ends and `merge_adjacent` is `true`, or they begin and end on the same line, one line range will include both selections.

### `get_line_width(line: int, wrap_index: int = -1) const`

Returns the width in pixels of the `wrap_index` on `line`.

### `get_line_with_ime(line: int) const`

Returns line text as it is currently displayed, including IME composition string.

### `get_line_wrap_count(line: int) const`

Returns the number of times the given line is wrapped.

### `get_line_wrap_index_at_column(line: int, column: int) const`

Returns the wrap index of the given column on the given line. This ranges from `0` to `get_line_wrap_count`.

### `get_line_wrapped_text(line: int) const`

Returns an array of [String](class_string.md)s representing each wrapped index.

### `get_local_mouse_pos() const`

Returns the local mouse position adjusted for the text direction.

### `get_menu() const`

Returns the [PopupMenu](class_popupmenu.md) of this [TextEdit](class_textedit.md). By default, this menu is displayed when right-clicking on the [TextEdit](class_textedit.md).
				You can add custom menu items or remove standard ones. Make sure your IDs don't conflict with the standard ones (see `MenuItems`). For example:
				

```gdscript
func _ready():
					var menu = get_menu()
					# Remove all items after "Redo".
					menu.item_count = menu.get_item_index(MENU_REDO) + 1
					# Add custom items.
					menu.add_separator()
					menu.add_item("Insert Date", MENU_MAX + 1)
					# Connect callback.
					menu.id_pressed.connect(_on_item_pressed)

				func _on_item_pressed(id):
					if id == MENU_MAX + 1:
						insert_text_at_caret(Time.get_date_string_from_system())
```

				
```csharp
public override void _Ready()
				{
					var menu = GetMenu();
					// Remove all items after "Redo".
					menu.ItemCount = menu.GetItemIndex(TextEdit.MenuItems.Redo) + 1;
					// Add custom items.
					menu.AddSeparator();
					menu.AddItem("Insert Date", TextEdit.MenuItems.Max + 1);
					// Add event handler.
					menu.IdPressed += OnItemPressed;
				}

				public void OnItemPressed(int id)
				{
					if (id == TextEdit.MenuItems.Max + 1)
					{
						InsertTextAtCaret(Time.GetDateStringFromSystem());
					}
				}
```

				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `Window.visible` property.

### `get_minimap_line_at_pos(position: Vector2i) const`

Returns the equivalent minimap line at `position`.

### `get_minimap_visible_lines() const`

Returns the number of lines that may be drawn on the minimap.

### `get_next_composite_character_column(line: int, column: int) const`

Returns the correct column at the end of a composite character like ❤️‍🩹 (mending heart; Unicode: `U+2764 U+FE0F U+200D U+1FA79`) which is comprised of more than one Unicode code point, if the caret is at the start of the composite character. Also returns the correct column with the caret at mid grapheme and for non-composite characters.
				**Note:** To check at caret location use `get_next_composite_character_column(get_caret_line(), get_caret_column())`

### `get_next_visible_line_index_offset_from(line: int, wrap_index: int, visible_amount: int) const`

Similar to `get_next_visible_line_offset_from`, but takes into account the line wrap indexes. In the returned vector, `x` is the line, `y` is the wrap index.

### `get_next_visible_line_offset_from(line: int, visible_amount: int) const`

Returns the count to the next visible line from `line` to `line + visible_amount`. Can also count backwards. For example if a [TextEdit](class_textedit.md) has 5 lines with lines 2 and 3 hidden, calling this with `line = 1, visible_amount = 1` would return 3.

### `get_pos_at_line_column(line: int, column: int) const`

Returns the local position for the given `line` and `column`. If `x` or `y` of the returned vector equal `-1`, the position is outside of the viewable area of the control.
				**Note:** The Y position corresponds to the bottom side of the line. Use `get_rect_at_line_column` to get the top side position.

### `get_previous_composite_character_column(line: int, column: int) const`

Returns the correct column at the start of a composite character like ❤️‍🩹 (mending heart; Unicode: `U+2764 U+FE0F U+200D U+1FA79`) which is comprised of more than one Unicode code point, if the caret is at the end of the composite character. Also returns the correct column with the caret at mid grapheme and for non-composite characters.
				**Note:** To check at caret location use `get_previous_composite_character_column(get_caret_line(), get_caret_column())`

### `get_rect_at_line_column(line: int, column: int) const`

Returns the local position and size for the grapheme at the given `line` and `column`. If `x` or `y` position of the returned rect equal `-1`, the position is outside of the viewable area of the control.
				**Note:** The Y position of the returned rect corresponds to the top side of the line, unlike `get_pos_at_line_column` which returns the bottom side.

### `get_saved_version() const`

Returns the last tagged saved version from `tag_saved_version`.

### `get_scroll_pos_for_line(line: int, wrap_index: int = 0) const`

Returns the scroll position for `wrap_index` of `line`.

### `get_selected_text(caret_index: int = -1)`

Returns the text inside the selection of a caret, or all the carets if `caret_index` is its default value `-1`.

### `get_selection_at_line_column(line: int, column: int, include_edges: bool = true, only_selections: bool = true) const`

Returns the caret index of the selection at the given `line` and `column`, or `-1` if there is none.
				If `include_edges` is `false`, the position must be inside the selection and not at either end. If `only_selections` is `false`, carets without a selection will also be considered.

### `get_selection_column(caret_index: int = 0) const`

Returns the original start column of the selection.

### `get_selection_from_column(caret_index: int = 0) const`

Returns the selection begin column. Returns the caret column if there is no selection.

### `get_selection_from_line(caret_index: int = 0) const`

Returns the selection begin line. Returns the caret line if there is no selection.

### `get_selection_line(caret_index: int = 0) const`

Returns the original start line of the selection.

### `get_selection_mode() const`

Returns the current selection mode.

### `get_selection_origin_column(caret_index: int = 0) const`

Returns the origin column of the selection. This is the opposite end from the caret.

### `get_selection_origin_line(caret_index: int = 0) const`

Returns the origin line of the selection. This is the opposite end from the caret.

### `get_selection_to_column(caret_index: int = 0) const`

Returns the selection end column. Returns the caret column if there is no selection.

### `get_selection_to_line(caret_index: int = 0) const`

Returns the selection end line. Returns the caret line if there is no selection.

### `get_sorted_carets(include_ignored_carets: bool = false) const`

Returns the carets sorted by selection beginning from lowest line and column to highest (from top to bottom of text).
				If `include_ignored_carets` is `false`, carets from `multicaret_edit_ignore_caret` will be ignored.

### `get_tab_size() const`

Returns the [TextEdit](class_textedit.md)'s' tab size.

### `get_total_gutter_width() const`

Returns the total width of all gutters and internal padding.

### `get_total_visible_line_count() const`

Returns the total number of lines in the text. This includes wrapped lines and excludes folded lines. If `wrap_mode` is set to `LINE_WRAPPING_NONE` and no lines are folded (see `CodeEdit.is_line_folded`) then this is equivalent to `get_line_count`. See `get_visible_line_count_in_range` for a limited range of lines.

### `get_v_scroll_bar() const`

Returns the [VScrollBar](class_vscrollbar.md) of the [TextEdit](class_textedit.md).

### `get_version() const`

Returns the current version of the [TextEdit](class_textedit.md). The version is a count of recorded operations by the undo/redo history.

### `get_visible_line_count() const`

Returns the number of lines that can visually fit, rounded down, based on this control's height.

### `get_visible_line_count_in_range(from_line: int, to_line: int) const`

Returns the total number of lines between `from_line` and `to_line` (inclusive) in the text. This includes wrapped lines and excludes folded lines. If the range covers all lines it is equivalent to `get_total_visible_line_count`.

### `get_word_at_pos(position: Vector2) const`

Returns the word at `position`.

### `get_word_under_caret(caret_index: int = -1) const`

Returns a [String](class_string.md) text with the word under the caret's location.

### `has_ime_text() const`

Returns `true` if the user has text in the [Input Method Editor](https://en.wikipedia.org/wiki/Input_method) (IME).

### `has_redo() const`

Returns `true` if a "redo" action is available.

### `has_selection(caret_index: int = -1) const`

Returns `true` if the user has selected text.

### `has_undo() const`

Returns `true` if an "undo" action is available.

### `insert_line_at(line: int, text: String)`

Inserts a new line with `text` at `line`.

### `insert_text(text: String, line: int, column: int, before_selection_begin: bool = true, before_selection_end: bool = false)`

Inserts the `text` at `line` and `column`.
				If `before_selection_begin` is `true`, carets and selections that begin at `line` and `column` will moved to the end of the inserted text, along with all carets after it.
				If `before_selection_end` is `true`, selections that end at `line` and `column` will be extended to the end of the inserted text. These parameters can be used to insert text inside of or outside of selections.

### `insert_text_at_caret(text: String, caret_index: int = -1)`

Insert the specified text at the caret position.

### `is_caret_after_selection_origin(caret_index: int = 0) const`

Returns `true` if the caret of the selection is after the selection origin. This can be used to determine the direction of the selection.

### `is_caret_visible(caret_index: int = 0) const`

Returns `true` if the caret is visible, `false` otherwise. A caret will be considered hidden if it is outside the scrollable area when scrolling is enabled.
				**Note:** `is_caret_visible` does not account for a caret being off-screen if it is still within the scrollable area. It will return `true` even if the caret is off-screen as long as it meets [TextEdit](class_textedit.md)'s own conditions for being visible. This includes uses of `scroll_fit_content_width` and `scroll_fit_content_height` that cause the [TextEdit](class_textedit.md) to expand beyond the viewport's bounds.
				**Note:** This method does *not* guarantee an accurate visibility check immediately after setting the caret position. The correct value may only be available in the next frame after the [TextEdit](class_textedit.md) has finished drawing. This also applies to any operation that causes the [TextEdit](class_textedit.md) to change in size.

### `is_dragging_cursor() const`

Returns `true` if the user is dragging their mouse for scrolling, selecting, or text dragging.

### `is_gutter_clickable(gutter: int) const`

Returns `true` if the gutter at the given index is clickable. See `set_gutter_clickable`.

### `is_gutter_drawn(gutter: int) const`

Returns `true` if the gutter at the given index is currently drawn. See `set_gutter_draw`.

### `is_gutter_overwritable(gutter: int) const`

Returns `true` if the gutter at the given index is overwritable. See `set_gutter_overwritable`.

### `is_in_mulitcaret_edit() const`

Returns `true` if a `begin_multicaret_edit` has been called and `end_multicaret_edit` has not yet been called.

### `is_line_gutter_clickable(line: int, gutter: int) const`

Returns `true` if the gutter at the given index on the given line is clickable. See `set_line_gutter_clickable`.

### `is_line_in_viewport(line: int) const`

Returns `true` if the given line is within the scope of the scrollable area of the viewport.

### `is_line_wrapped(line: int) const`

Returns if the given line is wrapped.

### `is_menu_visible() const`

Returns `true` if the menu is visible. Use this instead of `get_menu().visible` to improve performance (so the creation of the menu is avoided). See `get_menu`.

### `is_mouse_over_selection(edges: bool, caret_index: int = -1) const`

Returns `true` if the mouse is over a selection. If `edges` is `true`, the edges are considered part of the selection.

### `is_overtype_mode_enabled() const`

Returns `true` if overtype mode is enabled. See `set_overtype_mode_enabled`.

### `menu_option(option: int)`

Executes a given action as defined in the `MenuItems` enum.

### `merge_gutters(from_line: int, to_line: int)`

Merge the gutters from `from_line` into `to_line`. Only overwritable gutters will be copied. See `set_gutter_overwritable`.

### `merge_overlapping_carets()`

Merges any overlapping carets. Will favor the newest caret, or the caret with a selection.
				If `is_in_mulitcaret_edit` is `true`, the merge will be queued to happen at the end of the multicaret edit. See `begin_multicaret_edit` and `end_multicaret_edit`.
				**Note:** This is not called when a caret changes position but after certain actions, so it is possible to get into a state where carets overlap.

### `multicaret_edit_ignore_caret(caret_index: int) const`

Returns `true` if the given `caret_index` should be ignored as part of a multicaret edit. See `begin_multicaret_edit` and `end_multicaret_edit`. Carets that should be ignored are ones that were part of removed text and will likely be merged at the end of the edit, or carets that were added during the edit.
				It is recommended to `continue` within a loop iterating on multiple carets if a caret should be ignored.

### `paste(caret_index: int = -1)`

Paste at the current location. Can be overridden with `_paste`.

### `paste_primary_clipboard(caret_index: int = -1)`

Pastes the primary clipboard.

### `redo()`

Perform redo operation.

### `remove_caret(caret: int)`

Removes the given caret index.
				**Note:** This can result in adjustment of all other caret indices.

### `remove_gutter(gutter: int)`

Removes the gutter at the given index.

### `remove_line_at(line: int, move_carets_down: bool = true)`

Removes the line of text at `line`. Carets on this line will attempt to match their previous visual x position.
				If `move_carets_down` is `true` carets will move to the next line down, otherwise carets will move up.

### `remove_secondary_carets()`

Removes all additional carets.

### `remove_text(from_line: int, from_column: int, to_line: int, to_column: int)`

Removes text between the given positions.

### `search(text: String, flags: int, from_line: int, from_column: int) const`

Perform a search inside the text. Search flags can be specified in the `SearchFlags` enum.
				In the returned vector, `x` is the column, `y` is the line. If no results are found, both are equal to `-1`.
				

```gdscript
var result = search("print", SEARCH_WHOLE_WORDS, 0, 0)
				if result.x != -1:
					# Result found.
					var line_number = result.y
					var column_number = result.x
```

				
```csharp
Vector2I result = Search("print", (uint)TextEdit.SearchFlags.WholeWords, 0, 0);
				if (result.X != -1)
				{
					// Result found.
					int lineNumber = result.Y;
					int columnNumber = result.X;
				}
```

### `select(origin_line: int, origin_column: int, caret_line: int, caret_column: int, caret_index: int = 0)`

Selects text from `origin_line` and `origin_column` to `caret_line` and `caret_column` for the given `caret_index`. This moves the selection origin and the caret. If the positions are the same, the selection will be deselected.
				If `selecting_enabled` is `false`, no selection will occur.
				**Note:** If supporting multiple carets this will not check for any overlap. See `merge_overlapping_carets`.

### `select_all()`

Select all the text.
				If `selecting_enabled` is `false`, no selection will occur.

### `select_word_under_caret(caret_index: int = -1)`

Selects the word under the caret.

### `set_caret_column(column: int, adjust_viewport: bool = true, caret_index: int = 0)`

Moves the caret to the specified `column` index.
				If `adjust_viewport` is `true`, the viewport will center at the caret position after the move occurs.
				**Note:** If supporting multiple carets this will not check for any overlap. See `merge_overlapping_carets`.

### `set_caret_line(line: int, adjust_viewport: bool = true, can_be_hidden: bool = true, wrap_index: int = 0, caret_index: int = 0)`

Moves the caret to the specified `line` index. The caret column will be moved to the same visual position it was at the last time `set_caret_column` was called, or clamped to the end of the line.
				If `adjust_viewport` is `true`, the viewport will center at the caret position after the move occurs.
				If `can_be_hidden` is `true`, the specified `line` can be hidden.
				If `wrap_index` is `-1`, the caret column will be clamped to the `line`'s length. If `wrap_index` is greater than `-1`, the column will be moved to attempt to match the visual x position on the line's `wrap_index` to the position from the last time `set_caret_column` was called.
				**Note:** If supporting multiple carets this will not check for any overlap. See `merge_overlapping_carets`.

### `set_gutter_clickable(gutter: int, clickable: bool)`

If `true`, the mouse cursor will change to a pointing hand (`Control.CURSOR_POINTING_HAND`) when hovering over the gutter at the given index. See `is_gutter_clickable` and `set_line_gutter_clickable`.

### `set_gutter_custom_draw(column: int, draw_callback: Callable)`

Set a custom draw callback for the gutter at the given index. `draw_callback` must take the following arguments: A line index [int](class_int.md), a gutter index [int](class_int.md), and an area [Rect2](class_rect2.md). This callback only works when the gutter type is `GUTTER_TYPE_CUSTOM` (see `set_gutter_type`).

### `set_gutter_draw(gutter: int, draw: bool)`

If `true`, the gutter at the given index is drawn. The gutter type (`set_gutter_type`) determines how it is drawn. See `is_gutter_drawn`.

### `set_gutter_name(gutter: int, name: String)`

Sets the name of the gutter at the given index.

### `set_gutter_overwritable(gutter: int, overwritable: bool)`

If `true`, the line data of the gutter at the given index can be overridden when using `merge_gutters`. See `is_gutter_overwritable`.

### `set_gutter_type(gutter: int, type: int)`

Sets the type of gutter at the given index. Gutters can contain icons, text, or custom visuals.

### `set_gutter_width(gutter: int, width: int)`

Set the width of the gutter at the given index.

### `set_line(line: int, new_text: String)`

Sets the text for a specific `line`.
				Carets on the line will attempt to keep their visual x position.

### `set_line_as_center_visible(line: int, wrap_index: int = 0)`

Positions the `wrap_index` of `line` at the center of the viewport.

### `set_line_as_first_visible(line: int, wrap_index: int = 0)`

Positions the `wrap_index` of `line` at the top of the viewport.

### `set_line_as_last_visible(line: int, wrap_index: int = 0)`

Positions the `wrap_index` of `line` at the bottom of the viewport.

### `set_line_background_color(line: int, color: Color)`

Sets the custom background color of the given line. If transparent, this color is applied on top of the default background color (See `background_color`). If set to `Color(0, 0, 0, 0)`, no additional color is applied.

### `set_line_gutter_clickable(line: int, gutter: int, clickable: bool)`

If `clickable` is `true`, makes the `gutter` on the given `line` clickable. This is like `set_gutter_clickable`, but for a single line. If `is_gutter_clickable` is `true`, this will not have any effect. See `is_line_gutter_clickable` and `gutter_clicked`.

### `set_line_gutter_icon(line: int, gutter: int, icon: Texture2D)`

Sets the icon for `gutter` on `line` to `icon`. This only works when the gutter type is `GUTTER_TYPE_ICON` (see `set_gutter_type`).

### `set_line_gutter_item_color(line: int, gutter: int, color: Color)`

Sets the color for `gutter` on `line` to `color`.

### `set_line_gutter_metadata(line: int, gutter: int, metadata: Variant)`

Sets the metadata for `gutter` on `line` to `metadata`.

### `set_line_gutter_text(line: int, gutter: int, text: String)`

Sets the text for `gutter` on `line` to `text`. This only works when the gutter type is `GUTTER_TYPE_STRING` (see `set_gutter_type`).

### `set_overtype_mode_enabled(enabled: bool)`

If `true`, enables overtype mode. In this mode, typing overrides existing text instead of inserting text. The `ProjectSettings.input/ui_text_toggle_insert_mode` action toggles overtype mode. See `is_overtype_mode_enabled`.

### `set_search_flags(flags: int)`

Sets the search `flags`. This is used with `set_search_text` to highlight occurrences of the searched text. Search flags can be specified from the `SearchFlags` enum.

### `set_search_text(search_text: String)`

Sets the search text. See `set_search_flags`.

### `set_selection_mode(mode: int)`

Sets the current selection mode.

### `set_selection_origin_column(column: int, caret_index: int = 0)`

Sets the selection origin column to the `column` for the given `caret_index`. If the selection origin is moved to the caret position, the selection will deselect.

### `set_selection_origin_line(line: int, can_be_hidden: bool = true, wrap_index: int = -1, caret_index: int = 0)`

Sets the selection origin line to the `line` for the given `caret_index`. If the selection origin is moved to the caret position, the selection will deselect.
				If `can_be_hidden` is `false`, The line will be set to the nearest unhidden line below or above.
				If `wrap_index` is `-1`, the selection origin column will be clamped to the `line`'s length. If `wrap_index` is greater than `-1`, the column will be moved to attempt to match the visual x position on the line's `wrap_index` to the position from the last time `set_selection_origin_column` or `select` was called.

### `set_tab_size(size: int)`

Sets the tab size for the [TextEdit](class_textedit.md) to use.

### `set_tooltip_request_func(callback: Callable)`

Provide custom tooltip text. The callback method must take the following args: `hovered_word: String`.

### `skip_selection_for_next_occurrence()`

Moves a selection and a caret for the next occurrence of the current selection. If there is no active selection, moves to the next occurrence of the word under caret.

### `start_action(action: int)`

Starts an action, will end the current action if `action` is different.
				An action will also end after a call to `end_action`, after `ProjectSettings.gui/timers/text_edit_idle_detect_sec` is triggered or a new undoable step outside the `start_action` and `end_action` calls.

### `swap_lines(from_line: int, to_line: int)`

Swaps the two lines. Carets will be swapped with the lines.

### `tag_saved_version()`

Tag the current version as saved.

### `undo()`

Perform undo operation.

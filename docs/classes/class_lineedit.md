# LineEdit

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Control](class_control.md)

**An input field for single-line text.**

## Description

[LineEdit](class_lineedit.md) provides an input field for editing a single line of text.
		- When the [LineEdit](class_lineedit.md) control is focused using the keyboard arrow keys, it will only gain focus and not enter edit mode.
		- To enter edit mode, click on the control with the mouse, see also `keep_editing_on_text_submit`.
		- To exit edit mode, press `ui_text_submit` or `ui_cancel` (by default `Escape`) actions.
		- Check `edit`, `unedit`, `is_editing`, and `editing_toggled` for more information.
		While entering text, it is possible to insert special characters using Unicode, OEM or Windows alt codes:
		- To enter Unicode codepoints, hold `Alt` and type the codepoint on the numpad. For example, to enter the character `á` (U+00E1), hold `Alt` and type `+E1` on the numpad (the leading zeroes can be omitted).
		- To enter OEM codepoints, hold `Alt` and type the code on the numpad. For example, to enter the character `á` (OEM 160), hold `Alt` and type `160` on the numpad.
		- To enter Windows codepoints, hold `Alt` and type the code on the numpad. For example, to enter the character `á` (Windows 0225), hold `Alt` and type `0`, `2`, `2`, `5` on the numpad. The leading zero here must **not** be omitted, as this is how Windows codepoints are distinguished from OEM codepoints.
		**Important:**
		- Focusing the [LineEdit](class_lineedit.md) with `ui_focus_next` (by default `Tab`) or `ui_focus_prev` (by default `Shift + Tab`) or `Control.grab_focus` still enters edit mode (for compatibility).
		[LineEdit](class_lineedit.md) features many built-in shortcuts that are always available (`Ctrl` here maps to `Cmd` on macOS):
		- `Ctrl + C`: Copy
		- `Ctrl + X`: Cut
		- `Ctrl + V` or `Ctrl + Y`: Paste/"yank"
		- `Ctrl + Z`: Undo
		- `Ctrl + ~`: Swap input direction.
		- `Ctrl + Shift + Z`: Redo
		- `Ctrl + U`: Delete text from the caret position to the beginning of the line
		- `Ctrl + K`: Delete text from the caret position to the end of the line
		- `Ctrl + A`: Select all text
		- `Up Arrow`/`Down Arrow`: Move the caret to the beginning/end of the line
		On macOS, some extra keyboard shortcuts are available:
		- `Cmd + F`: Same as `Right Arrow`, move the caret one character right
		- `Cmd + B`: Same as `Left Arrow`, move the caret one character left
		- `Cmd + P`: Same as `Up Arrow`, move the caret to the previous line
		- `Cmd + N`: Same as `Down Arrow`, move the caret to the next line
		- `Cmd + D`: Same as `Delete`, delete the character on the right side of caret
		- `Cmd + H`: Same as `Backspace`, delete the character on the left side of the caret
		- `Cmd + A`: Same as `Home`, move the caret to the beginning of the line
		- `Cmd + E`: Same as `End`, move the caret to the end of the line
		- `Cmd + Left Arrow`: Same as `Home`, move the caret to the beginning of the line
		- `Cmd + Right Arrow`: Same as `End`, move the caret to the end of the line
		**Note:** Caret movement shortcuts listed above are not affected by `shortcut_keys_enabled`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `alignment` | `0` |
| [bool](class_bool.md) | `backspace_deletes_composite_character_enabled` | `false` |
| [bool](class_bool.md) | `caret_blink` | `false` |
| [float](class_float.md) | `caret_blink_interval` | `0.65` |
| [int](class_int.md) | `caret_column` | `0` |
| [bool](class_bool.md) | `caret_force_displayed` | `false` |
| [bool](class_bool.md) | `caret_mid_grapheme` | `false` |
| [bool](class_bool.md) | `clear_button_enabled` | `false` |
| [bool](class_bool.md) | `context_menu_enabled` | `true` |
| [bool](class_bool.md) | `deselect_on_focus_loss_enabled` | `true` |
| [bool](class_bool.md) | `drag_and_drop_selection_enabled` | `true` |
| [bool](class_bool.md) | `draw_control_chars` | `false` |
| [bool](class_bool.md) | `editable` | `true` |
| [bool](class_bool.md) | `emoji_menu_enabled` | `true` |
| [bool](class_bool.md) | `expand_to_text_length` | `false` |
| [bool](class_bool.md) | `flat` | `false` |
| [int](class_int.md) | `focus_mode` | `2` |
| [int](class_int.md) | `icon_expand_mode` | `0` |
| [bool](class_bool.md) | `keep_editing_on_text_submit` | `false` |
| [String](class_string.md) | `language` | `""` |
| [int](class_int.md) | `max_length` | `0` |
| [bool](class_bool.md) | `middle_mouse_paste_enabled` | `true` |
| [int](class_int.md) | `mouse_default_cursor_shape` | `1` |
| [String](class_string.md) | `placeholder_text` | `""` |
| [Texture2D](class_texture2d.md) | `right_icon` | `—` |
| [float](class_float.md) | `right_icon_scale` | `1.0` |
| [bool](class_bool.md) | `secret` | `false` |
| [String](class_string.md) | `secret_character` | `"•"` |
| [bool](class_bool.md) | `select_all_on_focus` | `false` |
| [bool](class_bool.md) | `selecting_enabled` | `true` |
| [bool](class_bool.md) | `shortcut_keys_enabled` | `true` |
| [int](class_int.md) | `structured_text_bidi_override` | `0` |
| [Array](class_array.md) | `structured_text_bidi_override_options` | `[]` |
| [String](class_string.md) | `text` | `""` |
| [int](class_int.md) | `text_direction` | `0` |
| [bool](class_bool.md) | `virtual_keyboard_enabled` | `true` |
| [bool](class_bool.md) | `virtual_keyboard_show_on_focus` | `true` |
| [int](class_int.md) | `virtual_keyboard_type` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `apply_ime()` |
| `void` | `cancel_ime()` |
| `void` | `clear()` |
| `void` | `delete_char_at_caret()` |
| `void` | `delete_text(from_column: int, to_column: int)` |
| `void` | `deselect()` |
| `void` | `edit(hide_focus: bool = false)` |
| [PopupMenu](class_popupmenu.md) | `get_menu() const` |
| [int](class_int.md) | `get_next_composite_character_column(column: int) const` |
| [int](class_int.md) | `get_previous_composite_character_column(column: int) const` |
| [float](class_float.md) | `get_scroll_offset() const` |
| [String](class_string.md) | `get_selected_text()` |
| [int](class_int.md) | `get_selection_from_column() const` |
| [int](class_int.md) | `get_selection_to_column() const` |
| [bool](class_bool.md) | `has_ime_text() const` |
| [bool](class_bool.md) | `has_redo() const` |
| [bool](class_bool.md) | `has_selection() const` |
| [bool](class_bool.md) | `has_undo() const` |
| `void` | `insert_text_at_caret(text: String)` |
| [bool](class_bool.md) | `is_editing() const` |
| [bool](class_bool.md) | `is_menu_visible() const` |
| `void` | `menu_option(option: int)` |
| `void` | `select(from: int = 0, to: int = -1)` |
| `void` | `select_all()` |
| `void` | `unedit()` |

## Signals

- **`editing_toggled(toggled_on: bool)`** — Emitted when the [LineEdit](class_lineedit.md) switches in or out of edit mode.
- **`text_change_rejected(rejected_substring: String)`** — Emitted when appending text that overflows the `max_length`. The appended text is truncated to fit `max_length`, and the part that couldn't fit is passed as the `rejected_substring` argument.
- **`text_changed(new_text: String)`** — Emitted when the text changes.
- **`text_submitted(new_text: String)`** — Emitted when the user presses the `ui_text_submit` action (by default: `Enter` or `Kp Enter`) while the [LineEdit](class_lineedit.md) has focus.

## Enumerations & Constants

- [MenuItems] `MENU_CUT = 0` — Cuts (copies and clears) the selected text.
- [MenuItems] `MENU_COPY = 1` — Copies the selected text.
- [MenuItems] `MENU_PASTE = 2` — Pastes the clipboard text over the selected text (or at the caret's position).
			Non-printable escape characters are automatically stripped from the OS clipboard via `String.strip_escapes`.
- [MenuItems] `MENU_CLEAR = 3` — Erases the whole [LineEdit](class_lineedit.md) text.
- [MenuItems] `MENU_SELECT_ALL = 4` — Selects the whole [LineEdit](class_lineedit.md) text.
- [MenuItems] `MENU_UNDO = 5` — Undoes the previous action.
- [MenuItems] `MENU_REDO = 6` — Reverse the last undo action.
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
- [VirtualKeyboardType] `KEYBOARD_TYPE_DEFAULT = 0` — Default text virtual keyboard.
- [VirtualKeyboardType] `KEYBOARD_TYPE_MULTILINE = 1` — Multiline virtual keyboard.
- [VirtualKeyboardType] `KEYBOARD_TYPE_NUMBER = 2` — Virtual number keypad, useful for PIN entry.
- [VirtualKeyboardType] `KEYBOARD_TYPE_NUMBER_DECIMAL = 3` — Virtual number keypad, useful for entering fractional numbers.
- [VirtualKeyboardType] `KEYBOARD_TYPE_PHONE = 4` — Virtual phone number keypad.
- [VirtualKeyboardType] `KEYBOARD_TYPE_EMAIL_ADDRESS = 5` — Virtual keyboard with additional keys to assist with typing email addresses.
- [VirtualKeyboardType] `KEYBOARD_TYPE_PASSWORD = 6` — Virtual keyboard for entering a password. On most platforms, this should disable autocomplete and autocapitalization.
			**Note:** This is not supported on Web. Instead, this behaves identically to `KEYBOARD_TYPE_DEFAULT`.
- [VirtualKeyboardType] `KEYBOARD_TYPE_URL = 7` — Virtual keyboard with additional keys to assist with typing URLs.
- [ExpandMode] `EXPAND_MODE_ORIGINAL_SIZE = 0` — Use the original size for the right icon.
- [ExpandMode] `EXPAND_MODE_FIT_TO_TEXT = 1` — Scale the right icon's size to match the size of the text.
- [ExpandMode] `EXPAND_MODE_FIT_TO_LINE_EDIT = 2` — Scale the right icon to fit the LineEdit.

## Property Descriptions

### `alignment` (`int`)

The text's horizontal alignment.

### `backspace_deletes_composite_character_enabled` (`bool`)

If `true` and `caret_mid_grapheme` is `false`, backspace deletes an entire composite character such as ❤️‍🩹, instead of deleting part of the composite character.

### `caret_blink` (`bool`)

If `true`, makes the caret blink.

### `caret_blink_interval` (`float`)

The interval at which the caret blinks (in seconds).

### `caret_column` (`int`)

The caret's column position inside the [LineEdit](class_lineedit.md). When set, the text may scroll to accommodate it.

### `caret_force_displayed` (`bool`)

If `true`, the [LineEdit](class_lineedit.md) will always show the caret, even if not editing or focus is lost.

### `caret_mid_grapheme` (`bool`)

Allow moving caret, selecting and removing the individual composite character components.
			**Note:** `Backspace` is always removing individual composite character components.

### `clear_button_enabled` (`bool`)

If `true`, the [LineEdit](class_lineedit.md) will show a clear button if `text` is not empty, which can be used to clear the text quickly.

### `context_menu_enabled` (`bool`)

If `true`, the context menu will appear when right-clicked.

### `deselect_on_focus_loss_enabled` (`bool`)

If `true`, the selected text will be deselected when focus is lost.

### `drag_and_drop_selection_enabled` (`bool`)

If `true`, allow drag and drop of selected text.

### `draw_control_chars` (`bool`)

If `true`, control characters are displayed.

### `editable` (`bool`)

If `false`, existing text cannot be modified and new text cannot be added.

### `emoji_menu_enabled` (`bool`)

If `true`, "Emoji and Symbols" menu is enabled.

### `expand_to_text_length` (`bool`)

If `true`, the [LineEdit](class_lineedit.md) width will increase to stay longer than the `text`. It will **not** compress if the `text` is shortened.

### `flat` (`bool`)

If `true`, the [LineEdit](class_lineedit.md) doesn't display decoration.

### `icon_expand_mode` (`int`)

Define the scaling behavior of the `right_icon`.

### `keep_editing_on_text_submit` (`bool`)

If `true`, the [LineEdit](class_lineedit.md) will not exit edit mode when text is submitted by pressing `ui_text_submit` action (by default: `Enter` or `Kp Enter`).

### `language` (`String`)

Language code used for line-breaking and text shaping algorithms. If left empty, the current locale is used instead.

### `max_length` (`int`)

Maximum number of characters that can be entered inside the [LineEdit](class_lineedit.md). If `0`, there is no limit.
			When a limit is defined, characters that would exceed `max_length` are truncated. This happens both for existing `text` contents when setting the max length, or for new text inserted in the [LineEdit](class_lineedit.md), including pasting.
			If any input text is truncated, the `text_change_rejected` signal is emitted with the truncated substring as a parameter:
			

```gdscript
text = "Hello world"
			max_length = 5
			# `text` becomes "Hello".
			max_length = 10
			text += " goodbye"
			# `text` becomes "Hello good".
			# `text_change_rejected` is emitted with "bye" as a parameter.
```

			
```csharp
Text = "Hello world";
			MaxLength = 5;
			// `Text` becomes "Hello".
			MaxLength = 10;
			Text += " goodbye";
			// `Text` becomes "Hello good".
			// `text_change_rejected` is emitted with "bye" as a parameter.
```

### `middle_mouse_paste_enabled` (`bool`)

If `false`, using middle mouse button to paste clipboard will be disabled.
			**Note:** This method is only implemented on Linux.

### `placeholder_text` (`String`)

Text shown when the [LineEdit](class_lineedit.md) is empty. It is **not** the [LineEdit](class_lineedit.md)'s default value (see `text`).

### `right_icon` (`Texture2D`)

Sets the icon that will appear in the right end of the [LineEdit](class_lineedit.md) if there's no `text`, or always, if `clear_button_enabled` is set to `false`.

### `right_icon_scale` (`float`)

Scale ratio of the icon when `icon_expand_mode` is set to `EXPAND_MODE_FIT_TO_LINE_EDIT`.

### `secret` (`bool`)

If `true`, every character is replaced with the secret character (see `secret_character`).

### `secret_character` (`String`)

The character to use to mask secret input. Only a single character can be used as the secret character. If it is longer than one character, only the first one will be used. If it is empty, a space will be used instead.

### `select_all_on_focus` (`bool`)

If `true`, the [LineEdit](class_lineedit.md) will select the whole text when it gains focus.

### `selecting_enabled` (`bool`)

If `false`, it's impossible to select the text using mouse nor keyboard.

### `shortcut_keys_enabled` (`bool`)

If `true`, shortcut keys for context menu items are enabled, even if the context menu is disabled.

### `structured_text_bidi_override` (`int`)

Set BiDi algorithm override for the structured text.

### `structured_text_bidi_override_options` (`Array`)

Set additional options for BiDi override.

### `text` (`String`)

String value of the [LineEdit](class_lineedit.md).
			**Note:** Changing text using this property won't emit the `text_changed` signal.

### `text_direction` (`int`)

Base text writing direction.

### `virtual_keyboard_enabled` (`bool`)

If `true`, the native virtual keyboard is enabled on platforms that support it.

### `virtual_keyboard_show_on_focus` (`bool`)

If `true`, the native virtual keyboard is shown on focus events on platforms that support it.

### `virtual_keyboard_type` (`int`)

Specifies the type of virtual keyboard to show.

## Method Descriptions

### `apply_ime()`

Applies text from the [Input Method Editor](https://en.wikipedia.org/wiki/Input_method) (IME) and closes the IME if it is open.

### `cancel_ime()`

Closes the [Input Method Editor](https://en.wikipedia.org/wiki/Input_method) (IME) if it is open. Any text in the IME will be lost.

### `clear()`

Erases the [LineEdit](class_lineedit.md)'s `text`.

### `delete_char_at_caret()`

Deletes one character at the caret's current position (equivalent to pressing `Delete`).

### `delete_text(from_column: int, to_column: int)`

Deletes a section of the `text` going from position `from_column` to `to_column`. Both parameters should be within the text's length.

### `deselect()`

Clears the current selection.

### `edit(hide_focus: bool = false)`

Allows entering edit mode whether the [LineEdit](class_lineedit.md) is focused or not. If `hide_focus` is `true`, the focused state will not be shown (see `Control.grab_focus`).
				See also `keep_editing_on_text_submit`.

### `get_menu() const`

Returns the [PopupMenu](class_popupmenu.md) of this [LineEdit](class_lineedit.md). By default, this menu is displayed when right-clicking on the [LineEdit](class_lineedit.md).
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
					menu.ItemCount = menu.GetItemIndex(LineEdit.MenuItems.Redo) + 1;
					// Add custom items.
					menu.AddSeparator();
					menu.AddItem("Insert Date", LineEdit.MenuItems.Max + 1);
					// Add event handler.
					menu.IdPressed += OnItemPressed;
				}

				public void OnItemPressed(int id)
				{
					if (id == LineEdit.MenuItems.Max + 1)
					{
						InsertTextAtCaret(Time.GetDateStringFromSystem());
					}
				}
```

				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `Window.visible` property.

### `get_next_composite_character_column(column: int) const`

Returns the correct column at the end of a composite character like ❤️‍🩹 (mending heart; Unicode: `U+2764 U+FE0F U+200D U+1FA79`) which is comprised of more than one Unicode code point, if the caret is at the start of the composite character. Also returns the correct column with the caret at mid grapheme and for non-composite characters.
				**Note:** To check at caret location use `get_next_composite_character_column(get_caret_column())`

### `get_previous_composite_character_column(column: int) const`

Returns the correct column at the start of a composite character like ❤️‍🩹 (mending heart; Unicode: `U+2764 U+FE0F U+200D U+1FA79`) which is comprised of more than one Unicode code point, if the caret is at the end of the composite character. Also returns the correct column with the caret at mid grapheme and for non-composite characters.
				**Note:** To check at caret location use `get_previous_composite_character_column(get_caret_column())`

### `get_scroll_offset() const`

Returns the scroll offset due to `caret_column`, as a number of characters.

### `get_selected_text()`

Returns the text inside the selection.

### `get_selection_from_column() const`

Returns the selection begin column.

### `get_selection_to_column() const`

Returns the selection end column.

### `has_ime_text() const`

Returns `true` if the user has text in the [Input Method Editor](https://en.wikipedia.org/wiki/Input_method) (IME).

### `has_redo() const`

Returns `true` if a "redo" action is available.

### `has_selection() const`

Returns `true` if the user has selected text.

### `has_undo() const`

Returns `true` if an "undo" action is available.

### `insert_text_at_caret(text: String)`

Inserts `text` at the caret. If the resulting value is longer than `max_length`, nothing happens.

### `is_editing() const`

Returns whether the [LineEdit](class_lineedit.md) is being edited.

### `is_menu_visible() const`

Returns whether the menu is visible. Use this instead of `get_menu().visible` to improve performance (so the creation of the menu is avoided).

### `menu_option(option: int)`

Executes a given action as defined in the `MenuItems` enum.

### `select(from: int = 0, to: int = -1)`

Selects characters inside [LineEdit](class_lineedit.md) between `from` and `to`. By default, `from` is at the beginning and `to` at the end.
				

```gdscript
text = "Welcome"
				select() # Will select "Welcome".
				select(4) # Will select "ome".
				select(2, 5) # Will select "lco".
```

				
```csharp
Text = "Welcome";
				Select(); // Will select "Welcome".
				Select(4); // Will select "ome".
				Select(2, 5); // Will select "lco".
```

### `select_all()`

Selects the whole [String](class_string.md).

### `unedit()`

Allows exiting edit mode while preserving focus.

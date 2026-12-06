# RichTextLabel

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Control](class_control.md)

**A control for displaying text that can contain different font styles, images, and basic formatting.**

## Description

A control for displaying text that can contain custom fonts, images, and basic formatting. [RichTextLabel](class_richtextlabel.md) manages these as an internal tag stack. It also adapts itself to given width/heights.
		**Note:** `newline`, `push_paragraph`, `"\n"`, `"\r\n"`, `p` tag, and alignment tags start a new paragraph. Each paragraph is processed independently, in its own BiDi context. If you want to force line wrapping within paragraph, any other line breaking character can be used, for example, Form Feed (U+000C), Next Line (U+0085), Line Separator (U+2028).
		**Note:** Assignments to `text` clear the tag stack and reconstruct it from the property's contents. Any edits made to `text` will erase previous edits made from other manual sources such as `append_text` and the `push_*` / `pop` methods.
		**Note:** RichTextLabel doesn't support entangled BBCode tags. For example, instead of using [code skip-lint]**bold*bold italic**italic*[/code], use [code skip-lint]**bold*bold italic****italic*[/code].
		**Note:** `push_*/pop_*` functions won't affect BBCode.
		**Note:** While `bbcode_enabled` is enabled, alignment tags such as [code skip-lint]`center`[/code] will take priority over the `horizontal_alignment` setting which determines the default text alignment.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `autowrap_mode` | `3` |
| [int](class_int.md) | `autowrap_trim_flags` | `192` |
| [bool](class_bool.md) | `bbcode_enabled` | `false` |
| [bool](class_bool.md) | `clip_contents` | `true` |
| [bool](class_bool.md) | `context_menu_enabled` | `false` |
| [Array](class_array.md) | `custom_effects` | `[]` |
| [bool](class_bool.md) | `deselect_on_focus_loss_enabled` | `true` |
| [bool](class_bool.md) | `drag_and_drop_selection_enabled` | `true` |
| [bool](class_bool.md) | `fit_content` | `false` |
| [int](class_int.md) | `focus_mode` | `3` |
| [bool](class_bool.md) | `hint_underlined` | `true` |
| [int](class_int.md) | `horizontal_alignment` | `0` |
| [int](class_int.md) | `justification_flags` | `163` |
| [String](class_string.md) | `language` | `""` |
| [bool](class_bool.md) | `meta_underlined` | `true` |
| [int](class_int.md) | `progress_bar_delay` | `1000` |
| [bool](class_bool.md) | `scroll_active` | `true` |
| [bool](class_bool.md) | `scroll_following` | `false` |
| [bool](class_bool.md) | `scroll_following_visible_characters` | `false` |
| [bool](class_bool.md) | `selection_enabled` | `false` |
| [bool](class_bool.md) | `shortcut_keys_enabled` | `true` |
| [int](class_int.md) | `structured_text_bidi_override` | `0` |
| [Array](class_array.md) | `structured_text_bidi_override_options` | `[]` |
| [int](class_int.md) | `tab_size` | `4` |
| [PackedFloat32Array](class_packedfloat32array.md) | `tab_stops` | `PackedFloat32Array()` |
| [String](class_string.md) | `text` | `""` |
| [int](class_int.md) | `text_direction` | `0` |
| [bool](class_bool.md) | `threaded` | `false` |
| [int](class_int.md) | `vertical_alignment` | `0` |
| [int](class_int.md) | `visible_characters` | `-1` |
| [int](class_int.md) | `visible_characters_behavior` | `0` |
| [float](class_float.md) | `visible_ratio` | `1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_hr(width: int = 90, height: int = 2, color: Color = Color(1, 1, 1, 1), alignment: int = 1, width_in_percent: bool = true, height_in_percent: bool = false)` |
| `void` | `add_image(image: Texture2D, width: float = 0, height: float = 0, color: Color = Color(1, 1, 1, 1), inline_align: int = 5, region: Rect2 = Rect2(0, 0, 0, 0), key: Variant = null, pad: bool = false, tooltip: String = "", width_unit: int = 0, height_unit: int = 0, alt_text: String = "")` |
| `void` | `add_text(text: String)` |
| `void` | `append_text(bbcode: String)` |
| `void` | `clear()` |
| `void` | `deselect()` |
| [int](class_int.md) | `get_character_line(character: int)` |
| [int](class_int.md) | `get_character_paragraph(character: int)` |
| [int](class_int.md) | `get_content_height() const` |
| [int](class_int.md) | `get_content_width() const` |
| [int](class_int.md) | `get_line_count() const` |
| [int](class_int.md) | `get_line_height(line: int) const` |
| [float](class_float.md) | `get_line_offset(line: int)` |
| [Vector2i](class_vector2i.md) | `get_line_range(line: int)` |
| [int](class_int.md) | `get_line_width(line: int) const` |
| [PopupMenu](class_popupmenu.md) | `get_menu() const` |
| [int](class_int.md) | `get_paragraph_count() const` |
| [float](class_float.md) | `get_paragraph_offset(paragraph: int)` |
| [String](class_string.md) | `get_parsed_text() const` |
| [String](class_string.md) | `get_selected_text() const` |
| [int](class_int.md) | `get_selection_from() const` |
| [float](class_float.md) | `get_selection_line_offset() const` |
| [int](class_int.md) | `get_selection_to() const` |
| [int](class_int.md) | `get_total_character_count() const` |
| [VScrollBar](class_vscrollbar.md) | `get_v_scroll_bar()` |
| [Rect2i](class_rect2i.md) | `get_visible_content_rect() const` |
| [int](class_int.md) | `get_visible_line_count() const` |
| [int](class_int.md) | `get_visible_paragraph_count() const` |
| `void` | `install_effect(effect: Variant)` |
| [bool](class_bool.md) | `invalidate_paragraph(paragraph: int)` |
| [bool](class_bool.md) | `is_finished() const` |
| [bool](class_bool.md) | `is_menu_visible() const` |
| [bool](class_bool.md) | `is_ready() const` |
| `void` | `menu_option(option: int)` |
| `void` | `newline()` |
| `void` | `parse_bbcode(bbcode: String)` |
| [Dictionary](class_dictionary.md) | `parse_expressions_for_values(expressions: PackedStringArray)` |
| `void` | `pop()` |
| `void` | `pop_all()` |
| `void` | `pop_context()` |
| `void` | `push_bgcolor(bgcolor: Color)` |
| `void` | `push_bold()` |
| `void` | `push_bold_italics()` |
| `void` | `push_cell()` |
| `void` | `push_color(color: Color)` |
| `void` | `push_context()` |
| `void` | `push_customfx(effect: RichTextEffect, env: Dictionary)` |
| `void` | `push_dropcap(string: String, font: Font, size: int, dropcap_margins: Rect2 = Rect2(0, 0, 0, 0), color: Color = Color(1, 1, 1, 1), outline_size: int = 0, outline_color: Color = Color(0, 0, 0, 0))` |
| `void` | `push_fgcolor(fgcolor: Color)` |
| `void` | `push_font(font: Font, font_size: int = 0)` |
| `void` | `push_font_size(font_size: int)` |
| `void` | `push_hint(description: String)` |
| `void` | `push_indent(level: int)` |
| `void` | `push_italics()` |
| `void` | `push_language(language: String)` |
| `void` | `push_list(level: int, type: int, capitalize: bool, bullet: String = "•")` |
| `void` | `push_meta(data: Variant, underline_mode: int = 1, tooltip: String = "")` |
| `void` | `push_mono()` |
| `void` | `push_normal()` |
| `void` | `push_outline_color(color: Color)` |
| `void` | `push_outline_size(outline_size: int)` |
| `void` | `push_paragraph(alignment: int, base_direction: int = 0, language: String = "", st_parser: int = 0, justification_flags: int = 163, tab_stops: PackedFloat32Array = PackedFloat32Array())` |
| `void` | `push_strikethrough(color: Color = Color(0, 0, 0, 0))` |
| `void` | `push_table(columns: int, inline_align: int = 0, align_to_row: int = -1, name: String = "")` |
| `void` | `push_underline(color: Color = Color(0, 0, 0, 0))` |
| `void` | `reload_effects()` |
| [bool](class_bool.md) | `remove_paragraph(paragraph: int, no_invalidate: bool = false)` |
| `void` | `scroll_to_line(line: int)` |
| `void` | `scroll_to_paragraph(paragraph: int)` |
| `void` | `scroll_to_selection()` |
| `void` | `select_all()` |
| `void` | `set_cell_border_color(color: Color)` |
| `void` | `set_cell_padding(padding: Rect2)` |
| `void` | `set_cell_row_background_color(odd_row_bg: Color, even_row_bg: Color)` |
| `void` | `set_cell_size_override(min_size: Vector2, max_size: Vector2)` |
| `void` | `set_table_column_expand(column: int, expand: bool, ratio: int = 1, shrink: bool = true)` |
| `void` | `set_table_column_name(column: int, name: String)` |
| `void` | `update_image(key: Variant, mask: int, image: Texture2D, width: float = 0, height: float = 0, color: Color = Color(1, 1, 1, 1), inline_align: int = 5, region: Rect2 = Rect2(0, 0, 0, 0), pad: bool = false, tooltip: String = "", width_unit: int = 0, height_unit: int = 0)` |

## Signals

- **`finished()`** — Triggered when the document is fully loaded.
				**Note:** This can happen before the text is processed for drawing. Scrolling values may not be valid until the document is drawn for the first time after this signal.
- **`meta_clicked(meta: Variant)`** — Triggered when the user clicks on content between meta (URL) tags. If the meta is defined in BBCode, e.g. [code skip-lint]`Text`({"key": "value"})[/code], then the parameter for this signal will always be a [String](class_string.md) type. If a particular type or an object is desired, the `push_meta` method must be used to manually insert the data into the tag stack. Alternatively, you can convert the [String](class_string.md) input to the desired type based on its contents (such as calling `JSON.parse` on it).
				For example, the following method can be connected to `meta_clicked` to open clicked URLs using the user's default web browser:
				

```gdscript
# This assumes RichTextLabel's `meta_clicked` signal was connected to
				# the function below using the signal connection dialog.
				func _richtextlabel_on_meta_clicked(meta):
					# `meta` is of Variant type, so convert it to a String to avoid script errors at run-time.
					OS.shell_open(str(meta))
```
- **`meta_hover_ended(meta: Variant)`** — Triggers when the mouse exits a meta tag.
- **`meta_hover_started(meta: Variant)`** — Triggers when the mouse enters a meta tag.

## Enumerations & Constants

- [ListType] `LIST_NUMBERS = 0` — Each list item has a number marker.
- [ListType] `LIST_LETTERS = 1` — Each list item has a letter marker.
- [ListType] `LIST_ROMAN = 2` — Each list item has a roman number marker.
- [ListType] `LIST_DOTS = 3` — Each list item has a filled circle marker.
- [MenuItems] `MENU_COPY = 0` — Copies the selected text.
- [MenuItems] `MENU_SELECT_ALL = 1` — Selects the whole [RichTextLabel](class_richtextlabel.md) text.
- [MenuItems] `MENU_MAX = 2` — Represents the size of the `MenuItems` enum.
- [MetaUnderline] `META_UNDERLINE_NEVER = 0` — Meta tag does not display an underline, even if `meta_underlined` is `true`.
- [MetaUnderline] `META_UNDERLINE_ALWAYS = 1` — If `meta_underlined` is `true`, meta tag always display an underline.
- [MetaUnderline] `META_UNDERLINE_ON_HOVER = 2` — If `meta_underlined` is `true`, meta tag display an underline when the mouse cursor is over it.
- [ImageUpdateMask] `UPDATE_TEXTURE = 1` — If this bit is set, `update_image` changes image texture.
- [ImageUpdateMask] `UPDATE_SIZE = 2` — If this bit is set, `update_image` changes image size.
- [ImageUpdateMask] `UPDATE_COLOR = 4` — If this bit is set, `update_image` changes image color.
- [ImageUpdateMask] `UPDATE_ALIGNMENT = 8` — If this bit is set, `update_image` changes image inline alignment.
- [ImageUpdateMask] `UPDATE_REGION = 16` — If this bit is set, `update_image` changes image texture region.
- [ImageUpdateMask] `UPDATE_PAD = 32` — If this bit is set, `update_image` changes image padding.
- [ImageUpdateMask] `UPDATE_TOOLTIP = 64` — If this bit is set, `update_image` changes image tooltip.
- [ImageUpdateMask] `UPDATE_WIDTH_UNIT = 128` — If this bit is set, `update_image` changes the units used to calculate image size.
- [ImageUnit] `IMAGE_UNIT_PIXEL = 0` — Images drawn with this unit will be in pixels.
- [ImageUnit] `IMAGE_UNIT_PERCENT = 1` — Images drawn with this unit will be in percentages of the control width.
- [ImageUnit] `IMAGE_UNIT_EM = 2` — Images drawn with this unit will be in percentages of the surrounding font size.

## Property Descriptions

### `autowrap_mode` (`int`)

If set to something other than `TextServer.AUTOWRAP_OFF`, the text gets wrapped inside the node's bounding rectangle.
			**Note:** RichTextLabels with autowrapping and `fit_content` enabled must have a custom maximum width configured to work correctly, either through the RichTextLabel's own `Control.custom_maximum_size` or as a result of a propagated maximum size from a parent Control with `Control.propagate_maximum_size` enabled.

### `autowrap_trim_flags` (`int`)

Autowrap space trimming flags. See `TextServer.BREAK_TRIM_START_EDGE_SPACES` and `TextServer.BREAK_TRIM_END_EDGE_SPACES` for more info.

### `bbcode_enabled` (`bool`)

If `true`, the label uses BBCode formatting.
			**Note:** This only affects the contents of `text`, not the tag stack.

### `context_menu_enabled` (`bool`)

If `true`, a right-click displays the context menu.

### `custom_effects` (`Array`)

The currently installed custom effects. This is an array of [RichTextEffect](class_richtexteffect.md)s.
			To add a custom effect, it's more convenient to use `install_effect`.

### `deselect_on_focus_loss_enabled` (`bool`)

If `true`, the selected text will be deselected when focus is lost.

### `drag_and_drop_selection_enabled` (`bool`)

If `true`, allow drag and drop of selected text.

### `fit_content` (`bool`)

If `true`, the label's minimum size will be automatically updated to fit its content, matching the behavior of [Label](class_label.md).
			**Note:** RichTextLabels with autowrapping and `fit_content` enabled must have a custom maximum width configured to work correctly, either through the RichTextLabel's own `Control.custom_maximum_size` or as a result of a propagated maximum size from a parent Control with `Control.propagate_maximum_size` enabled.

### `hint_underlined` (`bool`)

If `true`, the label underlines hint tags such as [code skip-lint][hint=description]{text}[/hint][/code].

### `horizontal_alignment` (`int`)

Controls the text's horizontal alignment. Supports left, center, right, and fill (also known as justify).

### `justification_flags` (`int`)

Line fill alignment rules.

### `language` (`String`)

Language code used for line-breaking and text shaping algorithms. If left empty, the current locale is used instead.

### `meta_underlined` (`bool`)

If `true`, the label underlines meta tags such as [code skip-lint]<{text}>[/code]. These tags can call a function when clicked if `meta_clicked` is connected to a function.

### `progress_bar_delay` (`int`)

The delay after which the loading progress bar is displayed, in milliseconds. Set to `-1` to disable progress bar entirely.
			**Note:** Progress bar is displayed only if `threaded` is enabled.

### `scroll_active` (`bool`)

If `true`, the scrollbar is visible. Setting this to `false` does not block scrolling completely. See `scroll_to_line`.

### `scroll_following` (`bool`)

If `true`, the window scrolls down to display new content automatically.

### `scroll_following_visible_characters` (`bool`)

If `true`, the window scrolls to display the last visible line when `visible_characters` or `visible_ratio` is changed.

### `selection_enabled` (`bool`)

If `true`, the label allows text selection.

### `shortcut_keys_enabled` (`bool`)

If `true`, shortcut keys for context menu items are enabled, even if the context menu is disabled.

### `structured_text_bidi_override` (`int`)

Set BiDi algorithm override for the structured text.

### `structured_text_bidi_override_options` (`Array`)

Set additional options for BiDi override.

### `tab_size` (`int`)

The number of spaces associated with a single tab length. Does not affect `\t` in text tags, only indent tags.

### `tab_stops` (`PackedFloat32Array`)

Aligns text to the given tab-stops.

### `text` (`String`)

The label's text in BBCode format. Is not representative of manual modifications to the internal tag stack. Erases changes made by other methods when edited.
			**Note:** If `bbcode_enabled` is `true`, it is unadvised to use the `+=` operator with `text` (e.g. `text += "some string"`) as it replaces the whole text and can cause slowdowns. It will also erase all BBCode that was added to stack using `push_*` methods. Use `append_text` for adding text instead, unless you absolutely need to close a tag that was opened in an earlier method call.

### `text_direction` (`int`)

Base text writing direction.

### `threaded` (`bool`)

If `true`, text processing is done in a background thread.

### `vertical_alignment` (`int`)

Controls the text's vertical alignment. Supports top, center, bottom, and fill.

### `visible_characters` (`int`)

The number of characters to display. If set to `-1`, all characters are displayed. This can be useful when animating the text appearing in a dialog box.
			**Note:** Setting this property updates `visible_ratio` accordingly.
			**Note:** Characters are counted as Unicode codepoints. A single visible grapheme may contain multiple codepoints (e.g. certain emoji use three codepoints). A single codepoint may contain two UTF-16 characters, which are used in C# strings.

### `visible_characters_behavior` (`int`)

The clipping behavior when `visible_characters` or `visible_ratio` is set.

### `visible_ratio` (`float`)

The fraction of characters to display, relative to the total number of characters (see `get_total_character_count`). If set to `1.0`, all characters are displayed. If set to `0.5`, only half of the characters will be displayed. This can be useful when animating the text appearing in a dialog box.
			**Note:** Setting this property updates `visible_characters` accordingly.

## Method Descriptions

### `add_hr(width: int = 90, height: int = 2, color: Color = Color(1, 1, 1, 1), alignment: int = 1, width_in_percent: bool = true, height_in_percent: bool = false)`

Adds a horizontal rule that can be used to separate content.
				If `width_in_percent` is set, `width` values are percentages of the control width instead of pixels.
				If `height_in_percent` is set, `height` values are percentages of the control width instead of pixels.

### `add_image(image: Texture2D, width: float = 0, height: float = 0, color: Color = Color(1, 1, 1, 1), inline_align: int = 5, region: Rect2 = Rect2(0, 0, 0, 0), key: Variant = null, pad: bool = false, tooltip: String = "", width_unit: int = 0, height_unit: int = 0, alt_text: String = "")`

Adds an image's opening and closing tags to the tag stack, optionally providing a `width` and `height` to resize the image, a `color` to tint the image and a `region` to only use parts of the image.
				If `width` or `height` is set to 0, the image size will be adjusted in order to keep the original aspect ratio.
				If `width` and `height` are not set, but `region` is, the region's rect will be used.
				`key` is an optional identifier, that can be used to modify the image via `update_image`.
				If `pad` is set, and the image is smaller than the size specified by `width` and `height`, the image padding is added to match the size instead of upscaling.
				Parameters `width_unit` and `height_unit` determine the units used to calculate the image width and height, respectively.
				`alt_text` is used as the image description for assistive apps.

### `add_text(text: String)`

Adds raw non-BBCode-parsed text to the tag stack.

### `append_text(bbcode: String)`

Parses `bbcode` and adds tags to the tag stack as needed.
				**Note:** Using this method, you can't close a tag that was opened in a previous `append_text` call. This is done to improve performance, especially when updating large RichTextLabels since rebuilding the whole BBCode every time would be slower. If you absolutely need to close a tag in a future method call, append the `text` instead of using `append_text`.

### `clear()`

Clears the tag stack, causing the label to display nothing.
				**Note:** This method does not affect `text`, and its contents will show again if the label is redrawn. However, setting `text` to an empty [String](class_string.md) also clears the stack.

### `deselect()`

Clears the current selection.

### `get_character_line(character: int)`

Returns the line number of the character position provided. Line and character numbers are both zero-indexed.
				**Note:** If `threaded` is enabled, this method returns a value for the loaded part of the document. Use `is_finished` or `finished` to determine whether document is fully loaded.

### `get_character_paragraph(character: int)`

Returns the paragraph number of the character position provided. Paragraph and character numbers are both zero-indexed.
				**Note:** If `threaded` is enabled, this method returns a value for the loaded part of the document. Use `is_finished` or `finished` to determine whether document is fully loaded.

### `get_content_height() const`

Returns the height of the content.
				**Note:** This method always returns the full content size, and is not affected by `visible_ratio` and `visible_characters`. To get the visible content size, use `get_visible_content_rect`.
				**Note:** If `threaded` is enabled, this method returns a value for the loaded part of the document. Use `is_finished` or `finished` to determine whether document is fully loaded.

### `get_content_width() const`

Returns the width of the content.
				**Note:** This method always returns the full content size, and is not affected by `visible_ratio` and `visible_characters`. To get the visible content size, use `get_visible_content_rect`.
				**Note:** If `threaded` is enabled, this method returns a value for the loaded part of the document. Use `is_finished` or `finished` to determine whether document is fully loaded.

### `get_line_count() const`

Returns the total number of lines in the text. Wrapped text is counted as multiple lines.
				**Note:** If `threaded` is enabled, this method returns a value for the loaded part of the document. Use `is_finished` or `finished` to determine whether document is fully loaded.

### `get_line_height(line: int) const`

Returns the height of the line found at the provided index.
				**Note:** If `threaded` is enabled, this method returns a value for the loaded part of the document. Use `is_finished` or `finished` to determine whether the document is fully loaded.

### `get_line_offset(line: int)`

Returns the vertical offset of the line found at the provided index.
				**Note:** If `threaded` is enabled, this method returns a value for the loaded part of the document. Use `is_finished` or `finished` to determine whether document is fully loaded.

### `get_line_range(line: int)`

Returns the indexes of the first and last visible characters for the given `line`, as a [Vector2i](class_vector2i.md).
				**Note:** If `visible_characters_behavior` is set to `TextServer.VC_CHARS_BEFORE_SHAPING` only visible wrapped lines are counted.
				**Note:** If `threaded` is enabled, this method returns a value for the loaded part of the document. Use `is_finished` or `finished` to determine whether document is fully loaded.

### `get_line_width(line: int) const`

Returns the width of the line found at the provided index.
				**Note:** If `threaded` is enabled, this method returns a value for the loaded part of the document. Use `is_finished` or `finished` to determine whether the document is fully loaded.

### `get_menu() const`

Returns the [PopupMenu](class_popupmenu.md) of this [RichTextLabel](class_richtextlabel.md). By default, this menu is displayed when right-clicking on the [RichTextLabel](class_richtextlabel.md).
				You can add custom menu items or remove standard ones. Make sure your IDs don't conflict with the standard ones (see `MenuItems`). For example:
				

```gdscript
func _ready():
					var menu = get_menu()
					# Remove "Select All" item.
					menu.remove_item(MENU_SELECT_ALL)
					# Add custom items.
					menu.add_separator()
					menu.add_item("Duplicate Text", MENU_MAX + 1)
					# Connect callback.
					menu.id_pressed.connect(_on_item_pressed)

				func _on_item_pressed(id):
					if id == MENU_MAX + 1:
						add_text("\n" + get_parsed_text())
```

				
```csharp
public override void _Ready()
				{
					var menu = GetMenu();
					// Remove "Select All" item.
					menu.RemoveItem(RichTextLabel.MenuItems.SelectAll);
					// Add custom items.
					menu.AddSeparator();
					menu.AddItem("Duplicate Text", RichTextLabel.MenuItems.Max + 1);
					// Add event handler.
					menu.IdPressed += OnItemPressed;
				}

				public void OnItemPressed(int id)
				{
					if (id == TextEdit.MenuItems.Max + 1)
					{
						AddText("\n" + GetParsedText());
					}
				}
```

				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `Window.visible` property.

### `get_paragraph_count() const`

Returns the total number of paragraphs (newlines or `p` tags in the tag stack's text tags). Considers wrapped text as one paragraph.

### `get_paragraph_offset(paragraph: int)`

Returns the vertical offset of the paragraph found at the provided index.
				**Note:** If `threaded` is enabled, this method returns a value for the loaded part of the document. Use `is_finished` or `finished` to determine whether document is fully loaded.

### `get_parsed_text() const`

Returns the text without BBCode mark-up.

### `get_selected_text() const`

Returns the current selection text. Does not include BBCodes.

### `get_selection_from() const`

Returns the current selection first character index if a selection is active, `-1` otherwise. Does not include BBCodes.

### `get_selection_line_offset() const`

Returns the current selection vertical line offset if a selection is active, `-1.0` otherwise.

### `get_selection_to() const`

Returns the current selection last character index if a selection is active, `-1` otherwise. Does not include BBCodes.

### `get_total_character_count() const`

Returns the total number of characters from text tags. Does not include BBCodes.

### `get_v_scroll_bar()`

Returns the vertical scrollbar.
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `CanvasItem.visible` property.

### `get_visible_content_rect() const`

Returns the bounding rectangle of the visible content.
				**Note:** This method returns a correct value only after the label has been drawn.
				

```gdscript
extends RichTextLabel

				@export var background_panel: Panel

				func _ready():
					await draw
					background_panel.position = get_visible_content_rect().position
					background_panel.size = get_visible_content_rect().size
```

				
```csharp
public partial class TestLabel : RichTextLabel
				{
					`Export`
					public Panel BackgroundPanel { get; set; }

					public override async void _Ready()
					{
						await ToSignal(this, Control.SignalName.Draw);
						BackgroundGPanel.Position = GetVisibleContentRect().Position;
						BackgroundPanel.Size = GetVisibleContentRect().Size;
					}
				}
```

### `get_visible_line_count() const`

Returns the number of visible lines.
				**Note:** This method returns a correct value only after the label has been drawn.
				**Note:** If `threaded` is enabled, this method returns a value for the loaded part of the document. Use `is_finished` or `finished` to determine whether document is fully loaded.

### `get_visible_paragraph_count() const`

Returns the number of visible paragraphs. A paragraph is considered visible if at least one of its lines is visible.
				**Note:** This method returns a correct value only after the label has been drawn.
				**Note:** If `threaded` is enabled, this method returns a value for the loaded part of the document. Use `is_finished` or `finished` to determine whether document is fully loaded.

### `install_effect(effect: Variant)`

Installs a custom effect. This can also be done in the Inspector through the `custom_effects` property. `effect` should be a valid [RichTextEffect](class_richtexteffect.md).
				**Example:** With the following script extending from [RichTextEffect](class_richtexteffect.md):
				
# effect.gd
				class_name MyCustomEffect
				extends RichTextEffect

				var bbcode = "my_custom_effect"

				# ...

				The above effect can be installed in [RichTextLabel](class_richtextlabel.md) from a script:
				
# rich_text_label.gd
				extends RichTextLabel

				func _ready():
					install_effect(MyCustomEffect.new())

					# Alternatively, if not using `class_name` in the script that extends RichTextEffect:
					install_effect(preload("res://effect.gd").new())

### `invalidate_paragraph(paragraph: int)`

Invalidates `paragraph` and all subsequent paragraphs cache.

### `is_finished() const`

If `threaded` is enabled, returns `true` if the background thread has finished text processing, otherwise always return `true`.

### `is_menu_visible() const`

Returns whether the menu is visible. Use this instead of `get_menu().visible` to improve performance (so the creation of the menu is avoided).

### `is_ready() const`

If `threaded` is enabled, returns `true` if the background thread has finished text processing, otherwise always return `true`.

### `menu_option(option: int)`

Executes a given action as defined in the `MenuItems` enum.

### `newline()`

Adds a newline tag to the tag stack.

### `parse_bbcode(bbcode: String)`

The assignment version of `append_text`. Clears the tag stack and inserts the new content.

### `parse_expressions_for_values(expressions: PackedStringArray)`

Parses BBCode parameter `expressions` into a dictionary.

### `pop()`

Terminates the current tag. Use after `push_*` methods to close BBCodes manually. Does not need to follow `add_*` methods.

### `pop_all()`

Terminates all tags opened by `push_*` methods.

### `pop_context()`

Terminates tags opened after the last `push_context` call (including context marker), or all tags if there's no context marker on the stack.

### `push_bgcolor(bgcolor: Color)`

Adds a [code skip-lint]`bgcolor`[/code] tag to the tag stack.
				**Note:** The background color has padding applied by default, which is controlled using `text_highlight_h_padding` and `text_highlight_v_padding`. This can lead to overlapping highlights if background colors are placed on neighboring lines/columns, so consider setting those theme items to `0` if you want to avoid this.

### `push_bold()`

Adds a [code skip-lint]`font`[/code] tag with a bold font to the tag stack. This is the same as adding a [code skip-lint]`b`[/code] tag if not currently in a [code skip-lint]`i`[/code] tag.

### `push_bold_italics()`

Adds a [code skip-lint]`font`[/code] tag with a bold italics font to the tag stack.

### `push_cell()`

Adds a [code skip-lint]`cell`[/code] tag to the tag stack. Must be inside a [code skip-lint]`table`[/code] tag. See `push_table` for details. Use `set_table_column_expand` to set column expansion ratio, `set_cell_border_color` to set cell border, `set_cell_row_background_color` to set cell background, `set_cell_size_override` to override cell size, and `set_cell_padding` to set padding.

### `push_color(color: Color)`

Adds a [code skip-lint]`color`[/code] tag to the tag stack.

### `push_context()`

Adds a context marker to the tag stack. See `pop_context`.

### `push_customfx(effect: RichTextEffect, env: Dictionary)`

Adds a custom effect tag to the tag stack. The effect does not need to be in `custom_effects`. The environment is directly passed to the effect.

### `push_dropcap(string: String, font: Font, size: int, dropcap_margins: Rect2 = Rect2(0, 0, 0, 0), color: Color = Color(1, 1, 1, 1), outline_size: int = 0, outline_color: Color = Color(0, 0, 0, 0))`

Adds a [code skip-lint]`dropcap`[/code] tag to the tag stack. Drop cap (dropped capital) is a decorative element at the beginning of a paragraph that is larger than the rest of the text.

### `push_fgcolor(fgcolor: Color)`

Adds a [code skip-lint]`fgcolor`[/code] tag to the tag stack.
				**Note:** The foreground color has padding applied by default, which is controlled using `text_highlight_h_padding` and `text_highlight_v_padding`. This can lead to overlapping highlights if foreground colors are placed on neighboring lines/columns, so consider setting those theme items to `0` if you want to avoid this.

### `push_font(font: Font, font_size: int = 0)`

Adds a [code skip-lint]`font`[/code] tag to the tag stack. Overrides default fonts for its duration.
				Passing `0` to `font_size` will use the existing default font size.

### `push_font_size(font_size: int)`

Adds a [code skip-lint]`font_size`[/code] tag to the tag stack. Overrides default font size for its duration.

### `push_hint(description: String)`

Adds a [code skip-lint]`hint`[/code] tag to the tag stack. Same as BBCode [code skip-lint][hint=something]{text}[/hint][/code].

### `push_indent(level: int)`

Adds an [code skip-lint]`indent`[/code] tag to the tag stack. Multiplies `level` by current `tab_size` to determine new margin length.

### `push_italics()`

Adds a [code skip-lint]`font`[/code] tag with an italics font to the tag stack. This is the same as adding an [code skip-lint]`i`[/code] tag if not currently in a [code skip-lint]`b`[/code] tag.

### `push_language(language: String)`

Adds language code used for text shaping algorithm and Open-Type font features.

### `push_list(level: int, type: int, capitalize: bool, bullet: String = "•")`

Adds [code skip-lint]`ol`[/code] or [code skip-lint]`ul`[/code] tag to the tag stack. Multiplies `level` by current `tab_size` to determine new margin length.

### `push_meta(data: Variant, underline_mode: int = 1, tooltip: String = "")`

Adds a meta tag to the tag stack. Similar to the BBCode [code skip-lint][{text}](something)[/code], but supports non-[String](class_string.md) metadata types.
				If `meta_underlined` is `true`, meta tags display an underline. This behavior can be customized with `underline_mode`.
				**Note:** Meta tags do nothing by default when clicked. To assign behavior when clicked, connect `meta_clicked` to a function that is called when the meta tag is clicked.

### `push_mono()`

Adds a [code skip-lint]`font`[/code] tag with a monospace font to the tag stack.

### `push_normal()`

Adds a [code skip-lint]`font`[/code] tag with a normal font to the tag stack.

### `push_outline_color(color: Color)`

Adds a [code skip-lint]`outline_color`[/code] tag to the tag stack. Adds text outline for its duration.

### `push_outline_size(outline_size: int)`

Adds a [code skip-lint]`outline_size`[/code] tag to the tag stack. Overrides default text outline size for its duration.

### `push_paragraph(alignment: int, base_direction: int = 0, language: String = "", st_parser: int = 0, justification_flags: int = 163, tab_stops: PackedFloat32Array = PackedFloat32Array())`

Adds a [code skip-lint]`p`[/code] tag to the tag stack.

### `push_strikethrough(color: Color = Color(0, 0, 0, 0))`

Adds a [code skip-lint]`s`[/code] tag to the tag stack. If `color`'s alpha value is `0.0`, the current font's color with its alpha multiplied by `strikethrough_alpha` is used.

### `push_table(columns: int, inline_align: int = 0, align_to_row: int = -1, name: String = "")`

Adds a [code skip-lint][table=columns,inline_align][/code] tag to the tag stack. Use `set_table_column_expand` to set column expansion ratio. Use `push_cell` to add cells. `name` is used as the table name for assistive apps.

### `push_underline(color: Color = Color(0, 0, 0, 0))`

Adds a [code skip-lint]`u`[/code] tag to the tag stack. If `color`'s alpha value is `0.0`, the current font's color with its alpha multiplied by `underline_alpha` is used.

### `reload_effects()`

Reloads custom effects. Useful when `custom_effects` is modified manually.

### `remove_paragraph(paragraph: int, no_invalidate: bool = false)`

Removes a paragraph of content from the label. Returns `true` if the paragraph exists.
				The `paragraph` argument is the index of the paragraph to remove, it can take values in the interval `[0, get_paragraph_count() - 1]`.
				If `no_invalidate` is set to `true`, cache for the subsequent paragraphs is not invalidated. Use it for faster updates if deleted paragraph is fully self-contained (have no unclosed tags), or this call is part of the complex edit operation and `invalidate_paragraph` will be called at the end of operation.

### `scroll_to_line(line: int)`

Scrolls the window's top line to match `line`.

### `scroll_to_paragraph(paragraph: int)`

Scrolls the window's top line to match first line of the `paragraph`.

### `scroll_to_selection()`

Scrolls to the beginning of the current selection.

### `select_all()`

Select all the text.
				If `selection_enabled` is `false`, no selection will occur.

### `set_cell_border_color(color: Color)`

Sets color of a table cell border.

### `set_cell_padding(padding: Rect2)`

Sets inner padding of a table cell.

### `set_cell_row_background_color(odd_row_bg: Color, even_row_bg: Color)`

Sets color of a table cell. Separate colors for alternating rows can be specified.

### `set_cell_size_override(min_size: Vector2, max_size: Vector2)`

Sets minimum and maximum size overrides for a table cell.

### `set_table_column_expand(column: int, expand: bool, ratio: int = 1, shrink: bool = true)`

Edits the selected column's expansion options. If `expand` is `true`, the column expands in proportion to its expansion ratio versus the other columns' ratios.
				For example, 2 columns with ratios 3 and 4 plus 70 pixels in available width would expand 30 and 40 pixels, respectively.
				If `expand` is `false`, the column will not contribute to the total ratio.

### `set_table_column_name(column: int, name: String)`

Sets table column name for assistive apps.

### `update_image(key: Variant, mask: int, image: Texture2D, width: float = 0, height: float = 0, color: Color = Color(1, 1, 1, 1), inline_align: int = 5, region: Rect2 = Rect2(0, 0, 0, 0), pad: bool = false, tooltip: String = "", width_unit: int = 0, height_unit: int = 0)`

Updates the existing images with the key `key`. Only properties specified by `mask` bits are updated. See `add_image`.

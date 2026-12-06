# CodeHighlighter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SyntaxHighlighter](class_syntaxhighlighter.md)

**A syntax highlighter intended for code.**

## Description

By adjusting various properties of this resource, you can change the colors of strings, comments, numbers, and other text patterns inside a [TextEdit](class_textedit.md) control.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Dictionary](class_dictionary.md) | `color_regions` | `{}` |
| [Color](class_color.md) | `function_color` | `Color(0, 0, 0, 1)` |
| [Dictionary](class_dictionary.md) | `keyword_colors` | `{}` |
| [Dictionary](class_dictionary.md) | `member_keyword_colors` | `{}` |
| [Color](class_color.md) | `member_variable_color` | `Color(0, 0, 0, 1)` |
| [Color](class_color.md) | `number_color` | `Color(0, 0, 0, 1)` |
| [Color](class_color.md) | `symbol_color` | `Color(0, 0, 0, 1)` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_color_region(start_key: String, end_key: String, color: Color, line_only: bool = false)` |
| `void` | `add_keyword_color(keyword: String, color: Color)` |
| `void` | `add_member_keyword_color(member_keyword: String, color: Color)` |
| `void` | `clear_color_regions()` |
| `void` | `clear_keyword_colors()` |
| `void` | `clear_member_keyword_colors()` |
| [Color](class_color.md) | `get_keyword_color(keyword: String) const` |
| [Color](class_color.md) | `get_member_keyword_color(member_keyword: String) const` |
| [bool](class_bool.md) | `has_color_region(start_key: String) const` |
| [bool](class_bool.md) | `has_keyword_color(keyword: String) const` |
| [bool](class_bool.md) | `has_member_keyword_color(member_keyword: String) const` |
| `void` | `remove_color_region(start_key: String)` |
| `void` | `remove_keyword_color(keyword: String)` |
| `void` | `remove_member_keyword_color(member_keyword: String)` |

## Property Descriptions

### `color_regions` (`Dictionary`)

Sets the color regions. All existing regions will be removed. The [Dictionary](class_dictionary.md) key is the region start and end key, separated by a space. The value is the region color.

### `function_color` (`Color`)

Sets color for functions. A function is a non-keyword string followed by a '('.

### `keyword_colors` (`Dictionary`)

Sets the keyword colors. All existing keywords will be removed. The [Dictionary](class_dictionary.md) key is the keyword. The value is the keyword color.

### `member_keyword_colors` (`Dictionary`)

Sets the member keyword colors. All existing member keyword will be removed. The [Dictionary](class_dictionary.md) key is the member keyword. The value is the member keyword color.

### `member_variable_color` (`Color`)

Sets color for member variables. A member variable is non-keyword, non-function string proceeded with a '.'.

### `number_color` (`Color`)

Sets the color for numbers.

### `symbol_color` (`Color`)

Sets the color for symbols.

## Method Descriptions

### `add_color_region(start_key: String, end_key: String, color: Color, line_only: bool = false)`

Adds a color region (such as for comments or strings) from `start_key` to `end_key`. Both keys should be symbols, and `start_key` must not be shared with other delimiters.
				If `line_only` is `true` or `end_key` is an empty [String](class_string.md), the region does not carry over to the next line.

### `add_keyword_color(keyword: String, color: Color)`

Sets the color for a keyword.
				The keyword cannot contain any symbols except '_'.

### `add_member_keyword_color(member_keyword: String, color: Color)`

Sets the color for a member keyword.
				The member keyword cannot contain any symbols except '_'.
				It will not be highlighted if preceded by a '.'.

### `clear_color_regions()`

Removes all color regions.

### `clear_keyword_colors()`

Removes all keywords.

### `clear_member_keyword_colors()`

Removes all member keywords.

### `get_keyword_color(keyword: String) const`

Returns the color for a keyword.

### `get_member_keyword_color(member_keyword: String) const`

Returns the color for a member keyword.

### `has_color_region(start_key: String) const`

Returns `true` if the start key exists, else `false`.

### `has_keyword_color(keyword: String) const`

Returns `true` if the keyword exists, else `false`.

### `has_member_keyword_color(member_keyword: String) const`

Returns `true` if the member keyword exists, else `false`.

### `remove_color_region(start_key: String)`

Removes the color region that uses that start key.

### `remove_keyword_color(keyword: String)`

Removes the keyword.

### `remove_member_keyword_color(member_keyword: String)`

Removes the member keyword.

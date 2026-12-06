# SyntaxHighlighter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Base class for syntax highlighters. Provides syntax highlighting data to a [TextEdit](class_textedit.md).**

## Description

Base class for syntax highlighters. Provides syntax highlighting data to a [TextEdit](class_textedit.md). The associated [TextEdit](class_textedit.md) will call into the [SyntaxHighlighter](class_syntaxhighlighter.md) on an as-needed basis.
		**Note:** A [SyntaxHighlighter](class_syntaxhighlighter.md) instance should not be used across multiple [TextEdit](class_textedit.md) nodes.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_clear_highlighting_cache() virtual` |
| [Dictionary](class_dictionary.md) | `_get_line_syntax_highlighting(line: int) virtual const` |
| `void` | `_update_cache() virtual` |
| `void` | `clear_highlighting_cache()` |
| [Dictionary](class_dictionary.md) | `get_line_syntax_highlighting(line: int)` |
| [TextEdit](class_textedit.md) | `get_text_edit() const` |
| `void` | `update_cache()` |

## Method Descriptions

### `_clear_highlighting_cache() virtual`

Virtual method which can be overridden to clear any local caches.

### `_get_line_syntax_highlighting(line: int) virtual const`

Virtual method which can be overridden to return syntax highlighting data.
				See `get_line_syntax_highlighting` for more details.

### `_update_cache() virtual`

Virtual method which can be overridden to update any local caches.

### `clear_highlighting_cache()`

Clears all cached syntax highlighting data.
				Then calls overridable method `_clear_highlighting_cache`.

### `get_line_syntax_highlighting(line: int)`

Returns the syntax highlighting data for the line at index `line`. If the line is not cached, calls `_get_line_syntax_highlighting` first to calculate the data.
				Each entry is a column number containing a nested [Dictionary](class_dictionary.md). The column number denotes the start of a region, the region will end if another region is found, or at the end of the line. The nested [Dictionary](class_dictionary.md) contains the data for that region. Currently only the key `"color"` is supported.
				**Example:** Possible return value. This means columns `0` to `4` should be red, and columns `5` to the end of the line should be green:
				
{
					0: {
						"color": Color(1, 0, 0)
					},
					5: {
						"color": Color(0, 1, 0)
					}
				}

### `get_text_edit() const`

Returns the associated [TextEdit](class_textedit.md) node.

### `update_cache()`

Clears then updates the [SyntaxHighlighter](class_syntaxhighlighter.md) caches. Override `_update_cache` for a callback.
				**Note:** This is called automatically when the associated [TextEdit](class_textedit.md) node, updates its own cache.

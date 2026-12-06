# ScriptEditorBase

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VBoxContainer](class_vboxcontainer.md)

**Base editor for editing scripts in the [ScriptEditor](class_scripteditor.md).**

## Description

Base editor for editing scripts in the [ScriptEditor](class_scripteditor.md). This does not include documentation items.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_syntax_highlighter(highlighter: EditorSyntaxHighlighter)` |
| [Control](class_control.md) | `get_base_editor() const` |

## Signals

- **`edited_script_changed()`** — Emitted after script validation.
- **`go_to_help(what: String)`** — Emitted when the user requests a specific documentation page.
- **`go_to_method(script: Object, method: String)`** — Emitted when the user requests to view a specific method of a script, similar to `request_open_script_at_line`.
- **`name_changed()`** — Emitted after script validation or when the edited resource has changed.
- **`replace_in_files_requested(text: String)`** — Emitted when the user request to find and replace text in the file system.
- **`request_help(topic: String)`** — Emitted when the user requests contextual help.
- **`request_open_script_at_line(script: Object, line: int)`** — Emitted when the user requests to view a specific line of a script, similar to `go_to_method`.
- **`request_save_history()`** — Emitted when the user contextual goto and the item is in the same script.
- **`request_save_previous_state(state: Dictionary)`** — Emitted when the user changes current script or moves caret by 10 or more columns within the same script.
- **`search_in_files_requested(text: String)`** — Emitted when the user request to search text in the file system.

## Method Descriptions

### `add_syntax_highlighter(highlighter: EditorSyntaxHighlighter)`

Adds an [EditorSyntaxHighlighter](class_editorsyntaxhighlighter.md) to the open script.

### `get_base_editor() const`

Returns the underlying [Control](class_control.md) used for editing scripts. For text scripts, this is a [CodeEdit](class_codeedit.md).

# EditorSyntaxHighlighter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SyntaxHighlighter](class_syntaxhighlighter.md)

**Base class for [SyntaxHighlighter](class_syntaxhighlighter.md) used by the [ScriptEditor](class_scripteditor.md).**

## Description

Base class that all [SyntaxHighlighter](class_syntaxhighlighter.md)s used by the [ScriptEditor](class_scripteditor.md) extend from.
		Add a syntax highlighter to an individual script by calling `ScriptEditorBase.add_syntax_highlighter`. To apply to all scripts on open, call `ScriptEditor.register_syntax_highlighter`.

## Methods

| Return | Signature |
| :--- | :--- |
| [EditorSyntaxHighlighter](class_editorsyntaxhighlighter.md) | `_create() virtual const` |
| [String](class_string.md) | `_get_name() virtual const` |
| [PackedStringArray](class_packedstringarray.md) | `_get_supported_languages() virtual const` |

## Method Descriptions

### `_create() virtual const`

Virtual method which creates a new instance of the syntax highlighter.

### `_get_name() virtual const`

Virtual method which can be overridden to return the syntax highlighter name.

### `_get_supported_languages() virtual const`

Virtual method which can be overridden to return the supported language names.

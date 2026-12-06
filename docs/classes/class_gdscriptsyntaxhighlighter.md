# GDScriptSyntaxHighlighter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [EditorSyntaxHighlighter](class_editorsyntaxhighlighter.md)

**A GDScript syntax highlighter that can be used with [TextEdit](class_textedit.md) and [CodeEdit](class_codeedit.md) nodes.**

## Description

**Note:** This class can only be used for editor plugins because it relies on editor settings.
		

```gdscript
var code_preview = TextEdit.new()
		var highlighter = GDScriptSyntaxHighlighter.new()
		code_preview.syntax_highlighter = highlighter
```

		
```csharp
var codePreview = new TextEdit();
		var highlighter = new GDScriptSyntaxHighlighter();
		codePreview.SyntaxHighlighter = highlighter;
```

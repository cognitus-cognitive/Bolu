# GDScriptTextDocument

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Document related language server functionality.**

## Description

Provides language server functionality related to documents.

## Methods

| Return | Signature |
| :--- | :--- |
| [Array](class_array.md) | `codeLens(params: Dictionary)` |
| [Array](class_array.md) | `colorPresentation(params: Dictionary)` |
| [Array](class_array.md) | `completion(params: Dictionary)` |
| [Variant](class_variant.md) | `declaration(params: Dictionary)` |
| [Array](class_array.md) | `definition(params: Dictionary)` |
| `void` | `didChange(params: Variant)` |
| `void` | `didClose(params: Variant)` |
| `void` | `didOpen(params: Variant)` |
| `void` | `didSave(params: Variant)` |
| [Array](class_array.md) | `documentLink(params: Dictionary)` |
| [Array](class_array.md) | `documentSymbol(params: Dictionary)` |
| [Array](class_array.md) | `foldingRange(params: Dictionary)` |
| [Variant](class_variant.md) | `hover(params: Dictionary)` |
| [Variant](class_variant.md) | `nativeSymbol(params: Dictionary)` |
| [Variant](class_variant.md) | `prepareRename(params: Dictionary)` |
| [Array](class_array.md) | `references(params: Dictionary)` |
| [Dictionary](class_dictionary.md) | `rename(params: Dictionary)` |
| [Dictionary](class_dictionary.md) | `resolve(params: Dictionary)` |
| `void` | `show_native_symbol_in_editor(symbol_id: String)` |
| [Variant](class_variant.md) | `signatureHelp(params: Dictionary)` |
| `void` | `willSaveWaitUntil(params: Variant)` |

## Method Descriptions

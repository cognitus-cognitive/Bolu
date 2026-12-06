# GDScriptLanguageProtocol

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [JSONRPC](class_jsonrpc.md)

**GDScript language server.**

## Description

Provides access to certain features that are implemented in the language server.
		**Note:** This class is not a language server client that can be used to access LSP functionality. It only provides access to a limited set of features that is implemented using the same technical foundation as the language server.

## Methods

| Return | Signature |
| :--- | :--- |
| [GDScriptTextDocument](class_gdscripttextdocument.md) | `get_text_document()` |
| [GDScriptWorkspace](class_gdscriptworkspace.md) | `get_workspace()` |
| [Variant](class_variant.md) | `initialize(params: Dictionary)` |
| `void` | `initialized(params: Variant)` |
| [bool](class_bool.md) | `is_initialized() const` |
| [bool](class_bool.md) | `is_smart_resolve_enabled() const` |
| `void` | `notify_client(method: String, params: Variant = null, client_id: int = -1)` |
| [int](class_int.md) | `on_client_connected()` |
| `void` | `on_client_disconnected(client_id: int)` |

## Method Descriptions

### `get_text_document()`

Returns the language server's [GDScriptTextDocument](class_gdscripttextdocument.md) instance.

### `get_workspace()`

Returns the language server's [GDScriptWorkspace](class_gdscriptworkspace.md) instance.

### `is_initialized() const`

Returns `true` if the language server was initialized by a language server client, `false` otherwise.

### `is_smart_resolve_enabled() const`

Returns `true` if the language server is providing the smart resolve feature, `false` otherwise. The feature can be configured through the editor settings.

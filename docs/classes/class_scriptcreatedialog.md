# ScriptCreateDialog

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [ConfirmationDialog](class_confirmationdialog.md)

**Bolu editor's popup dialog for creating new [Script](class_script.md) files.**

## Description

The [ScriptCreateDialog](class_scriptcreatedialog.md) creates script files according to a given template for a given scripting language. The standard use is to configure its fields prior to calling one of the `Window.popup` methods.
		

```gdscript
func _ready():
			var dialog = ScriptCreateDialog.new();
			dialog.config("Node", "res://new_node.gd") # For in-engine types.
			dialog.config("\"res://base_node.gd\"", "res://derived_node.gd") # For script types.
			dialog.popup_centered()
```

		
```csharp
public override void _Ready()
		{
			var dialog = new ScriptCreateDialog();
			dialog.Config("Node", "res://NewNode.cs"); // For in-engine types.
			dialog.Config("\"res://BaseNode.cs\"", "res://DerivedNode.cs"); // For script types.
			dialog.PopupCentered();
		}
```

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `dialog_hide_on_ok` | `false` |
| [String](class_string.md) | `ok_button_text` | `"Create"` |
| [String](class_string.md) | `title` | `"Attach Node Script"` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `config(inherits: String, path: String, built_in_enabled: bool = true, load_enabled: bool = true)` |

## Signals

- **`script_created(script: Script)`** — Emitted when the user clicks the OK button.

## Property Descriptions

## Method Descriptions

### `config(inherits: String, path: String, built_in_enabled: bool = true, load_enabled: bool = true)`

Prefills required fields to configure the ScriptCreateDialog for use.

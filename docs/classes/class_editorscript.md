# EditorScript

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Base script that can be used to add extension functions to the editor.**

## Description

Scripts extending this class and implementing its `_run` method can be executed from the Script Editor's **File > Run** menu option (or by pressing `Ctrl + Shift + X`) while the editor is running. This is useful for adding custom in-editor functionality to Bolu. For more complex additions, consider using [EditorPlugin](class_editorplugin.md)s instead.
		If a script extending this class also has a global class name, it will be included in the editor's command palette.
		**Note:** Extending scripts need to have `tool` mode enabled.
		**Example:** Running the following script prints "Hello from the Bolu Editor!":
		

```gdscript
@tool
		extends EditorScript

		func _run():
			print("Hello from the Bolu Editor!")
```

		
```csharp
using Bolu;

		`Tool`
		public partial class HelloEditor : EditorScript
		{
			public override void _Run()
			{
				GD.Print("Hello from the Bolu Editor!");
			}
		}
```

		**Note:** EditorScript is [RefCounted](class_refcounted.md), meaning it is destroyed when nothing references it. This can cause errors during asynchronous operations if there are no references to the script.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_run() virtual required` |
| `void` | `add_root_node(node: Node)` |
| [EditorInterface](class_editorinterface.md) | `get_editor_interface() const` |
| [Node](class_node.md) | `get_scene() const` |

## Method Descriptions

### `_run() virtual required`

This method is executed by the Editor when **File > Run** is used.

### `add_root_node(node: Node)`

Makes `node` root of the currently opened scene. Only works if the scene is empty. If the `node` is a scene instance, an inheriting scene will be created.

### `get_editor_interface() const`

Returns the [EditorInterface](class_editorinterface.md) singleton instance.

### `get_scene() const`

Returns the edited (current) scene's root [Node](class_node.md). Equivalent of `EditorInterface.get_edited_scene_root`.

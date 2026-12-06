# EditorScriptPicker

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [EditorResourcePicker](class_editorresourcepicker.md)

**Bolu editor's control for selecting the `script` property of a [Node](class_node.md).**

## Description

Similar to [EditorResourcePicker](class_editorresourcepicker.md) this [Control](class_control.md) node is used in the editor's Inspector dock, but only to edit the `script` property of a [Node](class_node.md). Default options for creating new resources of all possible subtypes are replaced with dedicated buttons that open the "Attach Node Script" dialog. Can be used with [EditorInspectorPlugin](class_editorinspectorplugin.md) to recreate the same behavior.
		**Note:** You must set the `script_owner` for the custom context menu items to work.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Node](class_node.md) | `script_owner` | `—` |

## Property Descriptions

### `script_owner` (`Node`)

The owner [Node](class_node.md) of the script property that holds the edited resource.

# EditorFileDialog

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [FileDialog](class_filedialog.md)

**A modified version of [FileDialog](class_filedialog.md) used by the editor.**

## Description

[EditorFileDialog](class_editorfiledialog.md) is a [FileDialog](class_filedialog.md) tweaked to work in the editor. It automatically handles favorite and recent directory lists, and synchronizes some properties with their corresponding editor settings.
		[EditorFileDialog](class_editorfiledialog.md) will automatically show a native dialog based on the `EditorSettings.interface/editor/appearance/use_native_file_dialogs` editor setting and ignores `FileDialog.use_native_dialog`.
		**Note:** [EditorFileDialog](class_editorfiledialog.md) is invisible by default. To make it visible, call one of the `popup_*` methods from [Window](class_window.md) on the node, such as `Window.popup_centered_clamped`.
		**Note:** On Linux and macOS, sandboxed apps always use native dialogs to access the host file system.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `disable_overwrite_warning` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_side_menu(menu: Control, title: String = "")` |

## Property Descriptions

### `disable_overwrite_warning` (`bool`)

If `true`, the [EditorFileDialog](class_editorfiledialog.md) will not warn the user before overwriting files.

## Method Descriptions

### `add_side_menu(menu: Control, title: String = "")`

This method is kept for compatibility and does nothing. As an alternative, you can display another dialog after showing the file dialog.

# EditorExportPreset

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Export preset configuration.**

## Description

Represents the configuration of an export preset, as created by the editor's export dialog. An [EditorExportPreset](class_editorexportpreset.md) instance is intended to be used a read-only configuration passed to the [EditorExportPlatform](class_editorexportplatform.md) methods when exporting the project.

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `are_advanced_options_enabled() const` |
| [String](class_string.md) | `get_custom_features() const` |
| [Dictionary](class_dictionary.md) | `get_customized_files() const` |
| [int](class_int.md) | `get_customized_files_count() const` |
| [bool](class_bool.md) | `get_encrypt_directory() const` |
| [bool](class_bool.md) | `get_encrypt_pck() const` |
| [String](class_string.md) | `get_encryption_ex_filter() const` |
| [String](class_string.md) | `get_encryption_in_filter() const` |
| [String](class_string.md) | `get_encryption_key() const` |
| [String](class_string.md) | `get_exclude_filter() const` |
| [int](class_int.md) | `get_export_filter() const` |
| [String](class_string.md) | `get_export_path() const` |
| [int](class_int.md) | `get_file_export_mode(path: String, default: int = 0) const` |
| [PackedStringArray](class_packedstringarray.md) | `get_files_to_export() const` |
| [String](class_string.md) | `get_include_filter() const` |
| [Variant](class_variant.md) | `get_or_env(name: StringName, env_var: String) const` |
| [PackedStringArray](class_packedstringarray.md) | `get_patches() const` |
| [String](class_string.md) | `get_preset_name() const` |
| [Variant](class_variant.md) | `get_project_setting(name: StringName)` |
| [int](class_int.md) | `get_script_export_mode() const` |
| [String](class_string.md) | `get_version(name: StringName, windows_version: bool) const` |
| [bool](class_bool.md) | `has(property: StringName) const` |
| [bool](class_bool.md) | `has_export_file(path: String)` |
| [bool](class_bool.md) | `is_dedicated_server() const` |
| [bool](class_bool.md) | `is_runnable() const` |

## Enumerations & Constants

- [ExportFilter] `EXPORT_ALL_RESOURCES = 0`
- [ExportFilter] `EXPORT_SELECTED_SCENES = 1`
- [ExportFilter] `EXPORT_SELECTED_RESOURCES = 2`
- [ExportFilter] `EXCLUDE_SELECTED_RESOURCES = 3`
- [ExportFilter] `EXPORT_CUSTOMIZED = 4`
- [FileExportMode] `MODE_FILE_NOT_CUSTOMIZED = 0`
- [FileExportMode] `MODE_FILE_STRIP = 1`
- [FileExportMode] `MODE_FILE_KEEP = 2`
- [FileExportMode] `MODE_FILE_REMOVE = 3`
- [ScriptExportMode] `MODE_SCRIPT_TEXT = 0`
- [ScriptExportMode] `MODE_SCRIPT_BINARY_TOKENS = 1`
- [ScriptExportMode] `MODE_SCRIPT_BINARY_TOKENS_COMPRESSED = 2`

## Method Descriptions

### `are_advanced_options_enabled() const`

Returns `true` if the "Advanced" toggle is enabled in the export dialog.

### `get_custom_features() const`

Returns a comma-separated list of custom features added to this preset, as a string. See [Feature tags](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/export/feature_tags.html) in the documentation for more information.

### `get_customized_files() const`

Returns a dictionary of files selected in the "Resources" tab of the export dialog. The dictionary's keys are file paths, and its values are the corresponding export modes: `"strip"`, `"keep"`, or `"remove"`. See also `get_file_export_mode`.

### `get_customized_files_count() const`

Returns the number of files selected in the "Resources" tab of the export dialog.

### `get_encrypt_directory() const`

Returns `true` if PCK directory encryption is enabled in the export dialog.

### `get_encrypt_pck() const`

Returns `true` if PCK encryption is enabled in the export dialog.

### `get_encryption_ex_filter() const`

Returns file filters to exclude during PCK encryption.

### `get_encryption_in_filter() const`

Returns file filters to include during PCK encryption.

### `get_encryption_key() const`

Returns PCK encryption key.

### `get_exclude_filter() const`

Returns file filters to exclude during export.

### `get_export_filter() const`

Returns export file filter mode selected in the "Resources" tab of the export dialog.

### `get_export_path() const`

Returns export target path.

### `get_file_export_mode(path: String, default: int = 0) const`

Returns file export mode for the specified file.

### `get_files_to_export() const`

Returns array of files to export.

### `get_include_filter() const`

Returns file filters to include during export.

### `get_or_env(name: StringName, env_var: String) const`

Returns export option value or value of environment variable if it is set.

### `get_patches() const`

Returns the list of packs on which to base a patch export on.

### `get_preset_name() const`

Returns this export preset's name.

### `get_project_setting(name: StringName)`

Returns the value of the setting identified by `name` using export preset feature tag overrides instead of current OS features.

### `get_script_export_mode() const`

Returns the export mode used by GDScript files. `0` for "Text", `1` for "Binary tokens", and `2` for "Compressed binary tokens (smaller files)".

### `get_version(name: StringName, windows_version: bool) const`

Returns the preset's version number, or fall back to the `ProjectSettings.application/config/version` project setting if set to an empty string.
				If `windows_version` is `true`, formats the returned version number to be compatible with Windows executable metadata.

### `has(property: StringName) const`

Returns `true` if the preset has the property named `property`.

### `has_export_file(path: String)`

Returns `true` if the file at the specified `path` will be exported.

### `is_dedicated_server() const`

Returns `true` if the dedicated server export mode is selected in the export dialog.

### `is_runnable() const`

Returns `true` if the "Runnable" toggle is enabled in the export dialog.

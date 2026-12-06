# FileDialog

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [ConfirmationDialog](class_confirmationdialog.md)

**A dialog for selecting files or directories in the filesystem.**

## Description

[FileDialog](class_filedialog.md) is a preset dialog used to choose files and directories in the filesystem. It supports filter masks. [FileDialog](class_filedialog.md) automatically sets its window title according to the `file_mode`. If you want to use a custom title, disable this by setting `mode_overrides_title` to `false`.
		**Note:** [FileDialog](class_filedialog.md) is invisible by default. To make it visible, call one of the `popup_*` methods from [Window](class_window.md) on the node, such as `Window.popup_centered_clamped`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `access` | `0` |
| [String](class_string.md) | `current_dir` | `—` |
| [String](class_string.md) | `current_file` | `—` |
| [String](class_string.md) | `current_path` | `—` |
| [bool](class_bool.md) | `deleting_enabled` | `true` |
| [bool](class_bool.md) | `dialog_hide_on_ok` | `false` |
| [int](class_int.md) | `display_mode` | `0` |
| [bool](class_bool.md) | `favorites_enabled` | `true` |
| [bool](class_bool.md) | `file_filter_toggle_enabled` | `true` |
| [int](class_int.md) | `file_mode` | `4` |
| [bool](class_bool.md) | `file_sort_options_enabled` | `true` |
| [String](class_string.md) | `filename_filter` | `""` |
| [PackedStringArray](class_packedstringarray.md) | `filters` | `PackedStringArray()` |
| [bool](class_bool.md) | `folder_creation_enabled` | `true` |
| [bool](class_bool.md) | `hidden_files_toggle_enabled` | `true` |
| [bool](class_bool.md) | `layout_toggle_enabled` | `true` |
| [bool](class_bool.md) | `mode_overrides_title` | `true` |
| [int](class_int.md) | `option_count` | `0` |
| [int](class_int.md) | `option_{index}/default` | `0` |
| [String](class_string.md) | `option_{index}/name` | `""` |
| [PackedStringArray](class_packedstringarray.md) | `option_{index}/values` | `PackedStringArray()` |
| [bool](class_bool.md) | `overwrite_warning_enabled` | `true` |
| [bool](class_bool.md) | `recent_list_enabled` | `true` |
| [String](class_string.md) | `root_subfolder` | `""` |
| [bool](class_bool.md) | `show_hidden_files` | `false` |
| [Vector2i](class_vector2i.md) | `size` | `Vector2i(640, 360)` |
| [String](class_string.md) | `title` | `"Save a File"` |
| [bool](class_bool.md) | `use_native_dialog` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_filter(filter: String, description: String = "", mime_type: String = "")` |
| `void` | `add_option(name: String, values: PackedStringArray, default_value_index: int)` |
| `void` | `clear_filename_filter()` |
| `void` | `clear_filters()` |
| `void` | `deselect_all()` |
| [PackedStringArray](class_packedstringarray.md) | `get_favorite_list() static` |
| [LineEdit](class_lineedit.md) | `get_line_edit()` |
| [int](class_int.md) | `get_option_default(option: int) const` |
| [String](class_string.md) | `get_option_name(option: int) const` |
| [PackedStringArray](class_packedstringarray.md) | `get_option_values(option: int) const` |
| [PackedStringArray](class_packedstringarray.md) | `get_recent_list() static` |
| [Dictionary](class_dictionary.md) | `get_selected_options() const` |
| [VBoxContainer](class_vboxcontainer.md) | `get_vbox()` |
| `void` | `invalidate()` |
| [bool](class_bool.md) | `is_customization_flag_enabled(flag: int) const` |
| `void` | `popup_file_dialog()` |
| `void` | `set_customization_flag_enabled(flag: int, enabled: bool)` |
| `void` | `set_favorite_list(favorites: PackedStringArray) static` |
| `void` | `set_get_icon_callback(callback: Callable) static` |
| `void` | `set_get_thumbnail_callback(callback: Callable) static` |
| `void` | `set_option_default(option: int, default_value_index: int)` |
| `void` | `set_option_name(option: int, name: String)` |
| `void` | `set_option_values(option: int, values: PackedStringArray)` |
| `void` | `set_recent_list(recents: PackedStringArray) static` |

## Signals

- **`dir_selected(dir: String)`** — Emitted when the user selects a directory.
- **`file_selected(path: String)`** — Emitted when the user selects a file by double-clicking it or pressing the **OK** button.
- **`filename_filter_changed(filter: String)`** — Emitted when the filter for file names changes.
- **`files_selected(paths: PackedStringArray)`** — Emitted when the user selects multiple files.

## Enumerations & Constants

- [FileMode] `FILE_MODE_OPEN_FILE = 0` — The dialog allows selecting one, and only one file.
- [FileMode] `FILE_MODE_OPEN_FILES = 1` — The dialog allows selecting multiple files.
- [FileMode] `FILE_MODE_OPEN_DIR = 2` — The dialog only allows selecting a directory, disallowing the selection of any file.
- [FileMode] `FILE_MODE_OPEN_ANY = 3` — The dialog allows selecting one file or directory.
- [FileMode] `FILE_MODE_SAVE_FILE = 4` — The dialog will warn when a file exists.
- [Access] `ACCESS_RESOURCES = 0` — The dialog only allows accessing files under the [Resource](class_resource.md) path (`res://`).
- [Access] `ACCESS_USERDATA = 1` — The dialog only allows accessing files under user data path (`user://`).
- [Access] `ACCESS_FILESYSTEM = 2` — The dialog allows accessing files on the whole file system.
- [DisplayMode] `DISPLAY_THUMBNAILS = 0` — The dialog displays files as a grid of thumbnails. Use `thumbnail_size` to adjust their size.
- [DisplayMode] `DISPLAY_LIST = 1` — The dialog displays files as a list of filenames.
- [Customization] `CUSTOMIZATION_HIDDEN_FILES = 0` — Toggles visibility of the favorite button, and the favorite list on the left side of the dialog.
			Equivalent to `hidden_files_toggle_enabled`.
- [Customization] `CUSTOMIZATION_CREATE_FOLDER = 1` — If enabled, shows the button for creating new directories (when using `FILE_MODE_OPEN_DIR`, `FILE_MODE_OPEN_ANY`, or `FILE_MODE_SAVE_FILE`).
			Equivalent to `folder_creation_enabled`.
- [Customization] `CUSTOMIZATION_FILE_FILTER = 2` — If enabled, shows the toggle file filter button.
			Equivalent to `file_filter_toggle_enabled`.
- [Customization] `CUSTOMIZATION_FILE_SORT = 3` — If enabled, shows the file sorting options button.
			Equivalent to `file_sort_options_enabled`.
- [Customization] `CUSTOMIZATION_FAVORITES = 4` — If enabled, shows the toggle favorite button and favorite list on the left side of the dialog.
			Equivalent to `favorites_enabled`.
- [Customization] `CUSTOMIZATION_RECENT = 5` — If enabled, shows the recent directories list on the left side of the dialog.
			Equivalent to `recent_list_enabled`.
- [Customization] `CUSTOMIZATION_LAYOUT = 6` — If enabled, shows the layout switch buttons (list/thumbnails).
			Equivalent to `layout_toggle_enabled`.
- [Customization] `CUSTOMIZATION_OVERWRITE_WARNING = 7` — If enabled, the [FileDialog](class_filedialog.md) will warn the user before overwriting files in save mode.
			Equivalent to `overwrite_warning_enabled`.
- [Customization] `CUSTOMIZATION_DELETE = 8` — If enabled, the context menu will show the "Delete" option, which allows moving files and folders to trash.
			Equivalent to `deleting_enabled`.

## Property Descriptions

### `access` (`int`)

The file system access scope.
			**Warning:** In Web builds, FileDialog cannot access the host file system. In sandboxed Linux and macOS environments, `use_native_dialog` is automatically used to allow limited access to host file system.

### `current_dir` (`String`)

The current working directory of the file dialog.
			**Note:** For native file dialogs, this property is only treated as a hint and may not be respected by specific OS implementations.

### `current_file` (`String`)

The currently selected file of the file dialog.

### `current_path` (`String`)

The currently selected file path of the file dialog.

### `deleting_enabled` (`bool`)

If `true`, the context menu will show the "Delete" option, which allows moving files and folders to trash.

### `display_mode` (`int`)

Display mode of the dialog's file list.

### `favorites_enabled` (`bool`)

If `true`, shows the toggle favorite button and favorite list on the left side of the dialog.

### `file_filter_toggle_enabled` (`bool`)

If `true`, shows the toggle file filter button.

### `file_mode` (`int`)

The dialog's open or save mode, which affects the selection behavior.

### `file_sort_options_enabled` (`bool`)

If `true`, shows the file sorting options button.

### `filename_filter` (`String`)

The filter for file names (case-insensitive). When set to a non-empty string, only files that contains the substring will be shown. `filename_filter` can be edited by the user with the filter button at the top of the file dialog.
			See also `filters`, which should be used to restrict the file types that can be selected instead of `filename_filter` which is meant to be set by the user.

### `filters` (`PackedStringArray`)

The available file type filters. Each filter string in the array should be formatted like this: `*.png,*.jpg,*.jpeg;Image Files;image/png,image/jpeg`. The description text of the filter is optional and can be omitted. Both file extensions and MIME type should be always set.
			**Note:** Embedded file dialogs and Windows file dialogs support only file extensions, while Android, Linux, and macOS file dialogs also support MIME types.

### `folder_creation_enabled` (`bool`)

If `true`, shows the button for creating new directories (when using `FILE_MODE_OPEN_DIR`, `FILE_MODE_OPEN_ANY`, or `FILE_MODE_SAVE_FILE`), and the context menu will have the "New Folder..." option.

### `hidden_files_toggle_enabled` (`bool`)

If `true`, shows the toggle hidden files button.

### `layout_toggle_enabled` (`bool`)

If `true`, shows the layout switch buttons (list/thumbnails).

### `mode_overrides_title` (`bool`)

If `true`, changing the `file_mode` property will set the window title accordingly (e.g. setting `file_mode` to `FILE_MODE_OPEN_FILE` will change the window title to "Open a File").

### `option_count` (`int`)

The number of additional [OptionButton](class_optionbutton.md)s and [CheckBox](class_checkbox.md)es in the dialog.

### `option_{index}/default` (`int`)

The default value for the option at `index`.
			**Note:** `index` is a value in the `0 .. option_count - 1` range.

### `option_{index}/name` (`String`)

The name of the option at `index`.
			**Note:** `index` is a value in the `0 .. option_count - 1` range.

### `option_{index}/values` (`PackedStringArray`)

The list of values for the option at `index`.
			**Note:** `index` is a value in the `0 .. option_count - 1` range.

### `overwrite_warning_enabled` (`bool`)

If `true`, the [FileDialog](class_filedialog.md) will warn the user before overwriting files in save mode.

### `recent_list_enabled` (`bool`)

If `true`, shows the recent directories list on the left side of the dialog.

### `root_subfolder` (`String`)

If non-empty, the given sub-folder will be "root" of this [FileDialog](class_filedialog.md), i.e. user won't be able to go to its parent directory.
			**Note:** This property is ignored by native file dialogs.

### `show_hidden_files` (`bool`)

If `true`, the dialog will show hidden files.
			**Note:** This property is ignored by native file dialogs on Android and Linux.

### `use_native_dialog` (`bool`)

If `true`, and if supported by the current [DisplayServer](class_displayserver.md), OS native dialog will be used instead of custom one.
			**Note:** On Android, it is only supported when using `ACCESS_FILESYSTEM`. For access mode `ACCESS_RESOURCES` and `ACCESS_USERDATA`, the system will fall back to custom FileDialog.
			**Note:** On Linux and macOS, sandboxed apps always use native dialogs to access the host file system.
			**Note:** On macOS, sandboxed apps will save security-scoped bookmarks to retain access to the opened folders across multiple sessions. Use `OS.get_granted_permissions` to get a list of saved bookmarks.
			**Note:** Native dialogs are isolated from the base process, file dialog properties can't be modified once the dialog is shown.
			**Note:** This property is ignored in [EditorFileDialog](class_editorfiledialog.md).

## Method Descriptions

### `add_filter(filter: String, description: String = "", mime_type: String = "")`

Adds a comma-separated file extension `filter` and comma-separated MIME type `mime_type` option to the [FileDialog](class_filedialog.md) with an optional `description`, which restricts what files can be picked.
				A `filter` should be of the form `"filename.extension"`, where filename and extension can be `*` to match any string. Filters starting with `.` (i.e. empty filenames) are not allowed.
				For example, a `filter` of `"*.png, *.jpg"`, a `mime_type` of `image/png, image/jpeg`, and a `description` of `"Images"` results in filter text "Images (*.png, *.jpg)".
				**Note:** Embedded file dialogs and Windows file dialogs support only file extensions, while Android, Linux, and macOS file dialogs also support MIME types.

### `add_option(name: String, values: PackedStringArray, default_value_index: int)`

Adds an additional [OptionButton](class_optionbutton.md) to the file dialog. If `values` is empty, a [CheckBox](class_checkbox.md) is added instead.
				`default_value_index` should be an index of the value in the `values`. If `values` is empty it should be either `1` (checked), or `0` (unchecked).

### `clear_filename_filter()`

Clear the filter for file names.

### `clear_filters()`

Clear all the added filters in the dialog.

### `deselect_all()`

Clear all currently selected items in the dialog.

### `get_favorite_list() static`

Returns the list of favorite directories, which is shared by all [FileDialog](class_filedialog.md) nodes. Useful to store the list of favorites between project sessions. This method can be called only from the main thread.

### `get_line_edit()`

Returns the LineEdit for the selected file.
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `CanvasItem.visible` property.

### `get_option_default(option: int) const`

Returns the default value index of the [OptionButton](class_optionbutton.md) or [CheckBox](class_checkbox.md) with index `option`.

### `get_option_name(option: int) const`

Returns the name of the [OptionButton](class_optionbutton.md) or [CheckBox](class_checkbox.md) with index `option`.

### `get_option_values(option: int) const`

Returns an array of values of the [OptionButton](class_optionbutton.md) with index `option`.

### `get_recent_list() static`

Returns the list of recent directories, which is shared by all [FileDialog](class_filedialog.md) nodes. Useful to store the list of recents between project sessions. This method can be called only from the main thread.

### `get_selected_options() const`

Returns a [Dictionary](class_dictionary.md) with the selected values of the additional [OptionButton](class_optionbutton.md)s and/or [CheckBox](class_checkbox.md)es. [Dictionary](class_dictionary.md) keys are names and values are selected value indices.

### `get_vbox()`

Returns the vertical box container of the dialog, custom controls can be added to it.
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `CanvasItem.visible` property.
				**Note:** Changes to this node are ignored by native file dialogs, use `add_option` to add custom elements to the dialog instead.

### `invalidate()`

Invalidates and updates this dialog's content list.
				**Note:** This method does nothing on native file dialogs.

### `is_customization_flag_enabled(flag: int) const`

Returns `true` if the provided `flag` is enabled.

### `popup_file_dialog()`

Shows the [FileDialog](class_filedialog.md) using the default size and position for file dialogs, and selects the file name if there is a current file.

### `set_customization_flag_enabled(flag: int, enabled: bool)`

Sets the specified customization `flag`, allowing to customize the features available in this [FileDialog](class_filedialog.md).

### `set_favorite_list(favorites: PackedStringArray) static`

Sets the list of favorite directories, which is shared by all [FileDialog](class_filedialog.md) nodes. Useful to restore the list of favorites saved with `get_favorite_list`. This method can be called only from the main thread.
				**Note:** [FileDialog](class_filedialog.md) will update its internal [ItemList](class_itemlist.md) of favorites when its visibility changes. Be sure to call this method earlier if you want your changes to have effect.

### `set_get_icon_callback(callback: Callable) static`

Sets the callback used by the [FileDialog](class_filedialog.md) nodes to get a file icon, when `DISPLAY_LIST` mode is used. The callback should take a single [String](class_string.md) argument (file path), and return a [Texture2D](class_texture2d.md). If an invalid texture is returned, the `file` icon will be used instead.

### `set_get_thumbnail_callback(callback: Callable) static`

Sets the callback used by the [FileDialog](class_filedialog.md) nodes to get a file icon, when `DISPLAY_THUMBNAILS` mode is used. The callback should take a single [String](class_string.md) argument (file path), and return a [Texture2D](class_texture2d.md). If an invalid texture is returned, the `file_thumbnail` icon will be used instead.
				Thumbnails are usually more complex and may take a while to load. To avoid stalling the application, you can use [ImageTexture](class_imagetexture.md) to asynchronously create the thumbnail.
				
func _ready():
					FileDialog.set_get_thumbnail_callback(thumbnail_method)

				func thumbnail_method(path):
					var image_texture = ImageTexture.new()
					make_thumbnail_async(path, image_texture)
					return image_texture

				func make_thumbnail_async(path, image_texture):
					var thumbnail_texture = await generate_thumbnail(path) # Some method that generates a thumbnail.
					image_texture.set_image(thumbnail_texture.get_image())

### `set_option_default(option: int, default_value_index: int)`

Sets the default value index of the [OptionButton](class_optionbutton.md) or [CheckBox](class_checkbox.md) with index `option`.

### `set_option_name(option: int, name: String)`

Sets the name of the [OptionButton](class_optionbutton.md) or [CheckBox](class_checkbox.md) with index `option`.

### `set_option_values(option: int, values: PackedStringArray)`

Sets the option values of the [OptionButton](class_optionbutton.md) with index `option`.

### `set_recent_list(recents: PackedStringArray) static`

Sets the list of recent directories, which is shared by all [FileDialog](class_filedialog.md) nodes. Useful to restore the list of recents saved with `set_recent_list`. This method can be called only from the main thread.
				**Note:** [FileDialog](class_filedialog.md) will update its internal [ItemList](class_itemlist.md) of recent directories when its visibility changes. Be sure to call this method earlier if you want your changes to have effect.

# EditorVCSInterface

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**Version Control System (VCS) interface, which reads and writes to the local VCS in use.**

## Description

Defines the API that the editor uses to extract information from the underlying VCS. The implementation of this API is included in VCS plugins, which are GDExtension plugins that inherit [EditorVCSInterface](class_editorvcsinterface.md) and are attached (on demand) to the singleton instance of [EditorVCSInterface](class_editorvcsinterface.md). Instead of performing the task themselves, all the virtual functions listed below are calling the internally overridden functions in the VCS plugins to provide a plug-n-play experience. A custom VCS plugin is supposed to inherit from [EditorVCSInterface](class_editorvcsinterface.md) and override each of these virtual functions.

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `_allow_amends() virtual` |
| [bool](class_bool.md) | `_checkout_branch(branch_name: String) virtual required` |
| `void` | `_commit(msg: String, amend: bool) virtual` |
| `void` | `_create_branch(branch_name: String) virtual required` |
| `void` | `_create_remote(remote_name: String, remote_url: String) virtual required` |
| `void` | `_discard_file(file_path: String) virtual required` |
| `void` | `_fetch(remote: String) virtual required` |
| `String[]` | `_get_branch_list() virtual required` |
| [String](class_string.md) | `_get_current_branch_name() virtual required` |
| `Dictionary[]` | `_get_diff(identifier: String, area: int) virtual required` |
| `Dictionary[]` | `_get_line_diff(file_path: String, text: String) virtual required` |
| `Dictionary[]` | `_get_modified_files_data() virtual required` |
| `Dictionary[]` | `_get_previous_commits(max_commits: int) virtual required` |
| `String[]` | `_get_remotes() virtual required` |
| [String](class_string.md) | `_get_vcs_name() virtual required` |
| [bool](class_bool.md) | `_initialize(project_path: String) virtual required` |
| `void` | `_pull(remote: String) virtual required` |
| `void` | `_push(remote: String, force: bool) virtual required` |
| `void` | `_remove_branch(branch_name: String) virtual required` |
| `void` | `_remove_remote(remote_name: String) virtual required` |
| `void` | `_set_credentials(username: String, password: String, ssh_public_key_path: String, ssh_private_key_path: String, ssh_passphrase: String) virtual required` |
| [bool](class_bool.md) | `_shut_down() virtual required` |
| `void` | `_stage_file(file_path: String) virtual required` |
| `void` | `_unstage_file(file_path: String) virtual required` |
| [Dictionary](class_dictionary.md) | `add_diff_hunks_into_diff_file(diff_file: Dictionary, diff_hunks: Dictionary[])` |
| [Dictionary](class_dictionary.md) | `add_line_diffs_into_diff_hunk(diff_hunk: Dictionary, line_diffs: Dictionary[])` |
| [Dictionary](class_dictionary.md) | `create_commit(msg: String, author: String, id: String, unix_timestamp: int, offset_minutes: int)` |
| [Dictionary](class_dictionary.md) | `create_diff_file(new_file: String, old_file: String)` |
| [Dictionary](class_dictionary.md) | `create_diff_hunk(old_start: int, new_start: int, old_lines: int, new_lines: int)` |
| [Dictionary](class_dictionary.md) | `create_diff_line(new_line_no: int, old_line_no: int, content: String, status: String)` |
| [Dictionary](class_dictionary.md) | `create_status_file(file_path: String, change_type: int, area: int)` |
| `void` | `popup_error(msg: String)` |

## Enumerations & Constants

- [ChangeType] `CHANGE_TYPE_NEW = 0` — A new file has been added.
- [ChangeType] `CHANGE_TYPE_MODIFIED = 1` — An earlier added file has been modified.
- [ChangeType] `CHANGE_TYPE_RENAMED = 2` — An earlier added file has been renamed.
- [ChangeType] `CHANGE_TYPE_DELETED = 3` — An earlier added file has been deleted.
- [ChangeType] `CHANGE_TYPE_TYPECHANGE = 4` — An earlier added file has been typechanged.
- [ChangeType] `CHANGE_TYPE_UNMERGED = 5` — A file is left unmerged.
- [TreeArea] `TREE_AREA_COMMIT = 0` — A commit is encountered from the commit area.
- [TreeArea] `TREE_AREA_STAGED = 1` — A file is encountered from the staged area.
- [TreeArea] `TREE_AREA_UNSTAGED = 2` — A file is encountered from the unstaged area.

## Method Descriptions

### `_allow_amends() virtual`

Returns whether or not the plugin allows commit amends.

### `_checkout_branch(branch_name: String) virtual required`

Checks out a `branch_name` in the VCS.

### `_commit(msg: String, amend: bool) virtual`

Commits the currently staged changes and applies the commit `msg` to the resulting commit. If `amend` is `true` the commit will modify the most recent commit instead.

### `_create_branch(branch_name: String) virtual required`

Creates a new branch named `branch_name` in the VCS.

### `_create_remote(remote_name: String, remote_url: String) virtual required`

Creates a new remote destination with name `remote_name` and points it to `remote_url`. This can be an HTTPS remote or an SSH remote.

### `_discard_file(file_path: String) virtual required`

Discards the changes made in a file present at `file_path`.

### `_fetch(remote: String) virtual required`

Fetches new changes from the `remote`, but doesn't write changes to the current working directory. Equivalent to `git fetch`.

### `_get_branch_list() virtual required`

Gets an instance of an [Array](class_array.md) of [String](class_string.md)s containing available branch names in the VCS.

### `_get_current_branch_name() virtual required`

Gets the current branch name defined in the VCS.

### `_get_diff(identifier: String, area: int) virtual required`

Returns an array of [Dictionary](class_dictionary.md) items (see `create_diff_file`, `create_diff_hunk`, `create_diff_line`, `add_line_diffs_into_diff_hunk` and `add_diff_hunks_into_diff_file`), each containing information about a diff. If `identifier` is a file path, returns a file diff, and if it is a commit identifier, then returns a commit diff.

### `_get_line_diff(file_path: String, text: String) virtual required`

Returns an [Array](class_array.md) of [Dictionary](class_dictionary.md) items (see `create_diff_hunk`), each containing a line diff between a file at `file_path` and the `text` which is passed in.

### `_get_modified_files_data() virtual required`

Returns an [Array](class_array.md) of [Dictionary](class_dictionary.md) items (see `create_status_file`), each containing the status data of every modified file in the project folder.

### `_get_previous_commits(max_commits: int) virtual required`

Returns an [Array](class_array.md) of [Dictionary](class_dictionary.md) items (see `create_commit`), each containing the data for a past commit.

### `_get_remotes() virtual required`

Returns an [Array](class_array.md) of [String](class_string.md)s, each containing the name of a remote configured in the VCS.

### `_get_vcs_name() virtual required`

Returns the name of the underlying VCS provider.

### `_initialize(project_path: String) virtual required`

Initializes the VCS plugin when called from the editor. Returns whether or not the plugin was successfully initialized. A VCS project is initialized at `project_path`.

### `_pull(remote: String) virtual required`

Pulls changes from the remote. This can give rise to merge conflicts.

### `_push(remote: String, force: bool) virtual required`

Pushes changes to the `remote`. If `force` is `true`, a force push will override the change history already present on the remote.

### `_remove_branch(branch_name: String) virtual required`

Remove a branch from the local VCS.

### `_remove_remote(remote_name: String) virtual required`

Remove a remote from the local VCS.

### `_set_credentials(username: String, password: String, ssh_public_key_path: String, ssh_private_key_path: String, ssh_passphrase: String) virtual required`

Set user credentials in the underlying VCS. `username` and `password` are used only during HTTPS authentication unless not already mentioned in the remote URL. `ssh_public_key_path`, `ssh_private_key_path`, and `ssh_passphrase` are only used during SSH authentication.

### `_shut_down() virtual required`

Shuts down VCS plugin instance. Called when the user either closes the editor or shuts down the VCS plugin through the editor UI.

### `_stage_file(file_path: String) virtual required`

Stages the file present at `file_path` to the staged area.

### `_unstage_file(file_path: String) virtual required`

Unstages the file present at `file_path` from the staged area to the unstaged area.

### `add_diff_hunks_into_diff_file(diff_file: Dictionary, diff_hunks: Dictionary[])`

Helper function to add an array of `diff_hunks` into a `diff_file`.

### `add_line_diffs_into_diff_hunk(diff_hunk: Dictionary, line_diffs: Dictionary[])`

Helper function to add an array of `line_diffs` into a `diff_hunk`.

### `create_commit(msg: String, author: String, id: String, unix_timestamp: int, offset_minutes: int)`

Helper function to create a commit [Dictionary](class_dictionary.md) item. `msg` is the commit message of the commit. `author` is a single human-readable string containing all the author's details, e.g. the email and name configured in the VCS. `id` is the identifier of the commit, in whichever format your VCS may provide an identifier to commits. `unix_timestamp` is the UTC Unix timestamp of when the commit was created. `offset_minutes` is the timezone offset in minutes, recorded from the system timezone where the commit was created.

### `create_diff_file(new_file: String, old_file: String)`

Helper function to create a [Dictionary](class_dictionary.md) for storing old and new diff file paths.

### `create_diff_hunk(old_start: int, new_start: int, old_lines: int, new_lines: int)`

Helper function to create a [Dictionary](class_dictionary.md) for storing diff hunk data. `old_start` is the starting line number in old file. `new_start` is the starting line number in new file. `old_lines` is the number of lines in the old file. `new_lines` is the number of lines in the new file.

### `create_diff_line(new_line_no: int, old_line_no: int, content: String, status: String)`

Helper function to create a [Dictionary](class_dictionary.md) for storing a line diff. `new_line_no` is the line number in the new file (can be `-1` if the line is deleted). `old_line_no` is the line number in the old file (can be `-1` if the line is added). `content` is the diff text. `status` is a single character string which stores the line origin.

### `create_status_file(file_path: String, change_type: int, area: int)`

Helper function to create a [Dictionary](class_dictionary.md) used by editor to read the status of a file.

### `popup_error(msg: String)`

Pops up an error message in the editor which is shown as coming from the underlying VCS. Use this to show VCS specific error messages.

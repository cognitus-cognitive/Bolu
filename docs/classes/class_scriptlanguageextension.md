# ScriptLanguageExtension

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [ScriptLanguage](class_scriptlanguage.md)

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_add_global_constant(name: StringName, value: Variant) virtual required` |
| `void` | `_add_named_global_constant(name: StringName, value: Variant) virtual required` |
| [String](class_string.md) | `_auto_indent_code(code: String, from_line: int, to_line: int) virtual required const` |
| [bool](class_bool.md) | `_can_inherit_from_file() virtual required const` |
| [bool](class_bool.md) | `_can_make_function() virtual required const` |
| [Dictionary](class_dictionary.md) | `_complete_code(code: String, path: String, owner: Object) virtual required const` |
| [Object](class_object.md) | `_create_script() virtual const` |
| `Dictionary[]` | `_debug_get_current_stack_info() virtual required` |
| [String](class_string.md) | `_debug_get_error() virtual required const` |
| [Dictionary](class_dictionary.md) | `_debug_get_globals(max_subitems: int, max_depth: int) virtual required` |
| [int](class_int.md) | `_debug_get_stack_level_count() virtual required const` |
| [String](class_string.md) | `_debug_get_stack_level_function(level: int) virtual required const` |
| `void*` | `_debug_get_stack_level_instance(level: int) virtual required` |
| [int](class_int.md) | `_debug_get_stack_level_line(level: int) virtual required const` |
| [Dictionary](class_dictionary.md) | `_debug_get_stack_level_locals(level: int, max_subitems: int, max_depth: int) virtual required` |
| [Dictionary](class_dictionary.md) | `_debug_get_stack_level_members(level: int, max_subitems: int, max_depth: int) virtual required` |
| [String](class_string.md) | `_debug_get_stack_level_source(level: int) virtual required const` |
| [String](class_string.md) | `_debug_parse_stack_level_expression(level: int, expression: String, max_subitems: int, max_depth: int) virtual required` |
| [int](class_int.md) | `_find_function(function: String, code: String) virtual required const` |
| `void` | `_finish() virtual required` |
| `void` | `_frame() virtual required` |
| `Dictionary[]` | `_get_built_in_templates(object: StringName) virtual required const` |
| [PackedStringArray](class_packedstringarray.md) | `_get_comment_delimiters() virtual required const` |
| [PackedStringArray](class_packedstringarray.md) | `_get_doc_comment_delimiters() virtual const` |
| [String](class_string.md) | `_get_extension() virtual required const` |
| [Dictionary](class_dictionary.md) | `_get_global_class_name(path: String) virtual required const` |
| [String](class_string.md) | `_get_name() virtual required const` |
| `Dictionary[]` | `_get_public_annotations() virtual required const` |
| [Dictionary](class_dictionary.md) | `_get_public_constants() virtual required const` |
| `Dictionary[]` | `_get_public_functions() virtual required const` |
| [PackedStringArray](class_packedstringarray.md) | `_get_recognized_extensions() virtual required const` |
| [PackedStringArray](class_packedstringarray.md) | `_get_reserved_words() virtual required const` |
| [PackedStringArray](class_packedstringarray.md) | `_get_string_delimiters() virtual required const` |
| [String](class_string.md) | `_get_type() virtual required const` |
| [bool](class_bool.md) | `_handles_global_class_type(type: String) virtual required const` |
| [bool](class_bool.md) | `_has_named_classes() virtual const` |
| `void` | `_init() virtual required` |
| [bool](class_bool.md) | `_is_control_flow_keyword(keyword: String) virtual required const` |
| [bool](class_bool.md) | `_is_using_templates() virtual required` |
| [Dictionary](class_dictionary.md) | `_lookup_code(code: String, symbol: String, path: String, owner: Object) virtual required const` |
| [String](class_string.md) | `_make_function(class_name: String, function_name: String, function_args: PackedStringArray) virtual required const` |
| [Script](class_script.md) | `_make_template(template: String, class_name: String, base_class_name: String) virtual required const` |
| [int](class_int.md) | `_open_in_external_editor(script: Script, line: int, column: int) virtual required` |
| [bool](class_bool.md) | `_overrides_external_editor() virtual required` |
| [int](class_int.md) | `_preferred_file_name_casing() virtual const` |
| [int](class_int.md) | `_profiling_get_accumulated_data(info_array: ScriptLanguageExtensionProfilingInfo*, info_max: int) virtual required` |
| [int](class_int.md) | `_profiling_get_frame_data(info_array: ScriptLanguageExtensionProfilingInfo*, info_max: int) virtual required` |
| `void` | `_profiling_set_save_native_calls(enable: bool) virtual required` |
| `void` | `_profiling_start() virtual required` |
| `void` | `_profiling_stop() virtual required` |
| `void` | `_reload_all_scripts() virtual required` |
| `void` | `_reload_scripts(scripts: Array, soft_reload: bool) virtual required` |
| `void` | `_reload_tool_script(script: Script, soft_reload: bool) virtual required` |
| `void` | `_remove_named_global_constant(name: StringName) virtual required` |
| [bool](class_bool.md) | `_supports_builtin_mode() virtual required const` |
| [bool](class_bool.md) | `_supports_documentation() virtual required const` |
| `void` | `_thread_enter() virtual required` |
| `void` | `_thread_exit() virtual required` |
| [Dictionary](class_dictionary.md) | `_validate(script: String, path: String, validate_functions: bool, validate_errors: bool, validate_warnings: bool, validate_safe_lines: bool) virtual required const` |
| [String](class_string.md) | `_validate_path(path: String) virtual required const` |

## Enumerations & Constants

- [LookupResultType] `LOOKUP_RESULT_SCRIPT_LOCATION = 0`
- [LookupResultType] `LOOKUP_RESULT_CLASS = 1`
- [LookupResultType] `LOOKUP_RESULT_CLASS_CONSTANT = 2`
- [LookupResultType] `LOOKUP_RESULT_CLASS_PROPERTY = 3`
- [LookupResultType] `LOOKUP_RESULT_CLASS_METHOD = 4`
- [LookupResultType] `LOOKUP_RESULT_CLASS_SIGNAL = 5`
- [LookupResultType] `LOOKUP_RESULT_CLASS_ENUM = 6`
- [LookupResultType] `LOOKUP_RESULT_CLASS_TBD_GLOBALSCOPE = 7`
- [LookupResultType] `LOOKUP_RESULT_CLASS_ANNOTATION = 8`
- [LookupResultType] `LOOKUP_RESULT_LOCAL_CONSTANT = 9`
- [LookupResultType] `LOOKUP_RESULT_LOCAL_VARIABLE = 10`
- [LookupResultType] `LOOKUP_RESULT_MAX = 11`
- [CodeCompletionLocation] `LOCATION_LOCAL = 0` — The option is local to the location of the code completion query - e.g. a local variable. Subsequent value of location represent options from the outer class, the exact value represent how far they are (in terms of inner classes).
- [CodeCompletionLocation] `LOCATION_PARENT_MASK = 256` — The option is from the containing class or a parent class, relative to the location of the code completion query. Perform a bitwise OR with the class depth (e.g. `0` for the local class, `1` for the parent, `2` for the grandparent, etc.) to store the depth of an option in the class or a parent class.
- [CodeCompletionLocation] `LOCATION_OTHER_USER_CODE = 512` — The option is from user code which is not local and not in a derived class (e.g. Autoload Singletons).
- [CodeCompletionLocation] `LOCATION_OTHER = 1024` — The option is from other engine code, not covered by the other enum constants - e.g. built-in classes.
- [CodeCompletionKind] `CODE_COMPLETION_KIND_CLASS = 0`
- [CodeCompletionKind] `CODE_COMPLETION_KIND_FUNCTION = 1`
- [CodeCompletionKind] `CODE_COMPLETION_KIND_SIGNAL = 2`
- [CodeCompletionKind] `CODE_COMPLETION_KIND_VARIABLE = 3`
- [CodeCompletionKind] `CODE_COMPLETION_KIND_MEMBER = 4`
- [CodeCompletionKind] `CODE_COMPLETION_KIND_ENUM = 5`
- [CodeCompletionKind] `CODE_COMPLETION_KIND_CONSTANT = 6`
- [CodeCompletionKind] `CODE_COMPLETION_KIND_NODE_PATH = 7`
- [CodeCompletionKind] `CODE_COMPLETION_KIND_FILE_PATH = 8`
- [CodeCompletionKind] `CODE_COMPLETION_KIND_PLAIN_TEXT = 9`
- [CodeCompletionKind] `CODE_COMPLETION_KIND_KEYWORD = 10`
- [CodeCompletionKind] `CODE_COMPLETION_KIND_MAX = 11`

## Method Descriptions

### `_debug_get_stack_level_source(level: int) virtual required const`

Returns the source associated with a given debug stack position.

### `_find_function(function: String, code: String) virtual required const`

Returns the line where the function is defined in the code, or `-1` if the function is not present.

### `_reload_scripts(scripts: Array, soft_reload: bool) virtual required`

Reloads all `scripts` from disk and the specifics of how that happens is [ScriptLanguageExtension](class_scriptlanguageextension.md) specific.

### `_reload_tool_script(script: Script, soft_reload: bool) virtual required`

Reloads the given `script` from disk and the specifics of how that happens is [ScriptLanguageExtension](class_scriptlanguageextension.md) specific.

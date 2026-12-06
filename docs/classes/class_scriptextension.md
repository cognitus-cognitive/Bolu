# ScriptExtension

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Script](class_script.md)

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `_can_instantiate() virtual required const` |
| [bool](class_bool.md) | `_editor_can_reload_from_file() virtual required` |
| [Script](class_script.md) | `_get_base_script() virtual required const` |
| [String](class_string.md) | `_get_class_icon_path() virtual const` |
| [Dictionary](class_dictionary.md) | `_get_constants() virtual required const` |
| [StringName](class_stringname.md) | `_get_doc_class_name() virtual required const` |
| `Dictionary[]` | `_get_documentation() virtual required const` |
| [StringName](class_stringname.md) | `_get_global_name() virtual required const` |
| [StringName](class_stringname.md) | `_get_instance_base_type() virtual required const` |
| [ScriptLanguage](class_scriptlanguage.md) | `_get_language() virtual required const` |
| [int](class_int.md) | `_get_member_line(member: StringName) virtual required const` |
| `StringName[]` | `_get_members() virtual required const` |
| [Dictionary](class_dictionary.md) | `_get_method_info(method: StringName) virtual required const` |
| [Variant](class_variant.md) | `_get_property_default_value(property: StringName) virtual required const` |
| [Variant](class_variant.md) | `_get_rpc_config() virtual required const` |
| [Variant](class_variant.md) | `_get_script_method_argument_count(method: StringName) virtual const` |
| `Dictionary[]` | `_get_script_method_list() virtual required const` |
| `Dictionary[]` | `_get_script_property_list() virtual required const` |
| `Dictionary[]` | `_get_script_signal_list() virtual required const` |
| [String](class_string.md) | `_get_source_code() virtual required const` |
| [bool](class_bool.md) | `_has_method(method: StringName) virtual required const` |
| [bool](class_bool.md) | `_has_property_default_value(property: StringName) virtual required const` |
| [bool](class_bool.md) | `_has_script_signal(signal: StringName) virtual required const` |
| [bool](class_bool.md) | `_has_source_code() virtual required const` |
| [bool](class_bool.md) | `_has_static_method(method: StringName) virtual required const` |
| [bool](class_bool.md) | `_inherits_script(script: Script) virtual required const` |
| `void*` | `_instance_create(for_object: Object) virtual required const` |
| [bool](class_bool.md) | `_instance_has(object: Object) virtual const` |
| [bool](class_bool.md) | `_is_abstract() virtual const` |
| [bool](class_bool.md) | `_is_placeholder_fallback_enabled() virtual required const` |
| [bool](class_bool.md) | `_is_tool() virtual required const` |
| [bool](class_bool.md) | `_is_valid() virtual required const` |
| `void` | `_placeholder_erased(placeholder: void*) virtual` |
| `void*` | `_placeholder_instance_create(for_object: Object) virtual required const` |
| [int](class_int.md) | `_reload(keep_state: bool) virtual required` |
| `void` | `_set_source_code(code: String) virtual required` |
| `void` | `_update_exports() virtual required` |

## Method Descriptions

### `_get_script_method_argument_count(method: StringName) virtual const`

Return the expected argument count for the given `method`, or `null` if it can't be determined (which will then fall back to the default behavior).

### `_is_abstract() virtual const`

Returns `true` if the script is an abstract script. Abstract scripts cannot be instantiated directly, instead other scripts should inherit them. Abstract scripts will be either unselectable or hidden in the Create New Node dialog (unselectable if there are non-abstract classes inheriting it, otherwise hidden).

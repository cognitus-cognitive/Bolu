# TranslationServer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**The server responsible for language translations.**

## Description

The translation server is the API backend that manages all language translations.
		Translations are stored in [TranslationDomain](class_translationdomain.md)s, which can be accessed by name. The most commonly used translation domain is the main translation domain. It always exists and can be accessed using an empty [StringName](class_stringname.md). The translation server provides wrapper methods for accessing the main translation domain directly, without having to fetch the translation domain first. Custom translation domains are mainly for advanced usages like editor plugins. Names starting with `godot.` are reserved for engine internals.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `pseudolocalization_enabled` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_translation(translation: Translation)` |
| `void` | `clear()` |
| [int](class_int.md) | `compare_locales(locale_a: String, locale_b: String) const` |
| `Translation[]` | `find_translations(locale: String, exact: bool) const` |
| [String](class_string.md) | `format_number(number: String, locale: String) const` |
| [PackedStringArray](class_packedstringarray.md) | `get_all_countries() const` |
| [PackedStringArray](class_packedstringarray.md) | `get_all_languages() const` |
| [PackedStringArray](class_packedstringarray.md) | `get_all_scripts() const` |
| [String](class_string.md) | `get_country_name(country: String) const` |
| [String](class_string.md) | `get_language_name(language: String) const` |
| [PackedStringArray](class_packedstringarray.md) | `get_loaded_locales() const` |
| [String](class_string.md) | `get_locale() const` |
| [String](class_string.md) | `get_locale_name(locale: String) const` |
| [TranslationDomain](class_translationdomain.md) | `get_or_add_domain(domain: StringName)` |
| [String](class_string.md) | `get_percent_sign(locale: String) const` |
| [String](class_string.md) | `get_plural_rules(locale: String) const` |
| [String](class_string.md) | `get_script_name(script: String) const` |
| [String](class_string.md) | `get_tool_locale()` |
| [Translation](class_translation.md) | `get_translation_object(locale: String)` |
| `Translation[]` | `get_translations() const` |
| [bool](class_bool.md) | `has_domain(domain: StringName) const` |
| [bool](class_bool.md) | `has_translation(translation: Translation) const` |
| [bool](class_bool.md) | `has_translation_for_locale(locale: String, exact: bool) const` |
| [String](class_string.md) | `parse_number(number: String, locale: String) const` |
| [StringName](class_stringname.md) | `pseudolocalize(message: StringName) const` |
| `void` | `reload_pseudolocalization()` |
| `void` | `remove_domain(domain: StringName)` |
| `void` | `remove_translation(translation: Translation)` |
| `void` | `set_locale(locale: String)` |
| [String](class_string.md) | `standardize_locale(locale: String, add_defaults: bool = false) const` |
| [StringName](class_stringname.md) | `translate(message: StringName, context: StringName = &"") const` |
| [StringName](class_stringname.md) | `translate_plural(message: StringName, plural_message: StringName, n: int, context: StringName = &"") const` |

## Property Descriptions

### `pseudolocalization_enabled` (`bool`)

If `true`, enables the use of pseudolocalization on the main translation domain. See `ProjectSettings.internationalization/pseudolocalization/use_pseudolocalization` for details.

## Method Descriptions

### `add_translation(translation: Translation)`

Adds a translation to the main translation domain.

### `clear()`

Removes all translations from the main translation domain.

### `compare_locales(locale_a: String, locale_b: String) const`

Compares two locales and returns a similarity score between `0` (no match) and `10` (full match).

### `find_translations(locale: String, exact: bool) const`

Returns the [Translation](class_translation.md) instances in the main translation domain that match `locale` (see `compare_locales`). If `exact` is `true`, only instances whose locale exactly equals `locale` will be returned.

### `format_number(number: String, locale: String) const`

Converts a number from Western Arabic (0..9) to the numeral system used in the given `locale`.

### `get_all_countries() const`

Returns an array of known country codes.

### `get_all_languages() const`

Returns array of known language codes.

### `get_all_scripts() const`

Returns an array of known script codes.

### `get_country_name(country: String) const`

Returns a readable country name for the `country` code.

### `get_language_name(language: String) const`

Returns a readable language name for the `language` code.

### `get_loaded_locales() const`

Returns an array of all loaded locales of the project.

### `get_locale() const`

Returns the current locale of the project.
				See also `OS.get_locale` and `OS.get_locale_language` to query the locale of the user system.

### `get_locale_name(locale: String) const`

Returns a locale's language and its variant (e.g. `"en_US"` would return `"English (United States)"`).

### `get_or_add_domain(domain: StringName)`

Returns the translation domain with the specified name. An empty translation domain will be created and added if it does not exist.

### `get_percent_sign(locale: String) const`

Returns the percent sign used in the given `locale`.

### `get_plural_rules(locale: String) const`

Returns the default plural rules for the `locale`.

### `get_script_name(script: String) const`

Returns a readable script name for the `script` code.

### `get_tool_locale()`

Returns the current locale of the editor.
				**Note:** When called from an exported project returns the same value as `get_locale`.

### `get_translation_object(locale: String)`

Returns the [Translation](class_translation.md) instance that best matches `locale` in the main translation domain. Returns `null` if there are no matches.

### `get_translations() const`

Returns all available [Translation](class_translation.md) instances in the main translation domain as added by `add_translation`.

### `has_domain(domain: StringName) const`

Returns `true` if a translation domain with the specified name exists.

### `has_translation(translation: Translation) const`

Returns `true` if the main translation domain contains the given `translation`.

### `has_translation_for_locale(locale: String, exact: bool) const`

Returns `true` if there are any [Translation](class_translation.md) instances in the main translation domain that match `locale` (see `compare_locales`). If `exact` is `true`, only instances whose locale exactly equals `locale` are considered.

### `parse_number(number: String, locale: String) const`

Converts `number` from the numeral system used in the given `locale` to Western Arabic (0..9).

### `pseudolocalize(message: StringName) const`

Returns the pseudolocalized string based on the `message` passed in.
				**Note:** This method always uses the main translation domain.

### `reload_pseudolocalization()`

Reparses the pseudolocalization options and reloads the translation for the main translation domain.

### `remove_domain(domain: StringName)`

Removes the translation domain with the specified name.
				**Note:** Trying to remove the main translation domain is an error.

### `remove_translation(translation: Translation)`

Removes the given translation from the main translation domain.

### `set_locale(locale: String)`

Sets the locale of the project. The `locale` string will be standardized to match known locales (e.g. `en-US` would be matched to `en_US`).
				If translations have been loaded beforehand for the new locale, they will be applied.

### `standardize_locale(locale: String, add_defaults: bool = false) const`

Returns a `locale` string standardized to match known locales (e.g. `en-US` would be matched to `en_US`). If `add_defaults` is `true`, the locale may have a default script or country added.

### `translate(message: StringName, context: StringName = &"") const`

Returns the current locale's translation for the given message and context.
				**Note:** This method always uses the main translation domain.

### `translate_plural(message: StringName, plural_message: StringName, n: int, context: StringName = &"") const`

Returns the current locale's translation for the given message, plural message and context.
				The number `n` is the number or quantity of the plural object. It will be used to guide the translation system to fetch the correct plural form for the selected language.
				**Note:** This method always uses the main translation domain.

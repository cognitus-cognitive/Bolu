# TranslationDomain

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**A self-contained collection of [Translation](class_translation.md) resources.**

## Description

[TranslationDomain](class_translationdomain.md) is a self-contained collection of [Translation](class_translation.md) resources. Translations can be added to or removed from it.
		If you're working with the main translation domain, it is more convenient to use the wrap methods on [TranslationServer](class_translationserver.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `enabled` | `true` |
| [bool](class_bool.md) | `pseudolocalization_accents_enabled` | `true` |
| [bool](class_bool.md) | `pseudolocalization_double_vowels_enabled` | `false` |
| [bool](class_bool.md) | `pseudolocalization_enabled` | `false` |
| [float](class_float.md) | `pseudolocalization_expansion_ratio` | `0.0` |
| [bool](class_bool.md) | `pseudolocalization_fake_bidi_enabled` | `false` |
| [bool](class_bool.md) | `pseudolocalization_override_enabled` | `false` |
| [String](class_string.md) | `pseudolocalization_prefix` | `"["` |
| [bool](class_bool.md) | `pseudolocalization_skip_placeholders_enabled` | `true` |
| [String](class_string.md) | `pseudolocalization_suffix` | `"]"` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_translation(translation: Translation)` |
| `void` | `clear()` |
| `Translation[]` | `find_translations(locale: String, exact: bool) const` |
| [String](class_string.md) | `get_locale_override() const` |
| [Translation](class_translation.md) | `get_translation_object(locale: String) const` |
| `Translation[]` | `get_translations() const` |
| [bool](class_bool.md) | `has_translation(translation: Translation) const` |
| [bool](class_bool.md) | `has_translation_for_locale(locale: String, exact: bool) const` |
| [StringName](class_stringname.md) | `pseudolocalize(message: StringName) const` |
| `void` | `remove_translation(translation: Translation)` |
| `void` | `set_locale_override(locale: String)` |
| [StringName](class_stringname.md) | `translate(message: StringName, context: StringName = &"") const` |
| [StringName](class_stringname.md) | `translate_plural(message: StringName, message_plural: StringName, n: int, context: StringName = &"") const` |

## Property Descriptions

### `enabled` (`bool`)

If `true`, translation is enabled. Otherwise, `translate` and `translate_plural` will return the input message unchanged regardless of the current locale.

### `pseudolocalization_accents_enabled` (`bool`)

Replace all characters with their accented variants during pseudolocalization.
			**Note:** Updating this property does not automatically update texts in the scene tree. Please propagate the `MainLoop.NOTIFICATION_TRANSLATION_CHANGED` notification manually after you have finished modifying pseudolocalization related options.

### `pseudolocalization_double_vowels_enabled` (`bool`)

Double vowels in strings during pseudolocalization to simulate the lengthening of text due to localization.
			**Note:** Updating this property does not automatically update texts in the scene tree. Please propagate the `MainLoop.NOTIFICATION_TRANSLATION_CHANGED` notification manually after you have finished modifying pseudolocalization related options.

### `pseudolocalization_enabled` (`bool`)

If `true`, enables pseudolocalization for the project. This can be used to spot untranslatable strings or layout issues that may occur once the project is localized to languages that have longer strings than the source language.
			**Note:** Updating this property does not automatically update texts in the scene tree. Please propagate the `MainLoop.NOTIFICATION_TRANSLATION_CHANGED` notification manually after you have finished modifying pseudolocalization related options.

### `pseudolocalization_expansion_ratio` (`float`)

The expansion ratio to use during pseudolocalization. A value of `0.3` is sufficient for most practical purposes, and will increase the length of each string by 30%.
			**Note:** Updating this property does not automatically update texts in the scene tree. Please propagate the `MainLoop.NOTIFICATION_TRANSLATION_CHANGED` notification manually after you have finished modifying pseudolocalization related options.

### `pseudolocalization_fake_bidi_enabled` (`bool`)

If `true`, emulate bidirectional (right-to-left) text when pseudolocalization is enabled. This can be used to spot issues with RTL layout and UI mirroring that will crop up if the project is localized to RTL languages such as Arabic or Hebrew.
			**Note:** Updating this property does not automatically update texts in the scene tree. Please propagate the `MainLoop.NOTIFICATION_TRANSLATION_CHANGED` notification manually after you have finished modifying pseudolocalization related options.

### `pseudolocalization_override_enabled` (`bool`)

Replace all characters in the string with `*`. Useful for finding non-localizable strings.
			**Note:** Updating this property does not automatically update texts in the scene tree. Please propagate the `MainLoop.NOTIFICATION_TRANSLATION_CHANGED` notification manually after you have finished modifying pseudolocalization related options.

### `pseudolocalization_prefix` (`String`)

Prefix that will be prepended to the pseudolocalized string.
			**Note:** Updating this property does not automatically update texts in the scene tree. Please propagate the `MainLoop.NOTIFICATION_TRANSLATION_CHANGED` notification manually after you have finished modifying pseudolocalization related options.

### `pseudolocalization_skip_placeholders_enabled` (`bool`)

Skip placeholders for string formatting like `%s` or `%f` during pseudolocalization. Useful to identify strings which need additional control characters to display correctly.
			**Note:** Updating this property does not automatically update texts in the scene tree. Please propagate the `MainLoop.NOTIFICATION_TRANSLATION_CHANGED` notification manually after you have finished modifying pseudolocalization related options.

### `pseudolocalization_suffix` (`String`)

Suffix that will be appended to the pseudolocalized string.
			**Note:** Updating this property does not automatically update texts in the scene tree. Please propagate the `MainLoop.NOTIFICATION_TRANSLATION_CHANGED` notification manually after you have finished modifying pseudolocalization related options.

## Method Descriptions

### `add_translation(translation: Translation)`

Adds a translation.

### `clear()`

Removes all translations.

### `find_translations(locale: String, exact: bool) const`

Returns the [Translation](class_translation.md) instances that match `locale` (see `TranslationServer.compare_locales`). If `exact` is `true`, only instances whose locale exactly equals `locale` will be returned.

### `get_locale_override() const`

Returns the locale override of the domain. Returns an empty string if locale override is disabled.

### `get_translation_object(locale: String) const`

Returns the [Translation](class_translation.md) instance that best matches `locale`. Returns `null` if there are no matches.

### `get_translations() const`

Returns all available [Translation](class_translation.md) instances as added by `add_translation`.

### `has_translation(translation: Translation) const`

Returns `true` if this translation domain contains the given `translation`.

### `has_translation_for_locale(locale: String, exact: bool) const`

Returns `true` if there are any [Translation](class_translation.md) instances that match `locale` (see `TranslationServer.compare_locales`). If `exact` is `true`, only instances whose locale exactly equals `locale` are considered.

### `pseudolocalize(message: StringName) const`

Returns the pseudolocalized string based on the `message` passed in.

### `remove_translation(translation: Translation)`

Removes the given translation.

### `set_locale_override(locale: String)`

Sets the locale override of the domain.
				If `locale` is an empty string, locale override is disabled. Otherwise, `locale` will be standardized to match known locales (e.g. `en-US` would be matched to `en_US`).
				**Note:** Calling this method does not automatically update texts in the scene tree. Please propagate the `MainLoop.NOTIFICATION_TRANSLATION_CHANGED` signal manually.

### `translate(message: StringName, context: StringName = &"") const`

Returns the current locale's translation for the given message and context.

### `translate_plural(message: StringName, message_plural: StringName, n: int, context: StringName = &"") const`

Returns the current locale's translation for the given message, plural message and context.
				The number `n` is the number or quantity of the plural object. It will be used to guide the translation system to fetch the correct plural form for the selected language.

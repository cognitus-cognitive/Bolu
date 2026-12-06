# Translation

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A language translation that maps a collection of strings to their individual translations.**

## Description

[Translation](class_translation.md) maps a collection of strings to their individual translations, and also provides convenience methods for pluralization.
		A [Translation](class_translation.md) consists of messages. A message is identified by its context and untranslated string. Unlike `gettext`(https://www.gnu.org/software/gettext/), using an empty context string in Bolu means not using any context.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `locale` | `"en"` |
| [String](class_string.md) | `plural_rules_override` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [StringName](class_stringname.md) | `_get_message(src_message: StringName, context: StringName) virtual const` |
| [StringName](class_stringname.md) | `_get_plural_message(src_message: StringName, src_plural_message: StringName, n: int, context: StringName) virtual const` |
| `void` | `add_message(src_message: StringName, xlated_message: StringName, context: StringName = &"")` |
| `void` | `add_plural_message(src_message: StringName, xlated_messages: PackedStringArray, context: StringName = &"")` |
| `void` | `erase_message(src_message: StringName, context: StringName = &"")` |
| [StringName](class_stringname.md) | `get_message(src_message: StringName, context: StringName = &"") const` |
| [int](class_int.md) | `get_message_count() const` |
| [PackedStringArray](class_packedstringarray.md) | `get_message_list() const` |
| [StringName](class_stringname.md) | `get_plural_message(src_message: StringName, src_plural_message: StringName, n: int, context: StringName = &"") const` |
| [PackedStringArray](class_packedstringarray.md) | `get_translated_message_list() const` |

## Property Descriptions

### `locale` (`String`)

The locale of the translation.

### `plural_rules_override` (`String`)

The plural rules string to enforce. See [GNU gettext](https://www.gnu.org/software/gettext/manual/html_node/Plural-forms.html) for examples and more info.
			If empty or invalid, default plural rules from `TranslationServer.get_plural_rules` are used. The English plural rules are used as a fallback.

## Method Descriptions

### `_get_message(src_message: StringName, context: StringName) virtual const`

Virtual method to override `get_message`.

### `_get_plural_message(src_message: StringName, src_plural_message: StringName, n: int, context: StringName) virtual const`

Virtual method to override `get_plural_message`.

### `add_message(src_message: StringName, xlated_message: StringName, context: StringName = &"")`

Adds a message if nonexistent, followed by its translation.
				An additional context could be used to specify the translation context or differentiate polysemic words.

### `add_plural_message(src_message: StringName, xlated_messages: PackedStringArray, context: StringName = &"")`

Adds a message involving plural translation if nonexistent, followed by its translation.
				An additional context could be used to specify the translation context or differentiate polysemic words.

### `erase_message(src_message: StringName, context: StringName = &"")`

Erases a message.

### `get_message(src_message: StringName, context: StringName = &"") const`

Returns a message's translation.

### `get_message_count() const`

Returns the number of existing messages.

### `get_message_list() const`

Returns the keys of all messages, that is, the context and untranslated strings of each message.
				**Note:** If a message does not use a context, the corresponding element is the untranslated string. Otherwise, the corresponding element is the context and untranslated string separated by the EOT character (`U+0004`). This is done for compatibility purposes.
				
for key in translation.get_message_list():
					var p = key.find("\u0004")
					if p == -1:
						var untranslated = key
						print("Message %s" % untranslated)
					else:
						var context = key.substr(0, p)
						var untranslated = key.substr(p + 1)
						print("Message %s with context %s" % [untranslated, context])

### `get_plural_message(src_message: StringName, src_plural_message: StringName, n: int, context: StringName = &"") const`

Returns a message's translation involving plurals.
				The number `n` is the number or quantity of the plural object. It will be used to guide the translation system to fetch the correct plural form for the selected language.
				**Note:** Plurals are only supported in [gettext-based translations (PO)](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/i18n/localization_using_gettext.html), not CSV.

### `get_translated_message_list() const`

Returns all the translated strings.

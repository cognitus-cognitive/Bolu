# RichTextEffect

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A custom effect for a [RichTextLabel](class_richtextlabel.md).**

## Description

A custom effect for a [RichTextLabel](class_richtextlabel.md), which can be loaded in the [RichTextLabel](class_richtextlabel.md) inspector or using `RichTextLabel.install_effect`.
		**Note:** For a [RichTextEffect](class_richtexteffect.md) to be usable, a BBCode tag must be defined as a member variable called `bbcode` in the script.
		
[gdscript skip-lint]
		# The RichTextEffect will be usable like this: ``example`Some text[/example]`
		var bbcode = "example"
		[/gdscript]
		[csharp skip-lint]
		// The RichTextEffect will be usable like this: ``example`Some text[/example]`
		string bbcode = "example";
		[/csharp]

		**Note:** As soon as a [RichTextLabel](class_richtextlabel.md) contains at least one [RichTextEffect](class_richtexteffect.md), it will continuously process the effect unless the project is paused. This may impact battery life negatively.

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `_process_custom_fx(char_fx: CharFXTransform) virtual const` |

## Method Descriptions

### `_process_custom_fx(char_fx: CharFXTransform) virtual const`

Override this method to modify properties in `char_fx`. The method must return `true` if the character could be transformed successfully. If the method returns `false`, it will skip transformation to avoid displaying broken text.

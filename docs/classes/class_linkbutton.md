# LinkButton

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [BaseButton](class_basebutton.md)

**A button that represents a link.**

## Description

A button that represents a link. This type of button is primarily used for interactions that cause a context change (like linking to a web page).
		See also [BaseButton](class_basebutton.md) which contains common properties and methods associated with this node.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `ellipsis_char` | `"…"` |
| [int](class_int.md) | `focus_mode` | `3` |
| [String](class_string.md) | `language` | `""` |
| [int](class_int.md) | `mouse_default_cursor_shape` | `2` |
| [int](class_int.md) | `structured_text_bidi_override` | `0` |
| [Array](class_array.md) | `structured_text_bidi_override_options` | `[]` |
| [String](class_string.md) | `text` | `""` |
| [int](class_int.md) | `text_direction` | `0` |
| [int](class_int.md) | `text_overrun_behavior` | `0` |
| [int](class_int.md) | `underline` | `0` |
| [String](class_string.md) | `uri` | `""` |

## Enumerations & Constants

- [UnderlineMode] `UNDERLINE_MODE_ALWAYS = 0` — The LinkButton will always show an underline at the bottom of its text.
- [UnderlineMode] `UNDERLINE_MODE_ON_HOVER = 1` — The LinkButton will show an underline at the bottom of its text when the mouse cursor is over it.
- [UnderlineMode] `UNDERLINE_MODE_NEVER = 2` — The LinkButton will never show an underline at the bottom of its text.

## Property Descriptions

### `ellipsis_char` (`String`)

Ellipsis character used for text clipping.

### `language` (`String`)

Language code used for line-breaking and text shaping algorithms. If left empty, the current locale is used instead.

### `structured_text_bidi_override` (`int`)

Set BiDi algorithm override for the structured text.

### `structured_text_bidi_override_options` (`Array`)

Set additional options for BiDi override.

### `text` (`String`)

The button's text that will be displayed inside the button's area.

### `text_direction` (`int`)

Base text writing direction.

### `text_overrun_behavior` (`int`)

Sets the clipping behavior when the text exceeds the node's bounding rectangle.

### `underline` (`int`)

The underline mode to use for the text.

### `uri` (`String`)

The `URI`(https://en.wikipedia.org/wiki/Uniform_Resource_Identifier) for this [LinkButton](class_linkbutton.md). If set to a valid URI, pressing the button opens the URI using the operating system's default program for the protocol (via `OS.shell_open`). HTTP and HTTPS URLs open the default web browser.
			

```gdscript
uri = "https://godotengine.org"  # Opens the URL in the default web browser.
			uri = "C:\SomeFolder"  # Opens the file explorer at the given path.
			uri = "C:\SomeImage.png"  # Opens the given image in the default viewing app.
```

			
```csharp
Uri = "https://godotengine.org"; // Opens the URL in the default web browser.
			Uri = "C:\SomeFolder"; // Opens the file explorer at the given path.
			Uri = "C:\SomeImage.png"; // Opens the given image in the default viewing app.
```

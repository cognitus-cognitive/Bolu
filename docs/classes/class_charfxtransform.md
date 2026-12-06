# CharFXTransform

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Controls how an individual character will be displayed in a [RichTextEffect](class_richtexteffect.md).**

## Description

By setting various properties on this object, you can control how individual characters will be displayed in a [RichTextEffect](class_richtexteffect.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Color](class_color.md) | `color` | `Color(0, 0, 0, 1)` |
| [float](class_float.md) | `elapsed_time` | `0.0` |
| [Dictionary](class_dictionary.md) | `env` | `{}` |
| [RID](class_rid.md) | `font` | `RID()` |
| [int](class_int.md) | `glyph_count` | `0` |
| [int](class_int.md) | `glyph_flags` | `0` |
| [int](class_int.md) | `glyph_index` | `0` |
| [Vector2](class_vector2.md) | `offset` | `Vector2(0, 0)` |
| [bool](class_bool.md) | `outline` | `false` |
| [Vector2i](class_vector2i.md) | `range` | `Vector2i(0, 0)` |
| [int](class_int.md) | `relative_index` | `0` |
| [Transform2D](class_transform2d.md) | `transform` | `Transform2D(1, 0, 0, 1, 0, 0)` |
| [bool](class_bool.md) | `visible` | `true` |

## Property Descriptions

### `color` (`Color`)

The color the character will be drawn with.

### `elapsed_time` (`float`)

The time elapsed since the [RichTextLabel](class_richtextlabel.md) was added to the scene tree (in seconds). Time stops when the [RichTextLabel](class_richtextlabel.md) is paused (see `Node.process_mode`). Resets when the text in the [RichTextLabel](class_richtextlabel.md) is changed.
			**Note:** Time still passes while the [RichTextLabel](class_richtextlabel.md) is hidden.

### `env` (`Dictionary`)

Contains the arguments passed in the opening BBCode tag. By default, arguments are strings; if their contents match a type such as [bool](class_bool.md), [int](class_int.md) or [float](class_float.md), they will be converted automatically. Color codes in the form `#rrggbb` or `#rgb` will be converted to an opaque [Color](class_color.md). String arguments may not contain spaces, even if they're quoted. If present, quotes will also be present in the final string.
			For example, the opening BBCode tag `[example foo=hello bar=true baz=42 color=#ffffff]` will map to the following [Dictionary](class_dictionary.md):
			
{"foo": "hello", "bar": true, "baz": 42, "color": Color(1, 1, 1, 1)}

### `font` (`RID`)

[TextServer](class_textserver.md) RID of the font used to render glyph, this value can be used with `TextServer.font_*` methods to retrieve font information.
			**Note:** Read-only. Setting this property won't affect drawing.

### `glyph_count` (`int`)

Number of glyphs in the grapheme cluster. This value is set in the first glyph of a cluster.
			**Note:** Read-only. Setting this property won't affect drawing.

### `glyph_flags` (`int`)

Glyph flags. See `TextServer.GraphemeFlag` for more info.
			**Note:** Read-only. Setting this property won't affect drawing.

### `glyph_index` (`int`)

Glyph index specific to the `font`. If you want to replace this glyph, use `TextServer.font_get_glyph_index` with `font` to get a new glyph index for a single character.

### `offset` (`Vector2`)

The position offset the character will be drawn with (in pixels).

### `outline` (`bool`)

If `true`, FX transform is called for outline drawing.
			**Note:** Read-only. Setting this property won't affect drawing.

### `range` (`Vector2i`)

Absolute character range in the string, corresponding to the glyph.
			**Note:** Read-only. Setting this property won't affect drawing.

### `relative_index` (`int`)

The character offset of the glyph, relative to the current [RichTextEffect](class_richtexteffect.md) custom block.
			**Note:** Read-only. Setting this property won't affect drawing.

### `transform` (`Transform2D`)

The current transform of the current glyph. It can be overridden (for example, by driving the position and rotation from a curve). You can also alter the existing value to apply transforms on top of other effects.

### `visible` (`bool`)

If `true`, the character will be drawn. If `false`, the character will be hidden. Characters around hidden characters will reflow to take the space of hidden characters. If this is not desired, set their `color` to `Color(1, 1, 1, 0)` instead.

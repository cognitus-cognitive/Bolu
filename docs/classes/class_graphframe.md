# GraphFrame

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [GraphElement](class_graphelement.md)

**GraphFrame is a special [GraphElement](class_graphelement.md) that can be used to organize other [GraphElement](class_graphelement.md)s inside a [GraphEdit](class_graphedit.md).**

## Description

GraphFrame is a special [GraphElement](class_graphelement.md) to which other [GraphElement](class_graphelement.md)s can be attached. It can be configured to automatically resize to enclose all attached [GraphElement](class_graphelement.md)s. If the frame is moved, all the attached [GraphElement](class_graphelement.md)s inside it will be moved as well.
		A GraphFrame is always kept behind the connection layer and other [GraphElement](class_graphelement.md)s inside a [GraphEdit](class_graphedit.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `autoshrink_enabled` | `true` |
| [int](class_int.md) | `autoshrink_margin` | `40` |
| [int](class_int.md) | `drag_margin` | `16` |
| [int](class_int.md) | `mouse_filter` | `0` |
| [Color](class_color.md) | `tint_color` | `Color(0.3, 0.3, 0.3, 0.75)` |
| [bool](class_bool.md) | `tint_color_enabled` | `false` |
| [String](class_string.md) | `title` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [HBoxContainer](class_hboxcontainer.md) | `get_titlebar_hbox()` |

## Signals

- **`autoshrink_changed()`** — Emitted when `autoshrink_enabled` or `autoshrink_margin` changes.

## Property Descriptions

### `autoshrink_enabled` (`bool`)

If `true`, the frame's rect will be adjusted automatically to enclose all attached [GraphElement](class_graphelement.md)s.

### `autoshrink_margin` (`int`)

The margin around the attached nodes that is used to calculate the size of the frame when `autoshrink_enabled` is `true`.

### `drag_margin` (`int`)

The margin inside the frame that can be used to drag the frame.

### `tint_color` (`Color`)

The color of the frame when `tint_color_enabled` is `true`.

### `tint_color_enabled` (`bool`)

If `true`, the tint color will be used to tint the frame.

### `title` (`String`)

Title of the frame.

## Method Descriptions

### `get_titlebar_hbox()`

Returns the [HBoxContainer](class_hboxcontainer.md) used for the title bar, only containing a [Label](class_label.md) for displaying the title by default.
				This can be used to add custom controls to the title bar such as option or close buttons.

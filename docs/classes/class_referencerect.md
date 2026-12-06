# ReferenceRect

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Control](class_control.md)

**A rectangular box for designing UIs.**

## Description

A rectangular box that displays only a colored border around its rectangle (see `Control.get_rect`). It can be used to visualize the extents of a [Control](class_control.md) node, for testing purposes.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Color](class_color.md) | `border_color` | `Color(1, 0, 0, 1)` |
| [float](class_float.md) | `border_width` | `1.0` |
| [bool](class_bool.md) | `editor_only` | `true` |

## Property Descriptions

### `border_color` (`Color`)

Sets the border color of the [ReferenceRect](class_referencerect.md).

### `border_width` (`float`)

Sets the border width of the [ReferenceRect](class_referencerect.md). The border grows both inwards and outwards with respect to the rectangle box.

### `editor_only` (`bool`)

If `true`, the [ReferenceRect](class_referencerect.md) will only be visible while in editor. Otherwise, [ReferenceRect](class_referencerect.md) will be visible in the running project.

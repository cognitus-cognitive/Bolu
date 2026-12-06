# StyleBoxLine

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [StyleBox](class_stylebox.md)

**A [StyleBox](class_stylebox.md) that displays a single line of a given color and thickness.**

## Description

A [StyleBox](class_stylebox.md) that displays a single line of a given color and thickness. The line can be either horizontal or vertical. Useful for separators.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Color](class_color.md) | `color` | `Color(0, 0, 0, 1)` |
| [float](class_float.md) | `grow_begin` | `1.0` |
| [float](class_float.md) | `grow_end` | `1.0` |
| [int](class_int.md) | `thickness` | `1` |
| [bool](class_bool.md) | `vertical` | `false` |

## Property Descriptions

### `color` (`Color`)

The line's color.

### `grow_begin` (`float`)

The number of pixels the line will extend before the [StyleBoxLine](class_styleboxline.md)'s bounds. If set to a negative value, the line will begin inside the [StyleBoxLine](class_styleboxline.md)'s bounds.

### `grow_end` (`float`)

The number of pixels the line will extend past the [StyleBoxLine](class_styleboxline.md)'s bounds. If set to a negative value, the line will end inside the [StyleBoxLine](class_styleboxline.md)'s bounds.

### `thickness` (`int`)

The line's thickness in pixels.

### `vertical` (`bool`)

If `true`, the line will be vertical. If `false`, the line will be horizontal.

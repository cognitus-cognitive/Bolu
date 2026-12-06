# ColorPalette

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A resource class for managing a palette of colors, which can be loaded and saved using [ColorPicker](class_colorpicker.md).**

## Description

The [ColorPalette](class_colorpalette.md) resource is designed to store and manage a collection of colors. This resource is useful in scenarios where a predefined set of colors is required, such as for creating themes, designing user interfaces, or managing game assets. The built-in [ColorPicker](class_colorpicker.md) control can also make use of [ColorPalette](class_colorpalette.md) without additional code.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [PackedColorArray](class_packedcolorarray.md) | `colors` | `PackedColorArray()` |

## Property Descriptions

### `colors` (`PackedColorArray`)

A [PackedColorArray](class_packedcolorarray.md) containing the colors in the palette.

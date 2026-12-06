# AspectRatioContainer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Container](class_container.md)

**A container that preserves the proportions of its child controls.**

## Description

A container type that arranges its child controls in a way that preserves their proportions automatically when the container is resized. Useful when a container has a dynamic size and the child nodes must adjust their sizes accordingly without losing their aspect ratios.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `alignment_horizontal` | `1` |
| [int](class_int.md) | `alignment_vertical` | `1` |
| [float](class_float.md) | `ratio` | `1.0` |
| [int](class_int.md) | `stretch_mode` | `2` |

## Enumerations & Constants

- [StretchMode] `STRETCH_WIDTH_CONTROLS_HEIGHT = 0` — The height of child controls is automatically adjusted based on the width of the container.
- [StretchMode] `STRETCH_HEIGHT_CONTROLS_WIDTH = 1` — The width of child controls is automatically adjusted based on the height of the container.
- [StretchMode] `STRETCH_FIT = 2` — The bounding rectangle of child controls is automatically adjusted to fit inside the container while keeping the aspect ratio.
- [StretchMode] `STRETCH_COVER = 3` — The width and height of child controls is automatically adjusted to make their bounding rectangle cover the entire area of the container while keeping the aspect ratio.
			When the bounding rectangle of child controls exceed the container's size and `Control.clip_contents` is enabled, this allows to show only the container's area restricted by its own bounding rectangle.
- [AlignmentMode] `ALIGNMENT_BEGIN = 0` — Aligns child controls with the beginning (left or top) of the container.
- [AlignmentMode] `ALIGNMENT_CENTER = 1` — Aligns child controls with the center of the container.
- [AlignmentMode] `ALIGNMENT_END = 2` — Aligns child controls with the end (right or bottom) of the container.

## Property Descriptions

### `alignment_horizontal` (`int`)

Specifies the horizontal relative position of child controls.

### `alignment_vertical` (`int`)

Specifies the vertical relative position of child controls.

### `ratio` (`float`)

The aspect ratio to enforce on child controls. This is the width divided by the height. The ratio depends on the `stretch_mode`.

### `stretch_mode` (`int`)

The stretch mode used to align child controls.

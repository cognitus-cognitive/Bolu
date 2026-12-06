# ProgressBar

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Range](class_range.md)

**A control used for visual representation of a percentage.**

## Description

A control used for visual representation of a percentage. Shows the fill percentage in the center. Can also be used to show indeterminate progress. For more fill modes, use [TextureProgressBar](class_textureprogressbar.md) instead.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `editor_preview_indeterminate` | `—` |
| [int](class_int.md) | `fill_mode` | `0` |
| [bool](class_bool.md) | `indeterminate` | `false` |
| [bool](class_bool.md) | `show_percentage` | `true` |

## Enumerations & Constants

- [FillMode] `FILL_BEGIN_TO_END = 0` — The progress bar fills from begin to end horizontally, according to the language direction. If `Control.is_layout_rtl` returns `false`, it fills from left to right, and if it returns `true`, it fills from right to left.
- [FillMode] `FILL_END_TO_BEGIN = 1` — The progress bar fills from end to begin horizontally, according to the language direction. If `Control.is_layout_rtl` returns `false`, it fills from right to left, and if it returns `true`, it fills from left to right.
- [FillMode] `FILL_TOP_TO_BOTTOM = 2` — The progress fills from top to bottom.
- [FillMode] `FILL_BOTTOM_TO_TOP = 3` — The progress fills from bottom to top.

## Property Descriptions

### `editor_preview_indeterminate` (`bool`)

If `false`, the `indeterminate` animation will be paused in the editor.

### `fill_mode` (`int`)

The fill direction. See `FillMode` for possible values.

### `indeterminate` (`bool`)

When set to `true`, the progress bar indicates that something is happening with an animation, but does not show the fill percentage or value.

### `show_percentage` (`bool`)

If `true`, the fill percentage is displayed on the bar.

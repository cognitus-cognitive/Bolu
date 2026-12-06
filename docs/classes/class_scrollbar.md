# ScrollBar

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Range](class_range.md)

**Abstract base class for scrollbars.**

## Description

Abstract base class for scrollbars, typically used to navigate through content that extends beyond the visible area of a control. Scrollbars are [Range](class_range.md)-based controls.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `custom_step` | `-1.0` |
| [int](class_int.md) | `focus_mode` | `3` |
| [float](class_float.md) | `step` | `0.0` |

## Signals

- **`scrolling()`** — Emitted when the scrollbar is being scrolled.

## Property Descriptions

### `custom_step` (`float`)

Overrides the step used when clicking increment and decrement buttons or when using arrow keys when the [ScrollBar](class_scrollbar.md) is focused.

# Popup

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Window](class_window.md)

**Base class for contextual windows and panels with fixed position.**

## Description

[Popup](class_popup.md) is a base class for contextual windows and panels with fixed position. It's a modal by default (see `Window.popup_window`) and provides methods for implementing custom popup behavior.
		**Note:** [Popup](class_popup.md) is invisible by default. To make it visible, call one of the `popup_*` methods from [Window](class_window.md) on the node, such as `Window.popup_centered_clamped`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `borderless` | `true` |
| [bool](class_bool.md) | `maximize_disabled` | `true` |
| [bool](class_bool.md) | `minimize_disabled` | `true` |
| [bool](class_bool.md) | `popup_window` | `true` |
| [bool](class_bool.md) | `popup_wm_hint` | `true` |
| [bool](class_bool.md) | `transient` | `true` |
| [bool](class_bool.md) | `unresizable` | `true` |
| [bool](class_bool.md) | `visible` | `false` |
| [bool](class_bool.md) | `wrap_controls` | `true` |

## Signals

- **`popup_hide()`** — Emitted when the popup is hidden.

## Property Descriptions

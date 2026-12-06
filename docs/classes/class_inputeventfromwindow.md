# InputEventFromWindow

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [InputEvent](class_inputevent.md)

**Abstract base class for [Viewport](class_viewport.md)-based input events.**

## Description

InputEventFromWindow represents events specifically received by windows. This includes mouse events, keyboard events in focused windows or touch screen actions.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `window_id` | `0` |

## Property Descriptions

### `window_id` (`int`)

The ID of a [Window](class_window.md) that received this event.

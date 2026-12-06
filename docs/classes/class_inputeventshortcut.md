# InputEventShortcut

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [InputEvent](class_inputevent.md)

**Represents a triggered keyboard [Shortcut](class_shortcut.md).**

## Description

InputEventShortcut is a special event that can be received in `Node._input`, `Node._shortcut_input`, and `Node._unhandled_input`. It is typically sent by the editor's Command Palette to trigger actions, but can also be sent manually using `Viewport.push_input`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Shortcut](class_shortcut.md) | `shortcut` | `—` |

## Property Descriptions

### `shortcut` (`Shortcut`)

The [Shortcut](class_shortcut.md) represented by this event. Its `Shortcut.matches_event` method will always return `true` for this event.

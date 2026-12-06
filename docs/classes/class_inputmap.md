# InputMap

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**A singleton that manages all [InputEventAction](class_inputeventaction.md)s.**

## Description

Manages all [InputEventAction](class_inputeventaction.md) which can be created/modified from the project settings menu **Project > Project Settings > Input Map** or in code with `add_action` and `action_add_event`. See `Node._input`.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `action_add_event(action: StringName, event: InputEvent)` |
| `void` | `action_erase_event(action: StringName, event: InputEvent)` |
| `void` | `action_erase_events(action: StringName)` |
| [float](class_float.md) | `action_get_deadzone(action: StringName)` |
| `InputEvent[]` | `action_get_events(action: StringName)` |
| [bool](class_bool.md) | `action_has_event(action: StringName, event: InputEvent)` |
| `void` | `action_set_deadzone(action: StringName, deadzone: float)` |
| `void` | `add_action(action: StringName, deadzone: float = 0.2)` |
| `void` | `erase_action(action: StringName)` |
| [bool](class_bool.md) | `event_is_action(event: InputEvent, action: StringName, exact_match: bool = false) const` |
| [String](class_string.md) | `get_action_description(action: StringName) const` |
| `StringName[]` | `get_actions()` |
| [bool](class_bool.md) | `has_action(action: StringName) const` |
| `void` | `load_from_project_settings()` |

## Signals

- **`project_settings_loaded()`** — Emitted when the [ProjectSettings](class_projectsettings.md) [InputMap](class_inputmap.md) has been loaded.

## Method Descriptions

### `action_add_event(action: StringName, event: InputEvent)`

Adds an [InputEvent](class_inputevent.md) to an action. This [InputEvent](class_inputevent.md) will trigger the action.

### `action_erase_event(action: StringName, event: InputEvent)`

Removes an [InputEvent](class_inputevent.md) from an action.

### `action_erase_events(action: StringName)`

Removes all events from an action.

### `action_get_deadzone(action: StringName)`

Returns a deadzone value for the action.

### `action_get_events(action: StringName)`

Returns an array of [InputEvent](class_inputevent.md)s associated with a given action.
				**Note:** When used in the editor (e.g. a tool script or [EditorPlugin](class_editorplugin.md)), this method will return events for the editor action. If you want to access your project's input binds from the editor, read the `input/*` settings from [ProjectSettings](class_projectsettings.md).

### `action_has_event(action: StringName, event: InputEvent)`

Returns `true` if the action has the given [InputEvent](class_inputevent.md) associated with it.

### `action_set_deadzone(action: StringName, deadzone: float)`

Sets a deadzone value for the action.

### `add_action(action: StringName, deadzone: float = 0.2)`

Adds an empty action to the [InputMap](class_inputmap.md) with a configurable `deadzone`.
				An [InputEvent](class_inputevent.md) can then be added to this action with `action_add_event`.

### `erase_action(action: StringName)`

Removes an action from the [InputMap](class_inputmap.md).

### `event_is_action(event: InputEvent, action: StringName, exact_match: bool = false) const`

Returns `true` if the given event is part of an existing action. This method ignores keyboard modifiers if the given [InputEvent](class_inputevent.md) is not pressed (for proper release detection). See `action_has_event` if you don't want this behavior.
				If `exact_match` is `false`, it ignores additional input modifiers for [InputEventKey](class_inputeventkey.md) and [InputEventMouseButton](class_inputeventmousebutton.md) events, and the direction for [InputEventJoypadMotion](class_inputeventjoypadmotion.md) events.

### `get_action_description(action: StringName) const`

Returns the human-readable description of the given action.

### `get_actions()`

Returns an array of all actions in the [InputMap](class_inputmap.md).

### `has_action(action: StringName) const`

Returns `true` if the [InputMap](class_inputmap.md) has a registered action with the given name.

### `load_from_project_settings()`

Clears all [InputEventAction](class_inputeventaction.md) in the [InputMap](class_inputmap.md) and load it anew from [ProjectSettings](class_projectsettings.md).

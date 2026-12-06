# InputEventAction

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [InputEvent](class_inputevent.md)

**An input event type for actions.**

## Description

Contains a generic action which can be targeted from several types of inputs. Actions and their events can be set in the **Input Map** tab in **Project > Project Settings**, or with the [InputMap](class_inputmap.md) class.
		**Note:** Unlike the other [InputEvent](class_inputevent.md) subclasses which map to unique physical events, this virtual one is not emitted by the engine. This class is useful to emit actions manually with `Input.parse_input_event`, which are then received in `Node._input`. To check if a physical event matches an action from the Input Map, use `InputEvent.is_action` and `InputEvent.is_action_pressed`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [StringName](class_stringname.md) | `action` | `&""` |
| [int](class_int.md) | `event_index` | `-1` |
| [bool](class_bool.md) | `pressed` | `false` |
| [float](class_float.md) | `strength` | `1.0` |

## Property Descriptions

### `action` (`StringName`)

The action's name. This is usually the name of an existing action in the [InputMap](class_inputmap.md) which you want this custom event to match.

### `event_index` (`int`)

The real event index in action this event corresponds to (from events defined for this action in the [InputMap](class_inputmap.md)). If `-1`, a unique ID will be used and actions pressed with this ID will need to be released with another [InputEventAction](class_inputeventaction.md).

### `pressed` (`bool`)

If `true`, the action's state is pressed. If `false`, the action's state is released.

### `strength` (`float`)

The action's strength between 0 and 1. This value is considered as equal to 0 if pressed is `false`. The event strength allows faking analog joypad motion events, by specifying how strongly the joypad axis is bent or pressed.

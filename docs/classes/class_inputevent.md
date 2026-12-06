# InputEvent

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Abstract base class for input events.**

## Description

Abstract base class of all types of input events. See `Node._input`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `device` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `accumulate(with_event: InputEvent)` |
| [String](class_string.md) | `as_text() const` |
| [float](class_float.md) | `get_action_strength(action: StringName, exact_match: bool = false) const` |
| [bool](class_bool.md) | `is_action(action: StringName, exact_match: bool = false) const` |
| [bool](class_bool.md) | `is_action_pressed(action: StringName, allow_echo: bool = false, exact_match: bool = false) const` |
| [bool](class_bool.md) | `is_action_released(action: StringName, exact_match: bool = false) const` |
| [bool](class_bool.md) | `is_action_type() const` |
| [bool](class_bool.md) | `is_canceled() const` |
| [bool](class_bool.md) | `is_echo() const` |
| [bool](class_bool.md) | `is_match(event: InputEvent, exact_match: bool = true) const` |
| [bool](class_bool.md) | `is_pressed() const` |
| [bool](class_bool.md) | `is_released() const` |
| [InputEvent](class_inputevent.md) | `xformed_by(xform: Transform2D, local_ofs: Vector2 = Vector2(0, 0)) const` |

## Enumerations & Constants

- `DEVICE_ID_EMULATION = -1` — Device ID used for emulated mouse input from a touchscreen, or for emulated touch input from a mouse. This can be used to distinguish emulated mouse input from physical mouse input, or emulated touch input from physical touch input.
- `DEVICE_ID_KEYBOARD = 16` — Device ID used for input from a keyboard. This can be used to distinguish keyboard input events from joypad input events.
- `DEVICE_ID_MOUSE = 32` — Device ID used for input from a mouse. This can be used to distinguish mouse input events from joypad input events.

## Property Descriptions

### `device` (`int`)

The event's device ID.
			**Note:** `device` can be negative for special use cases that don't refer to devices physically present on the system. See `DEVICE_ID_EMULATION`.

## Method Descriptions

### `accumulate(with_event: InputEvent)`

Returns `true` if the given input event and this input event can be added together (only for events of type [InputEventMouseMotion](class_inputeventmousemotion.md)).
				The given input event's position, global position and speed will be copied. The resulting `relative` is a sum of both events. Both events' modifiers have to be identical.

### `as_text() const`

Returns a [String](class_string.md) representation of the event.

### `get_action_strength(action: StringName, exact_match: bool = false) const`

Returns a value between 0.0 and 1.0 depending on the given actions' state. Useful for getting the value of events of type [InputEventJoypadMotion](class_inputeventjoypadmotion.md).
				If `exact_match` is `false`, it ignores additional input modifiers for [InputEventKey](class_inputeventkey.md) and [InputEventMouseButton](class_inputeventmousebutton.md) events, and the direction for [InputEventJoypadMotion](class_inputeventjoypadmotion.md) events.

### `is_action(action: StringName, exact_match: bool = false) const`

Returns `true` if this input event matches a pre-defined action of any type.
				If `exact_match` is `false`, it ignores additional input modifiers for [InputEventKey](class_inputeventkey.md) and [InputEventMouseButton](class_inputeventmousebutton.md) events, and the direction for [InputEventJoypadMotion](class_inputeventjoypadmotion.md) events.

### `is_action_pressed(action: StringName, allow_echo: bool = false, exact_match: bool = false) const`

Returns `true` if the given action matches this event and is being pressed (and is not an echo event for [InputEventKey](class_inputeventkey.md) events, unless `allow_echo` is `true`). Not relevant for events of type [InputEventMouseMotion](class_inputeventmousemotion.md) or [InputEventScreenDrag](class_inputeventscreendrag.md).
				If `exact_match` is `false`, it ignores additional input modifiers for [InputEventKey](class_inputeventkey.md) and [InputEventMouseButton](class_inputeventmousebutton.md) events, and the direction for [InputEventJoypadMotion](class_inputeventjoypadmotion.md) events.
				**Note:** Due to keyboard ghosting, `is_action_pressed` may return `false` even if one of the action's keys is pressed. See [Input examples](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/inputs/input_examples.html#keyboard-events) in the documentation for more information.

### `is_action_released(action: StringName, exact_match: bool = false) const`

Returns `true` if the given action matches this event and is released (i.e. not pressed). Not relevant for events of type [InputEventMouseMotion](class_inputeventmousemotion.md) or [InputEventScreenDrag](class_inputeventscreendrag.md).
				If `exact_match` is `false`, it ignores additional input modifiers for [InputEventKey](class_inputeventkey.md) and [InputEventMouseButton](class_inputeventmousebutton.md) events, and the direction for [InputEventJoypadMotion](class_inputeventjoypadmotion.md) events.

### `is_action_type() const`

Returns `true` if this input event's type is one that can be assigned to an input action: [InputEventKey](class_inputeventkey.md), [InputEventMouseButton](class_inputeventmousebutton.md), [InputEventJoypadButton](class_inputeventjoypadbutton.md), [InputEventJoypadMotion](class_inputeventjoypadmotion.md), [InputEventAction](class_inputeventaction.md). Returns `false` for all other input event types.

### `is_canceled() const`

Returns `true` if this input event has been canceled.

### `is_echo() const`

Returns `true` if this input event is an echo event (only for events of type [InputEventKey](class_inputeventkey.md)). An echo event is a repeated key event sent when the user is holding down the key. Any other event type returns `false`.
				**Note:** The rate at which echo events are sent is typically around 20 events per second (after holding down the key for roughly half a second). However, the key repeat delay/speed can be changed by the user or disabled entirely in the operating system settings. To ensure your project works correctly on all configurations, do not assume the user has a specific key repeat configuration in your project's behavior.

### `is_match(event: InputEvent, exact_match: bool = true) const`

Returns `true` if the specified `event` matches this event. Only valid for action events, which include key ([InputEventKey](class_inputeventkey.md)), button ([InputEventMouseButton](class_inputeventmousebutton.md) or [InputEventJoypadButton](class_inputeventjoypadbutton.md)), axis [InputEventJoypadMotion](class_inputeventjoypadmotion.md), and action ([InputEventAction](class_inputeventaction.md)) events.
				If `exact_match` is `false`, the check ignores additional input modifiers for [InputEventKey](class_inputeventkey.md) and [InputEventMouseButton](class_inputeventmousebutton.md) events, and the direction for [InputEventJoypadMotion](class_inputeventjoypadmotion.md) events.
				**Note:** This method only considers the event configuration (such as the keyboard key or the joypad axis), not state information like `is_pressed`, `is_released`, `is_echo`, or `is_canceled`.

### `is_pressed() const`

Returns `true` if this input event is pressed. Not relevant for events of type [InputEventMouseMotion](class_inputeventmousemotion.md) or [InputEventScreenDrag](class_inputeventscreendrag.md).
				**Note:** Due to keyboard ghosting, `is_pressed` may return `false` even if one of the action's keys is pressed. See [Input examples](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/inputs/input_examples.html#keyboard-events) in the documentation for more information.

### `is_released() const`

Returns `true` if this input event is released. Not relevant for events of type [InputEventMouseMotion](class_inputeventmousemotion.md) or [InputEventScreenDrag](class_inputeventscreendrag.md).

### `xformed_by(xform: Transform2D, local_ofs: Vector2 = Vector2(0, 0)) const`

Returns a copy of the given input event which has been offset by `local_ofs` and transformed by `xform`. Relevant for events of type [InputEventMouseButton](class_inputeventmousebutton.md), [InputEventMouseMotion](class_inputeventmousemotion.md), [InputEventScreenTouch](class_inputeventscreentouch.md), [InputEventScreenDrag](class_inputeventscreendrag.md), [InputEventMagnifyGesture](class_inputeventmagnifygesture.md) and [InputEventPanGesture](class_inputeventpangesture.md).

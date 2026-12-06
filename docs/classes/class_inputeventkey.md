# InputEventKey

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [InputEventWithModifiers](class_inputeventwithmodifiers.md)

**Represents a key on a keyboard being pressed or released.**

## Description

An input event for keys on a keyboard. Supports key presses, key releases and `echo` events. It can also be received in `Node._unhandled_key_input`.
		**Note:** Events received from the keyboard usually have all properties set. Event mappings should have only one of the `keycode`, `physical_keycode` or `unicode` set.
		When events are compared, properties are checked in the following priority - `keycode`, `physical_keycode` and `unicode`. Events with the first matching value will be considered equal.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `echo` | `false` |
| [int](class_int.md) | `key_label` | `0` |
| [int](class_int.md) | `keycode` | `0` |
| [int](class_int.md) | `location` | `0` |
| [int](class_int.md) | `physical_keycode` | `0` |
| [bool](class_bool.md) | `pressed` | `false` |
| [int](class_int.md) | `unicode` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [String](class_string.md) | `as_text_key_label() const` |
| [String](class_string.md) | `as_text_keycode() const` |
| [String](class_string.md) | `as_text_location() const` |
| [String](class_string.md) | `as_text_physical_keycode() const` |
| [int](class_int.md) | `get_key_label_with_modifiers() const` |
| [int](class_int.md) | `get_keycode_with_modifiers() const` |
| [int](class_int.md) | `get_physical_keycode_with_modifiers() const` |

## Property Descriptions

### `echo` (`bool`)

If `true`, the key was already pressed before this event. An echo event is a repeated key event sent when the user is holding down the key.
			**Note:** The rate at which echo events are sent is typically around 20 events per second (after holding down the key for roughly half a second). However, the key repeat delay/speed can be changed by the user or disabled entirely in the operating system settings. To ensure your project works correctly on all configurations, do not assume the user has a specific key repeat configuration in your project's behavior.

### `key_label` (`int`)

Represents the localized label printed on the key in the current keyboard layout, which corresponds to one of the `Key` constants or any valid Unicode character. Key labels are meant for key prompts.
			For keyboard layouts with a single label on the key, it is equivalent to `keycode`.
			To get a human-readable representation of the [InputEventKey](class_inputeventkey.md), use `OS.get_keycode_string(event.key_label)` where `event` is the [InputEventKey](class_inputeventkey.md).
			
```gdscript
+-----+ +-----+
			| Q   | | Q   | - "Q" - keycode
			|   Й | |  ض | - "Й" and "ض" - key_label
			+-----+ +-----+
```

### `keycode` (`int`)

Latin label printed on the key in the current keyboard layout, which corresponds to one of the `Key` constants. Key codes are meant for shortcuts expressed with a standard Latin keyboard, such as `Ctrl + S` for a "Save" shortcut.
			To get a human-readable representation of the [InputEventKey](class_inputeventkey.md), use `OS.get_keycode_string(event.keycode)` where `event` is the [InputEventKey](class_inputeventkey.md).
			
```gdscript
+-----+ +-----+
			| Q   | | Q   | - "Q" - keycode
			|   Й | |  ض | - "Й" and "ض" - key_label
			+-----+ +-----+
```

### `location` (`int`)

Represents the location of a key which has both left and right versions, such as `Shift` or `Alt`.

### `physical_keycode` (`int`)

Represents the physical location of a key on the 101/102-key US QWERTY keyboard, which corresponds to one of the `Key` constants. Physical key codes meant for game input, such as WASD movement, where only the location of the keys is important.
			To get a human-readable representation of the [InputEventKey](class_inputeventkey.md), use `OS.get_keycode_string` in combination with `DisplayServer.keyboard_get_keycode_from_physical` or `DisplayServer.keyboard_get_label_from_physical`:
			

```gdscript
func _input(event):
				if event is InputEventKey:
					var keycode = DisplayServer.keyboard_get_keycode_from_physical(event.physical_keycode)
					var label = DisplayServer.keyboard_get_label_from_physical(event.physical_keycode)
					print(OS.get_keycode_string(keycode))
					print(OS.get_keycode_string(label))
```

			
```csharp
public override void _Input(InputEvent @event)
			{
				if (@event is InputEventKey inputEventKey)
				{
					var keycode = DisplayServer.KeyboardGetKeycodeFromPhysical(inputEventKey.PhysicalKeycode);
					var label = DisplayServer.KeyboardGetLabelFromPhysical(inputEventKey.PhysicalKeycode);
					GD.Print(OS.GetKeycodeString(keycode));
					GD.Print(OS.GetKeycodeString(label));
				}
			}
```

### `pressed` (`bool`)

If `true`, the key's state is pressed. If `false`, the key's state is released.

### `unicode` (`int`)

The key Unicode character code (when relevant), shifted by modifier keys. Unicode character codes for composite characters and complex scripts may not be available unless IME input mode is active. See `Window.set_ime_active` for more information. Unicode character codes are meant for text input.
			**Note:** This property is set by the engine only for a pressed event. If the event is sent by an IME or a virtual keyboard, no corresponding key released event is sent.

## Method Descriptions

### `as_text_key_label() const`

Returns a [String](class_string.md) representation of the event's `key_label` and modifiers.

### `as_text_keycode() const`

Returns a [String](class_string.md) representation of the event's `keycode` and modifiers.

### `as_text_location() const`

Returns a [String](class_string.md) representation of the event's `location`. This will be a blank string if the event is not specific to a location.

### `as_text_physical_keycode() const`

Returns a [String](class_string.md) representation of the event's `physical_keycode` and modifiers.

### `get_key_label_with_modifiers() const`

Returns the localized key label combined with modifier keys such as `Shift` or `Alt`. See also [InputEventWithModifiers](class_inputeventwithmodifiers.md).
				To get a human-readable representation of the [InputEventKey](class_inputeventkey.md) with modifiers, use `OS.get_keycode_string(event.get_key_label_with_modifiers())` where `event` is the [InputEventKey](class_inputeventkey.md).

### `get_keycode_with_modifiers() const`

Returns the Latin keycode combined with modifier keys such as `Shift` or `Alt`. See also [InputEventWithModifiers](class_inputeventwithmodifiers.md).
				To get a human-readable representation of the [InputEventKey](class_inputeventkey.md) with modifiers, use `OS.get_keycode_string(event.get_keycode_with_modifiers())` where `event` is the [InputEventKey](class_inputeventkey.md).

### `get_physical_keycode_with_modifiers() const`

Returns the physical keycode combined with modifier keys such as `Shift` or `Alt`. See also [InputEventWithModifiers](class_inputeventwithmodifiers.md).
				To get a human-readable representation of the [InputEventKey](class_inputeventkey.md) with modifiers, use `OS.get_keycode_string(event.get_physical_keycode_with_modifiers())` where `event` is the [InputEventKey](class_inputeventkey.md).

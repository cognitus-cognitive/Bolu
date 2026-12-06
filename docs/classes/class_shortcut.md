# Shortcut

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A shortcut for binding input.**

## Description

Shortcuts (also known as hotkeys) are containers of [InputEvent](class_inputevent.md) resources. They are commonly used to interact with a [Control](class_control.md) element from an [InputEvent](class_inputevent.md).
		One shortcut can contain multiple [InputEvent](class_inputevent.md) resources, making it possible to trigger one action with multiple different inputs.
		**Example:** Capture the `Ctrl + S` shortcut using a [Shortcut](class_shortcut.md) resource:
		

```gdscript
extends Node

		var save_shortcut = Shortcut.new()
		func _ready():
			var key_event = InputEventKey.new()
			key_event.keycode = KEY_S
			key_event.ctrl_pressed = true
			key_event.command_or_control_autoremap = true # Swaps Ctrl for Command on Mac.
			save_shortcut.events = `key_event`

		func _input(event):
			if save_shortcut.matches_event(event) and event.is_pressed() and not event.is_echo():
				print("Save shortcut pressed!")
				get_viewport().set_input_as_handled()
```

		
```csharp
using Bolu;

		public partial class MyNode : Node
		{
			private readonly Shortcut _saveShortcut = new Shortcut();

			public override void _Ready()
			{
				InputEventKey keyEvent = new InputEventKey
				{
					Keycode = Key.S,
					CtrlPressed = true,
					CommandOrControlAutoremap = true, // Swaps Ctrl for Command on Mac.
				};

				_saveShortcut.Events = `keyEvent`;
			}

			public override void _Input(InputEvent @event)
			{
				if (@event is InputEventKey keyEvent &&
					_saveShortcut.MatchesEvent(@event) &&
					keyEvent.Pressed && !keyEvent.Echo)
				{
					GD.Print("Save shortcut pressed!");
					GetViewport().SetInputAsHandled();
				}
			}
		}
```

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Array](class_array.md) | `events` | `[]` |

## Methods

| Return | Signature |
| :--- | :--- |
| [String](class_string.md) | `get_as_text() const` |
| [bool](class_bool.md) | `has_valid_event() const` |
| [bool](class_bool.md) | `matches_event(event: InputEvent) const` |

## Property Descriptions

### `events` (`Array`)

The shortcut's [InputEvent](class_inputevent.md) array.
			Generally the [InputEvent](class_inputevent.md) used is an [InputEventKey](class_inputeventkey.md), though it can be any [InputEvent](class_inputevent.md), including an [InputEventAction](class_inputeventaction.md).

## Method Descriptions

### `get_as_text() const`

Returns the shortcut's first valid [InputEvent](class_inputevent.md) as a [String](class_string.md).

### `has_valid_event() const`

Returns whether `events` contains an [InputEvent](class_inputevent.md) which is valid.

### `matches_event(event: InputEvent) const`

Returns whether any [InputEvent](class_inputevent.md) in `events` equals `event`. This uses `InputEvent.is_match` to compare events.

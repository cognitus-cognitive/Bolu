# EditorDebuggerPlugin

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**A base class to implement debugger plugins.**

## Description

[EditorDebuggerPlugin](class_editordebuggerplugin.md) provides functions related to the editor side of the debugger.
		To interact with the debugger, an instance of this class must be added to the editor via `EditorPlugin.add_debugger_plugin`.
		Once added, the `_setup_session` callback will be called for every [EditorDebuggerSession](class_editordebuggersession.md) available to the plugin, and when new ones are created (the sessions may be inactive during this stage).
		You can retrieve the available [EditorDebuggerSession](class_editordebuggersession.md)s via `get_sessions` or get a specific one via `get_session`.
		

```gdscript
@tool
		extends EditorPlugin

		class ExampleEditorDebugger extends EditorDebuggerPlugin:

			func _has_capture(capture):
				# Return true if you wish to handle messages with the prefix "my_plugin:".
				return capture == "my_plugin"

			func _capture(message, data, session_id):
				if message == "my_plugin:ping":
					get_session(session_id).send_message("my_plugin:echo", data)
					return true
				return false

			func _setup_session(session_id):
				# Add a new tab in the debugger session UI containing a label.
				var label = Label.new()
				label.name = "Example plugin" # Will be used as the tab title.
				label.text = "Example plugin"
				var session = get_session(session_id)
				# Listens to the session started and stopped signals.
				session.started.connect(func (): print("Session started"))
				session.stopped.connect(func (): print("Session stopped"))
				session.add_session_tab(label)

		var debugger = ExampleEditorDebugger.new()

		func _enter_tree():
			add_debugger_plugin(debugger)

		func _exit_tree():
			remove_debugger_plugin(debugger)
```

		To connect on the running game side, use the [EngineDebugger](class_enginedebugger.md) singleton:
		

```gdscript
extends Node

		func _ready():
			EngineDebugger.register_message_capture("my_plugin", _capture)
			EngineDebugger.send_message("my_plugin:ping", ["test"])

		func _capture(message, data):
			# Note that the "my_plugin:" prefix is not used here.
			if message == "echo":
				prints("Echo received:", data)
				return true
			return false
```

		**Note:** While the game is running, `@GlobalScope.print` and similar functions *called in the editor* do not print anything, the Output Log prints only game messages.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_breakpoint_set_in_tree(script: Script, line: int, enabled: bool) virtual` |
| `void` | `_breakpoints_cleared_in_tree() virtual` |
| [bool](class_bool.md) | `_capture(message: String, data: Array, session_id: int) virtual` |
| `void` | `_goto_script_line(script: Script, line: int) virtual` |
| [bool](class_bool.md) | `_has_capture(capture: String) virtual const` |
| `void` | `_setup_session(session_id: int) virtual` |
| [EditorDebuggerSession](class_editordebuggersession.md) | `get_session(id: int)` |
| [Array](class_array.md) | `get_sessions()` |

## Method Descriptions

### `_breakpoint_set_in_tree(script: Script, line: int, enabled: bool) virtual`

Override this method to be notified when a breakpoint is set in the editor.

### `_breakpoints_cleared_in_tree() virtual`

Override this method to be notified when all breakpoints are cleared in the editor.

### `_capture(message: String, data: Array, session_id: int) virtual`

Override this method to process incoming messages. The `session_id` is the ID of the [EditorDebuggerSession](class_editordebuggersession.md) that received the `message`. Use `get_session` to retrieve the session. This method should return `true` if the message is recognized.

### `_goto_script_line(script: Script, line: int) virtual`

Override this method to be notified when a breakpoint line has been clicked in the debugger breakpoint panel.

### `_has_capture(capture: String) virtual const`

Override this method to enable receiving messages from the debugger. If `capture` is "my_message" then messages starting with "my_message:" will be passed to the `_capture` method.

### `_setup_session(session_id: int) virtual`

Override this method to be notified whenever a new [EditorDebuggerSession](class_editordebuggersession.md) is created. Note that the session may be inactive during this stage.

### `get_session(id: int)`

Returns the [EditorDebuggerSession](class_editordebuggersession.md) with the given `id`.

### `get_sessions()`

Returns an array of [EditorDebuggerSession](class_editordebuggersession.md) currently available to this debugger plugin.
				**Note:** Sessions in the array may be inactive, check their state via `EditorDebuggerSession.is_active`.

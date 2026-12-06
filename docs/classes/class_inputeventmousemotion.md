# InputEventMouseMotion

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [InputEventMouse](class_inputeventmouse.md)

**Represents a mouse or a pen movement.**

## Description

Stores information about a mouse or a pen motion. This includes relative position, absolute position, and velocity. See `Node._input`.
		**Note:** By default, this event is only emitted once per frame rendered at most. If you need more precise input reporting, set `Input.use_accumulated_input` to `false` to make events emitted as often as possible. If you use InputEventMouseMotion to draw lines, consider using `Geometry2D.bresenham_line` as well to avoid visible gaps in lines if the user is moving the mouse quickly.
		**Note:** This event may be emitted even when the mouse hasn't moved, either by the operating system or by Bolu itself. If you really need to know if the mouse has moved (e.g. to suppress displaying a tooltip), you should check that `relative.is_zero_approx()` is `false`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `pen_inverted` | `false` |
| [float](class_float.md) | `pressure` | `0.0` |
| [Vector2](class_vector2.md) | `relative` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `screen_relative` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `screen_velocity` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `tilt` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `velocity` | `Vector2(0, 0)` |

## Property Descriptions

### `pen_inverted` (`bool`)

Returns `true` when using the eraser end of a stylus pen.
			**Note:** This property is implemented on Linux, macOS and Windows.

### `pressure` (`float`)

Represents the pressure the user puts on the pen. Ranges from `0.0` to `1.0`.

### `relative` (`Vector2`)

The mouse position relative to the previous position (position at the last frame).
			**Note:** Since [InputEventMouseMotion](class_inputeventmousemotion.md) may only be emitted when the mouse moves, it is not possible to reliably detect when the mouse has stopped moving by checking this property. A separate, short timer may be necessary.
			**Note:** `relative` is automatically scaled according to the content scale factor, which is defined by the project's stretch mode settings. This means mouse sensitivity will appear different depending on resolution when using `relative` in a script that handles mouse aiming with the `Input.MOUSE_MODE_CAPTURED` mouse mode. To avoid this, use `screen_relative` instead.

### `screen_relative` (`Vector2`)

The unscaled mouse position relative to the previous position in the coordinate system of the screen (position at the last frame).
			**Note:** Since [InputEventMouseMotion](class_inputeventmousemotion.md) may only be emitted when the mouse moves, it is not possible to reliably detect when the mouse has stopped moving by checking this property. A separate, short timer may be necessary.
			**Note:** This coordinate is *not* scaled according to the content scale factor or calls to `InputEvent.xformed_by`. This should be preferred over `relative` for mouse aiming when using the `Input.MOUSE_MODE_CAPTURED` mouse mode, regardless of the project's stretch mode.

### `screen_velocity` (`Vector2`)

The unscaled mouse velocity in pixels per second in screen coordinates. This velocity is *not* scaled according to the content scale factor or calls to `InputEvent.xformed_by`.
			**Note:** In `Input.MOUSE_MODE_CAPTURED` mode, `screen_velocity` returns `(0, 0)` because the mouse cursor is hidden and locked. Use `screen_relative` for mouse aiming using the `Input.MOUSE_MODE_CAPTURED` mouse mode.

### `tilt` (`Vector2`)

Represents the angles of tilt of the pen. Positive X-coordinate value indicates a tilt to the right. Positive Y-coordinate value indicates a tilt toward the user. Ranges from `-1.0` to `1.0` for both axes.

### `velocity` (`Vector2`)

The mouse velocity in pixels per second.
			**Note:** `velocity` is automatically scaled according to the content scale factor, which is defined by the project's stretch mode settings. That means mouse sensitivity may appear different depending on resolution.
			**Note:** In `Input.MOUSE_MODE_CAPTURED` mode, `velocity` returns `(0, 0)` because the mouse cursor is hidden and locked. Use `screen_relative` for mouse aiming using the `Input.MOUSE_MODE_CAPTURED` mouse mode.

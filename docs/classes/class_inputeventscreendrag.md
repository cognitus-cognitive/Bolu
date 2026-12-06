# InputEventScreenDrag

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [InputEventFromWindow](class_inputeventfromwindow.md)

**Represents a screen drag event.**

## Description

Stores information about screen drag events. See `Node._input`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `index` | `0` |
| [bool](class_bool.md) | `pen_inverted` | `false` |
| [Vector2](class_vector2.md) | `position` | `Vector2(0, 0)` |
| [float](class_float.md) | `pressure` | `0.0` |
| [Vector2](class_vector2.md) | `relative` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `screen_relative` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `screen_velocity` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `tilt` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `velocity` | `Vector2(0, 0)` |

## Property Descriptions

### `index` (`int`)

The drag event index in the case of a multi-drag event.

### `pen_inverted` (`bool`)

Returns `true` when using the eraser end of a stylus pen.

### `position` (`Vector2`)

The drag position in the viewport the node is in, using the coordinate system of this viewport.

### `pressure` (`float`)

Represents the pressure the user puts on the pen. Ranges from `0.0` to `1.0`.

### `relative` (`Vector2`)

The drag position relative to the previous position (position at the last frame).
			**Note:** `relative` is automatically scaled according to the content scale factor, which is defined by the project's stretch mode settings. This means touch sensitivity will appear different depending on resolution when using `relative` in a script that handles touch aiming. To avoid this, use `screen_relative` instead.

### `screen_relative` (`Vector2`)

The unscaled drag position relative to the previous position in screen coordinates (position at the last frame). This position is *not* scaled according to the content scale factor or calls to `InputEvent.xformed_by`. This should be preferred over `relative` for touch aiming regardless of the project's stretch mode.

### `screen_velocity` (`Vector2`)

The unscaled drag velocity in pixels per second in screen coordinates. This velocity is *not* scaled according to the content scale factor or calls to `InputEvent.xformed_by`. This should be preferred over `velocity` for touch aiming regardless of the project's stretch mode.

### `tilt` (`Vector2`)

Represents the angles of tilt of the pen. Positive X-coordinate value indicates a tilt to the right. Positive Y-coordinate value indicates a tilt toward the user. Ranges from `-1.0` to `1.0` for both axes.

### `velocity` (`Vector2`)

The drag velocity.
			**Note:** `velocity` is automatically scaled according to the content scale factor, which is defined by the project's stretch mode settings. This means touch sensitivity will appear different depending on resolution when using `velocity` in a script that handles touch aiming. To avoid this, use `screen_velocity` instead.

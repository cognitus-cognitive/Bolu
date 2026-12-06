# VirtualJoystick

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Control](class_control.md)

**A virtual joystick control for touchscreen devices.**

## Description

A customizable on-screen joystick control designed for touchscreen devices. It allows users to provide directional input by dragging a virtual tip within a defined circular area.
		This control can simulate directional actions (see `action_up`, `action_down`, `action_left`, and `action_right`), which are triggered when the joystick is moved in the corresponding directions.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [StringName](class_stringname.md) | `action_down` | `&"ui_down"` |
| [StringName](class_stringname.md) | `action_left` | `&"ui_left"` |
| [StringName](class_stringname.md) | `action_right` | `&"ui_right"` |
| [StringName](class_stringname.md) | `action_up` | `&"ui_up"` |
| [float](class_float.md) | `clampzone_ratio` | `1.0` |
| [float](class_float.md) | `deadzone_ratio` | `0.0` |
| [Vector2](class_vector2.md) | `initial_offset_ratio` | `Vector2(0.5, 0.5)` |
| [int](class_int.md) | `joystick_mode` | `0` |
| [float](class_float.md) | `joystick_size` | `100.0` |
| [float](class_float.md) | `tip_size` | `50.0` |
| [int](class_int.md) | `visibility_mode` | `0` |

## Signals

- **`flick_canceled()`** — Emitted when the tip enters the deadzone after being outside of it.
- **`flicked(input_vector: Vector2)`** — Emitted when the tip moved outside the deadzone and the joystick is released. The `input_vector` contains the last input direction and strength before release. Its length is between `0.0` and `1.0`.
- **`pressed()`** — Emitted when the joystick is pressed.
- **`released(input_vector: Vector2)`** — Emitted when the joystick is released. The `input_vector` is the final input direction and strength, with a length between `0.0` and `1.0`.
- **`tapped()`** — Emitted when the joystick is released without moving the tip.

## Enumerations & Constants

- [JoystickMode] `JOYSTICK_FIXED = 0` — The joystick doesn't move.
- [JoystickMode] `JOYSTICK_DYNAMIC = 1` — The joystick is moved to the initial touch position as long as it's within the joystick's bounds. It moves back to its original position when released.
- [JoystickMode] `JOYSTICK_FOLLOWING = 2` — The joystick is moved to the initial touch position as long as it's within the joystick's bounds. It will follow the touch input if it goes outside the joystick's range. It moves back to its original position when released.
- [VisibilityMode] `VISIBILITY_ALWAYS = 0` — The joystick is always visible.
- [VisibilityMode] `VISIBILITY_WHEN_TOUCHED = 1` — The joystick is only visible when being touched.

## Property Descriptions

### `action_down` (`StringName`)

The action to trigger when the joystick is moved down.

### `action_left` (`StringName`)

The action to trigger when the joystick is moved left.

### `action_right` (`StringName`)

The action to trigger when the joystick is moved right.

### `action_up` (`StringName`)

The action to trigger when the joystick is moved up.

### `clampzone_ratio` (`float`)

The multiplier applied to the joystick's radius that defines the clamp zone.
			This zone limits how far the joystick tip can move from its center before being clamped.
			A value of `1.0` means the tip can move up to the edge of the joystick's visual size.
			In `JOYSTICK_FOLLOWING` mode, this radius also determines how far the finger can move before the joystick base starts following the touch input.

### `deadzone_ratio` (`float`)

The ratio of the joystick size that defines the joystick deadzone. The joystick tip must move beyond this ratio before being considered active.
			This deadzone is applied before triggering input actions and affects the joystick's input vector and all related signals.
			Note that input actions may also define their own deadzones in the InputMap. If both are set, the joystick deadzone is applied first, followed by the action's deadzone.
			By default, this value is `0.0`, meaning the joystick does not apply its own deadzone and relies entirely on the InputMap action deadzones.

### `initial_offset_ratio` (`Vector2`)

The initial position of the joystick as a ratio of the control's size. `(0, 0)` is top-left and `(1, 1)` is bottom-right.

### `joystick_mode` (`int`)

The joystick mode to use.

### `joystick_size` (`float`)

The size of the joystick in pixels.

### `tip_size` (`float`)

The size of the joystick tip in pixels.

### `visibility_mode` (`int`)

The visibility mode to use.

# XRPositionalTracker

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [XRTracker](class_xrtracker.md)

**A tracked object.**

## Description

An instance of this object represents a device that is tracked, such as a controller or anchor point. HMDs aren't represented here as they are handled internally.
		As controllers are turned on and the [XRInterface](class_xrinterface.md) detects them, instances of this object are automatically added to this list of active tracking objects accessible through the [XRServer](class_xrserver.md).
		The [XRNode3D](class_xrnode3d.md) and [XRAnchor3D](class_xranchor3d.md) both consume objects of this type and should be used in your project. The positional trackers are just under-the-hood objects that make this all work. These are mostly exposed so that GDExtension-based interfaces can interact with them.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `hand` | `0` |
| [String](class_string.md) | `profile` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Variant](class_variant.md) | `get_input(name: StringName) const` |
| [XRPose](class_xrpose.md) | `get_pose(name: StringName) const` |
| [bool](class_bool.md) | `has_pose(name: StringName) const` |
| `void` | `invalidate_pose(name: StringName)` |
| `void` | `set_input(name: StringName, value: Variant)` |
| `void` | `set_pose(name: StringName, transform: Transform3D, linear_velocity: Vector3, angular_velocity: Vector3, tracking_confidence: int)` |

## Signals

- **`button_pressed(action_name: String)`** — Emitted when a button on this tracker is pressed. Note that many XR runtimes allow other inputs to be mapped to buttons.
- **`button_released(action_name: String)`** — Emitted when a button on this tracker is released.
- **`input_float_changed(action_name: String, value: float)`** — Emitted when a trigger or similar input on this tracker changes value.
- **`input_vector2_changed(action_name: String, vector: Vector2)`** — Emitted when a thumbstick or thumbpad on this tracker moves.
- **`pose_changed(pose: XRPose)`** — Emitted when the state of a pose tracked by this tracker changes.
- **`pose_lost_tracking(pose: XRPose)`** — Emitted when a pose tracked by this tracker stops getting updated tracking data.
- **`profile_changed(role: String)`** — Emitted when the profile of our tracker changes.

## Enumerations & Constants

- [TrackerHand] `TRACKER_HAND_UNKNOWN = 0` — The hand this tracker is held in is unknown or not applicable.
- [TrackerHand] `TRACKER_HAND_LEFT = 1` — This tracker is the left hand controller.
- [TrackerHand] `TRACKER_HAND_RIGHT = 2` — This tracker is the right hand controller.
- [TrackerHand] `TRACKER_HAND_MAX = 3` — Represents the size of the `TrackerHand` enum.

## Property Descriptions

### `hand` (`int`)

Defines which hand this tracker relates to.

### `profile` (`String`)

The profile associated with this tracker, interface dependent but will indicate the type of controller being tracked.

## Method Descriptions

### `get_input(name: StringName) const`

Returns an input for this tracker. It can return a boolean, float or [Vector2](class_vector2.md) value depending on whether the input is a button, trigger or thumbstick/thumbpad.

### `get_pose(name: StringName) const`

Returns the current [XRPose](class_xrpose.md) state object for the bound `name` pose.

### `has_pose(name: StringName) const`

Returns `true` if the tracker is available and is currently tracking the bound `name` pose.

### `invalidate_pose(name: StringName)`

Marks this pose as invalid, we don't clear the last reported state but it allows users to decide if trackers need to be hidden if we lose tracking or just remain at their last known position.

### `set_input(name: StringName, value: Variant)`

Changes the value for the given input. This method is called by an [XRInterface](class_xrinterface.md) implementation and should not be used directly.

### `set_pose(name: StringName, transform: Transform3D, linear_velocity: Vector3, angular_velocity: Vector3, tracking_confidence: int)`

Sets the transform, linear velocity, angular velocity and tracking confidence for the given pose. This method is called by an [XRInterface](class_xrinterface.md) implementation and should not be used directly.

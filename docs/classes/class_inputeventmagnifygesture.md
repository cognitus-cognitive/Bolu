# InputEventMagnifyGesture

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [InputEventGesture](class_inputeventgesture.md)

**Represents a magnifying touch gesture.**

## Description

Stores the factor of a magnifying touch gesture. This is usually performed when the user pinches the touch screen and used for zooming in/out.
		**Note:** On Android, this requires the `ProjectSettings.input_devices/pointing/android/enable_pan_and_scale_gestures` project setting to be enabled.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `factor` | `1.0` |

## Property Descriptions

### `factor` (`float`)

The amount (or delta) of the event. This value is closer to `1.0` the slower the gesture is performed.

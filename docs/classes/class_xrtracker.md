# XRTracker

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**A tracked object.**

## Description

This object is the base of all XR trackers.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `description` | `""` |
| [StringName](class_stringname.md) | `name` | `&"Unknown"` |
| [int](class_int.md) | `type` | `128` |

## Property Descriptions

### `description` (`String`)

The description of this tracker.

### `name` (`StringName`)

The unique name of this tracker. The trackers that are available differ between various XR runtimes and can often be configured by the user. Bolu maintains a number of reserved names that it expects the [XRInterface](class_xrinterface.md) to implement if applicable:
			- `"head"` identifies the [XRPositionalTracker](class_xrpositionaltracker.md) of the player's head
			- `"left_hand"` identifies the [XRControllerTracker](class_xrcontrollertracker.md) in the player's left hand
			- `"right_hand"` identifies the [XRControllerTracker](class_xrcontrollertracker.md) in the player's right hand
			- `"/user/hand_tracker/left"` identifies the [XRHandTracker](class_xrhandtracker.md) for the player's left hand
			- `"/user/hand_tracker/right"` identifies the [XRHandTracker](class_xrhandtracker.md) for the player's right hand
			- `"/user/body_tracker"` identifies the [XRBodyTracker](class_xrbodytracker.md) for the player's body
			- `"/user/face_tracker"` identifies the [XRFaceTracker](class_xrfacetracker.md) for the player's face

### `type` (`int`)

The type of tracker.

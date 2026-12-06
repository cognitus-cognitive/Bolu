# XRHandTracker

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [XRPositionalTracker](class_xrpositionaltracker.md)

**A tracked hand in XR.**

## Description

A hand tracking system will create an instance of this object and add it to the [XRServer](class_xrserver.md). This tracking system will then obtain skeleton data, convert it to the Bolu Humanoid hand skeleton and store this data on the [XRHandTracker](class_xrhandtracker.md) object.
		Use [XRHandModifier3D](class_xrhandmodifier3d.md) to animate a hand mesh using hand tracking data.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `hand` | `1` |
| [int](class_int.md) | `hand_tracking_source` | `0` |
| [bool](class_bool.md) | `has_tracking_data` | `false` |
| [int](class_int.md) | `type` | `16` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Vector3](class_vector3.md) | `get_hand_joint_angular_velocity(joint: int) const` |
| [int](class_int.md) | `get_hand_joint_flags(joint: int) const` |
| [Vector3](class_vector3.md) | `get_hand_joint_linear_velocity(joint: int) const` |
| [float](class_float.md) | `get_hand_joint_radius(joint: int) const` |
| [Transform3D](class_transform3d.md) | `get_hand_joint_transform(joint: int) const` |
| `void` | `set_hand_joint_angular_velocity(joint: int, angular_velocity: Vector3)` |
| `void` | `set_hand_joint_flags(joint: int, flags: int)` |
| `void` | `set_hand_joint_linear_velocity(joint: int, linear_velocity: Vector3)` |
| `void` | `set_hand_joint_radius(joint: int, radius: float)` |
| `void` | `set_hand_joint_transform(joint: int, transform: Transform3D)` |

## Enumerations & Constants

- [HandTrackingSource] `HAND_TRACKING_SOURCE_UNKNOWN = 0` — The source of hand tracking data is unknown.
- [HandTrackingSource] `HAND_TRACKING_SOURCE_UNOBSTRUCTED = 1` — The source of hand tracking data is unobstructed, meaning that an accurate method of hand tracking is used. These include optical hand tracking, data gloves, etc.
- [HandTrackingSource] `HAND_TRACKING_SOURCE_CONTROLLER = 2` — The source of hand tracking data is a controller, meaning that joint positions are inferred from controller inputs.
- [HandTrackingSource] `HAND_TRACKING_SOURCE_NOT_TRACKED = 3` — No hand tracking data is tracked, this either means the hand is obscured, the controller is turned off, or tracking is not supported for the current input type.
- [HandTrackingSource] `HAND_TRACKING_SOURCE_MAX = 4` — Represents the size of the `HandTrackingSource` enum.
- [HandJoint] `HAND_JOINT_PALM = 0` — Palm joint.
- [HandJoint] `HAND_JOINT_WRIST = 1` — Wrist joint.
- [HandJoint] `HAND_JOINT_THUMB_METACARPAL = 2` — Thumb metacarpal joint.
- [HandJoint] `HAND_JOINT_THUMB_PHALANX_PROXIMAL = 3` — Thumb phalanx proximal joint.
- [HandJoint] `HAND_JOINT_THUMB_PHALANX_DISTAL = 4` — Thumb phalanx distal joint.
- [HandJoint] `HAND_JOINT_THUMB_TIP = 5` — Thumb tip joint.
- [HandJoint] `HAND_JOINT_INDEX_FINGER_METACARPAL = 6` — Index finger metacarpal joint.
- [HandJoint] `HAND_JOINT_INDEX_FINGER_PHALANX_PROXIMAL = 7` — Index finger phalanx proximal joint.
- [HandJoint] `HAND_JOINT_INDEX_FINGER_PHALANX_INTERMEDIATE = 8` — Index finger phalanx intermediate joint.
- [HandJoint] `HAND_JOINT_INDEX_FINGER_PHALANX_DISTAL = 9` — Index finger phalanx distal joint.
- [HandJoint] `HAND_JOINT_INDEX_FINGER_TIP = 10` — Index finger tip joint.
- [HandJoint] `HAND_JOINT_MIDDLE_FINGER_METACARPAL = 11` — Middle finger metacarpal joint.
- [HandJoint] `HAND_JOINT_MIDDLE_FINGER_PHALANX_PROXIMAL = 12` — Middle finger phalanx proximal joint.
- [HandJoint] `HAND_JOINT_MIDDLE_FINGER_PHALANX_INTERMEDIATE = 13` — Middle finger phalanx intermediate joint.
- [HandJoint] `HAND_JOINT_MIDDLE_FINGER_PHALANX_DISTAL = 14` — Middle finger phalanx distal joint.
- [HandJoint] `HAND_JOINT_MIDDLE_FINGER_TIP = 15` — Middle finger tip joint.
- [HandJoint] `HAND_JOINT_RING_FINGER_METACARPAL = 16` — Ring finger metacarpal joint.
- [HandJoint] `HAND_JOINT_RING_FINGER_PHALANX_PROXIMAL = 17` — Ring finger phalanx proximal joint.
- [HandJoint] `HAND_JOINT_RING_FINGER_PHALANX_INTERMEDIATE = 18` — Ring finger phalanx intermediate joint.
- [HandJoint] `HAND_JOINT_RING_FINGER_PHALANX_DISTAL = 19` — Ring finger phalanx distal joint.
- [HandJoint] `HAND_JOINT_RING_FINGER_TIP = 20` — Ring finger tip joint.
- [HandJoint] `HAND_JOINT_PINKY_FINGER_METACARPAL = 21` — Pinky finger metacarpal joint.
- [HandJoint] `HAND_JOINT_PINKY_FINGER_PHALANX_PROXIMAL = 22` — Pinky finger phalanx proximal joint.
- [HandJoint] `HAND_JOINT_PINKY_FINGER_PHALANX_INTERMEDIATE = 23` — Pinky finger phalanx intermediate joint.
- [HandJoint] `HAND_JOINT_PINKY_FINGER_PHALANX_DISTAL = 24` — Pinky finger phalanx distal joint.
- [HandJoint] `HAND_JOINT_PINKY_FINGER_TIP = 25` — Pinky finger tip joint.
- [HandJoint] `HAND_JOINT_MAX = 26` — Represents the size of the `HandJoint` enum.
- [HandJointFlags] `HAND_JOINT_FLAG_ORIENTATION_VALID = 1` — The hand joint's orientation data is valid.
- [HandJointFlags] `HAND_JOINT_FLAG_ORIENTATION_TRACKED = 2` — The hand joint's orientation is actively tracked. May not be set if tracking has been temporarily lost.
- [HandJointFlags] `HAND_JOINT_FLAG_POSITION_VALID = 4` — The hand joint's position data is valid.
- [HandJointFlags] `HAND_JOINT_FLAG_POSITION_TRACKED = 8` — The hand joint's position is actively tracked. May not be set if tracking has been temporarily lost.
- [HandJointFlags] `HAND_JOINT_FLAG_LINEAR_VELOCITY_VALID = 16` — The hand joint's linear velocity data is valid.
- [HandJointFlags] `HAND_JOINT_FLAG_ANGULAR_VELOCITY_VALID = 32` — The hand joint's angular velocity data is valid.

## Property Descriptions

### `hand_tracking_source` (`int`)

The source of the hand tracking data.

### `has_tracking_data` (`bool`)

If `true`, the hand tracking data is valid.

## Method Descriptions

### `get_hand_joint_angular_velocity(joint: int) const`

Returns the angular velocity for the given hand joint.

### `get_hand_joint_flags(joint: int) const`

Returns flags about the validity of the tracking data for the given hand joint.

### `get_hand_joint_linear_velocity(joint: int) const`

Returns the linear velocity for the given hand joint.

### `get_hand_joint_radius(joint: int) const`

Returns the radius of the given hand joint.

### `get_hand_joint_transform(joint: int) const`

Returns the transform for the given hand joint.

### `set_hand_joint_angular_velocity(joint: int, angular_velocity: Vector3)`

Sets the angular velocity for the given hand joint.

### `set_hand_joint_flags(joint: int, flags: int)`

Sets flags about the validity of the tracking data for the given hand joint.

### `set_hand_joint_linear_velocity(joint: int, linear_velocity: Vector3)`

Sets the linear velocity for the given hand joint.

### `set_hand_joint_radius(joint: int, radius: float)`

Sets the radius of the given hand joint.

### `set_hand_joint_transform(joint: int, transform: Transform3D)`

Sets the transform for the given hand joint.

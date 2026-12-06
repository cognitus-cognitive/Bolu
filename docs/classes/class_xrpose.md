# XRPose

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**This object contains all data related to a pose on a tracked object.**

## Description

XR runtimes often identify multiple locations on devices such as controllers that are spatially tracked.
		Orientation, location, linear velocity and angular velocity are all provided for each pose by the XR runtime. This object contains this state of a pose.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector3](class_vector3.md) | `angular_velocity` | `Vector3(0, 0, 0)` |
| [bool](class_bool.md) | `has_tracking_data` | `false` |
| [Vector3](class_vector3.md) | `linear_velocity` | `Vector3(0, 0, 0)` |
| [StringName](class_stringname.md) | `name` | `&""` |
| [int](class_int.md) | `tracking_confidence` | `0` |
| [Transform3D](class_transform3d.md) | `transform` | `Transform3D(1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0)` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Transform3D](class_transform3d.md) | `get_adjusted_transform() const` |

## Enumerations & Constants

- [TrackingConfidence] `XR_TRACKING_CONFIDENCE_NONE = 0` — No tracking information is available for this pose.
- [TrackingConfidence] `XR_TRACKING_CONFIDENCE_LOW = 1` — Tracking information may be inaccurate or estimated. For example, with inside out tracking this would indicate a controller may be (partially) obscured.
- [TrackingConfidence] `XR_TRACKING_CONFIDENCE_HIGH = 2` — Tracking information is considered accurate and up to date.

## Property Descriptions

### `angular_velocity` (`Vector3`)

The angular velocity for this pose.

### `has_tracking_data` (`bool`)

If `true` our tracking data is up to date. If `false` we're no longer receiving new tracking data and our state is whatever that last valid state was.

### `linear_velocity` (`Vector3`)

The linear velocity of this pose.

### `name` (`StringName`)

The name of this pose. Usually, this name is derived from an action map set up by the user. Bolu also suggests some pose names that [XRInterface](class_xrinterface.md) objects are expected to implement:
			- `root` is the root location, often used for tracked objects that do not have further nodes.
			- `aim` is the tip of a controller with its orientation pointing outwards, often used for raycasts.
			- `grip` is the location where the user grips the controller.
			- `skeleton` is the root location for a hand mesh, when using hand tracking and an animated skeleton is supplied by the XR runtime.

### `tracking_confidence` (`int`)

The tracking confidence for this pose, provides insight on how accurate the spatial positioning of this record is.

### `transform` (`Transform3D`)

The transform containing the original and transform as reported by the XR runtime.

## Method Descriptions

### `get_adjusted_transform() const`

Returns the `transform` with world scale and our reference frame applied. This is the transform used to position [XRNode3D](class_xrnode3d.md) objects.

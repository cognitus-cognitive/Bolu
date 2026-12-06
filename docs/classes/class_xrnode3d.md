# XRNode3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**A 3D node that has its position automatically updated by the [XRServer](class_xrserver.md).**

## Description

This node can be bound to a specific pose of an [XRPositionalTracker](class_xrpositionaltracker.md) and will automatically have its `Node3D.transform` updated by the [XRServer](class_xrserver.md). Nodes of this type must be added as children of the [XROrigin3D](class_xrorigin3d.md) node.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `physics_interpolation_mode` | `2` |
| [StringName](class_stringname.md) | `pose` | `&"default"` |
| [bool](class_bool.md) | `show_when_tracked` | `false` |
| [StringName](class_stringname.md) | `tracker` | `&""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `get_has_tracking_data() const` |
| [bool](class_bool.md) | `get_is_active() const` |
| [XRPose](class_xrpose.md) | `get_pose()` |
| `void` | `trigger_haptic_pulse(action_name: String, frequency: float, amplitude: float, duration_sec: float, delay_sec: float)` |

## Signals

- **`tracking_changed(tracking: bool)`** — Emitted when the `tracker` starts or stops receiving updated tracking data for the `pose` being tracked. The `tracking` argument indicates whether the tracker is getting updated tracking data.

## Property Descriptions

### `pose` (`StringName`)

The name of the pose we're bound to. Which poses a tracker supports is not known during design time.
			Bolu defines number of standard pose names such as `aim` and `grip` but other may be configured within a given [XRInterface](class_xrinterface.md).

### `show_when_tracked` (`bool`)

Enables showing the node when tracking starts, and hiding the node when tracking is lost.

### `tracker` (`StringName`)

The name of the tracker we're bound to. Which trackers are available is not known during design time.
			Bolu defines a number of standard trackers such as `left_hand` and `right_hand` but others may be configured within a given [XRInterface](class_xrinterface.md).

## Method Descriptions

### `get_has_tracking_data() const`

Returns `true` if the `tracker` has current tracking data for the `pose` being tracked.

### `get_is_active() const`

Returns `true` if the `tracker` has been registered and the `pose` is being tracked.

### `get_pose()`

Returns the [XRPose](class_xrpose.md) containing the current state of the pose being tracked. This gives access to additional properties of this pose.

### `trigger_haptic_pulse(action_name: String, frequency: float, amplitude: float, duration_sec: float, delay_sec: float)`

Triggers a haptic pulse on a device associated with this interface.
				`action_name` is the name of the action for this pulse.
				`frequency` is the frequency of the pulse, set to `0.0` to have the system use a default frequency.
				`amplitude` is the amplitude of the pulse between `0.0` and `1.0`.
				`duration_sec` is the duration of the pulse in seconds.
				`delay_sec` is a delay in seconds before the pulse is given.

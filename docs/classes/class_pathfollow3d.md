# PathFollow3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**Point sampler for a [Path3D](class_path3d.md).**

## Description

This node takes its parent [Path3D](class_path3d.md), and returns the coordinates of a point within it, given a distance from the first vertex.
		It is useful for making other nodes follow a path, without coding the movement pattern. For that, the nodes must be children of this node. The descendant nodes will then move accordingly when setting the `progress` in this node.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `cubic_interp` | `true` |
| [float](class_float.md) | `h_offset` | `0.0` |
| [bool](class_bool.md) | `loop` | `true` |
| [float](class_float.md) | `progress` | `0.0` |
| [float](class_float.md) | `progress_ratio` | `0.0` |
| [int](class_int.md) | `rotation_mode` | `3` |
| [bool](class_bool.md) | `tilt_enabled` | `true` |
| [bool](class_bool.md) | `use_model_front` | `false` |
| [float](class_float.md) | `v_offset` | `0.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Transform3D](class_transform3d.md) | `correct_posture(transform: Transform3D, rotation_mode: int) static` |

## Enumerations & Constants

- [RotationMode] `ROTATION_NONE = 0` — Forbids the PathFollow3D to rotate.
- [RotationMode] `ROTATION_Y = 1` — Allows the PathFollow3D to rotate in the Y axis only.
- [RotationMode] `ROTATION_XY = 2` — Allows the PathFollow3D to rotate in both the X, and Y axes.
- [RotationMode] `ROTATION_XYZ = 3` — Allows the PathFollow3D to rotate in any axis.
- [RotationMode] `ROTATION_ORIENTED = 4` — Uses the up vector information in a [Curve3D](class_curve3d.md) to enforce orientation. This rotation mode requires the [Path3D](class_path3d.md)'s `Curve3D.up_vector_enabled` property to be set to `true`.

## Property Descriptions

### `cubic_interp` (`bool`)

If `true`, the position between two cached points is interpolated cubically, and linearly otherwise.
			The points along the [Curve3D](class_curve3d.md) of the [Path3D](class_path3d.md) are precomputed before use, for faster calculations. The point at the requested offset is then calculated interpolating between two adjacent cached points. This may present a problem if the curve makes sharp turns, as the cached points may not follow the curve closely enough.
			There are two answers to this problem: either increase the number of cached points and increase memory consumption, or make a cubic interpolation between two points at the cost of (slightly) slower calculations.

### `h_offset` (`float`)

The node's offset along the curve.

### `loop` (`bool`)

If `true`, any offset outside the path's length will wrap around, instead of stopping at the ends. Use it for cyclic paths.

### `progress` (`float`)

The distance from the first vertex, measured in 3D units along the path. Changing this value sets this node's position to a point within the path.

### `progress_ratio` (`float`)

The distance from the first vertex, considering 0.0 as the first vertex and 1.0 as the last. This is just another way of expressing the progress within the path, as the progress supplied is multiplied internally by the path's length.
			It can be set or get only if the [PathFollow3D](class_pathfollow3d.md) is the child of a [Path3D](class_path3d.md) which is part of the scene tree, and that this [Path3D](class_path3d.md) has a [Curve3D](class_curve3d.md) with a non-zero length. Otherwise, trying to set this field will print an error, and getting this field will return `0.0`.

### `rotation_mode` (`int`)

Allows or forbids rotation on one or more axes, depending on the `RotationMode` constants being used.

### `tilt_enabled` (`bool`)

If `true`, the tilt property of [Curve3D](class_curve3d.md) takes effect.

### `use_model_front` (`bool`)

If `true`, the node moves on the travel path with orienting the +Z axis as forward. See also `Vector3.FORWARD` and `Vector3.MODEL_FRONT`.

### `v_offset` (`float`)

The node's offset perpendicular to the curve.

## Method Descriptions

### `correct_posture(transform: Transform3D, rotation_mode: int) static`

Correct the `transform`. `rotation_mode` implicitly specifies how posture (forward, up and sideway direction) is calculated.

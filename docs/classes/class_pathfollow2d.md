# PathFollow2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**Point sampler for a [Path2D](class_path2d.md).**

## Description

This node takes its parent [Path2D](class_path2d.md), and returns the coordinates of a point within it, given a distance from the first vertex.
		It is useful for making other nodes follow a path, without coding the movement pattern. For that, the nodes must be children of this node. The descendant nodes will then move accordingly when setting the `progress` in this node.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `cubic_interp` | `true` |
| [float](class_float.md) | `h_offset` | `0.0` |
| [bool](class_bool.md) | `loop` | `true` |
| [float](class_float.md) | `progress` | `0.0` |
| [float](class_float.md) | `progress_ratio` | `0.0` |
| [bool](class_bool.md) | `rotates` | `true` |
| [float](class_float.md) | `v_offset` | `0.0` |

## Property Descriptions

### `cubic_interp` (`bool`)

If `true`, the position between two cached points is interpolated cubically, and linearly otherwise.
			The points along the [Curve2D](class_curve2d.md) of the [Path2D](class_path2d.md) are precomputed before use, for faster calculations. The point at the requested offset is then calculated interpolating between two adjacent cached points. This may present a problem if the curve makes sharp turns, as the cached points may not follow the curve closely enough.
			There are two answers to this problem: either increase the number of cached points and increase memory consumption, or make a cubic interpolation between two points at the cost of (slightly) slower calculations.

### `h_offset` (`float`)

The node's offset along the curve.

### `loop` (`bool`)

If `true`, any offset outside the path's length will wrap around, instead of stopping at the ends. Use it for cyclic paths.

### `progress` (`float`)

The distance along the path, in pixels. Changing this value sets this node's position to a point within the path.

### `progress_ratio` (`float`)

The distance along the path as a number in the range 0.0 (for the first vertex) to 1.0 (for the last). This is just another way of expressing the progress within the path, as the offset supplied is multiplied internally by the path's length.
			It can be set or get only if the [PathFollow2D](class_pathfollow2d.md) is the child of a [Path2D](class_path2d.md) which is part of the scene tree, and that this [Path2D](class_path2d.md) has a [Curve2D](class_curve2d.md) with a non-zero length. Otherwise, trying to set this field will print an error, and getting this field will return `0.0`.

### `rotates` (`bool`)

If `true`, this node rotates to follow the path, with the +X direction facing forward on the path.

### `v_offset` (`float`)

The node's offset perpendicular to the curve.

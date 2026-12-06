# SliderJoint3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Joint3D](class_joint3d.md)

**A physics joint that restricts the movement of a 3D physics body along an axis relative to another physics body.**

## Description

A physics joint that restricts the movement of a 3D physics body along an axis relative to another physics body. For example, Body A could be a [StaticBody3D](class_staticbody3d.md) representing a piston base, while Body B could be a [RigidBody3D](class_rigidbody3d.md) representing the piston head, moving up and down.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `angular_limit/damping` | `0.0` |
| [float](class_float.md) | `angular_limit/lower_angle` | `0.0` |
| [float](class_float.md) | `angular_limit/restitution` | `0.7` |
| [float](class_float.md) | `angular_limit/softness` | `1.0` |
| [float](class_float.md) | `angular_limit/upper_angle` | `0.0` |
| [float](class_float.md) | `angular_motion/damping` | `1.0` |
| [float](class_float.md) | `angular_motion/restitution` | `0.7` |
| [float](class_float.md) | `angular_motion/softness` | `1.0` |
| [float](class_float.md) | `angular_ortho/damping` | `1.0` |
| [float](class_float.md) | `angular_ortho/restitution` | `0.7` |
| [float](class_float.md) | `angular_ortho/softness` | `1.0` |
| [float](class_float.md) | `linear_limit/damping` | `1.0` |
| [float](class_float.md) | `linear_limit/lower_distance` | `-1.0` |
| [float](class_float.md) | `linear_limit/restitution` | `0.7` |
| [float](class_float.md) | `linear_limit/softness` | `1.0` |
| [float](class_float.md) | `linear_limit/upper_distance` | `1.0` |
| [float](class_float.md) | `linear_motion/damping` | `0.0` |
| [float](class_float.md) | `linear_motion/restitution` | `0.7` |
| [float](class_float.md) | `linear_motion/softness` | `1.0` |
| [float](class_float.md) | `linear_ortho/damping` | `1.0` |
| [float](class_float.md) | `linear_ortho/restitution` | `0.7` |
| [float](class_float.md) | `linear_ortho/softness` | `1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [float](class_float.md) | `get_param(param: int) const` |
| `void` | `set_param(param: int, value: float)` |

## Enumerations & Constants

- [Param] `PARAM_LINEAR_LIMIT_UPPER = 0` — Constant for accessing `linear_limit/upper_distance`. The maximum difference between the pivot points on their X axis before damping happens.
- [Param] `PARAM_LINEAR_LIMIT_LOWER = 1` — Constant for accessing `linear_limit/lower_distance`. The minimum difference between the pivot points on their X axis before damping happens.
- [Param] `PARAM_LINEAR_LIMIT_SOFTNESS = 2` — Constant for accessing `linear_limit/softness`. A factor applied to the movement across the slider axis once the limits get surpassed. The lower, the slower the movement.
- [Param] `PARAM_LINEAR_LIMIT_RESTITUTION = 3` — Constant for accessing `linear_limit/restitution`. The amount of restitution once the limits are surpassed. The lower, the more velocity-energy gets lost.
- [Param] `PARAM_LINEAR_LIMIT_DAMPING = 4` — Constant for accessing `linear_limit/damping`. The amount of damping once the slider limits are surpassed.
- [Param] `PARAM_LINEAR_MOTION_SOFTNESS = 5` — Constant for accessing `linear_motion/softness`. A factor applied to the movement across the slider axis as long as the slider is in the limits. The lower, the slower the movement.
- [Param] `PARAM_LINEAR_MOTION_RESTITUTION = 6` — Constant for accessing `linear_motion/restitution`. The amount of restitution inside the slider limits.
- [Param] `PARAM_LINEAR_MOTION_DAMPING = 7` — Constant for accessing `linear_motion/damping`. The amount of damping inside the slider limits.
- [Param] `PARAM_LINEAR_ORTHOGONAL_SOFTNESS = 8` — Constant for accessing `linear_ortho/softness`. A factor applied to the movement across axes orthogonal to the slider.
- [Param] `PARAM_LINEAR_ORTHOGONAL_RESTITUTION = 9` — Constant for accessing `linear_motion/restitution`. The amount of restitution when movement is across axes orthogonal to the slider.
- [Param] `PARAM_LINEAR_ORTHOGONAL_DAMPING = 10` — Constant for accessing `linear_motion/damping`. The amount of damping when movement is across axes orthogonal to the slider.
- [Param] `PARAM_ANGULAR_LIMIT_UPPER = 11` — Constant for accessing `angular_limit/upper_angle`. The upper limit of rotation in the slider.
- [Param] `PARAM_ANGULAR_LIMIT_LOWER = 12` — Constant for accessing `angular_limit/lower_angle`. The lower limit of rotation in the slider.
- [Param] `PARAM_ANGULAR_LIMIT_SOFTNESS = 13` — Constant for accessing `angular_limit/softness`. A factor applied to the all rotation once the limit is surpassed.
- [Param] `PARAM_ANGULAR_LIMIT_RESTITUTION = 14` — Constant for accessing `angular_limit/restitution`. The amount of restitution of the rotation when the limit is surpassed.
- [Param] `PARAM_ANGULAR_LIMIT_DAMPING = 15` — Constant for accessing `angular_limit/damping`. The amount of damping of the rotation when the limit is surpassed.
- [Param] `PARAM_ANGULAR_MOTION_SOFTNESS = 16` — Constant for accessing `angular_motion/softness`. A factor applied to the all rotation in the limits.
- [Param] `PARAM_ANGULAR_MOTION_RESTITUTION = 17` — Constant for accessing `angular_motion/restitution`. The amount of restitution of the rotation in the limits.
- [Param] `PARAM_ANGULAR_MOTION_DAMPING = 18` — Constant for accessing `angular_motion/damping`. The amount of damping of the rotation in the limits.
- [Param] `PARAM_ANGULAR_ORTHOGONAL_SOFTNESS = 19` — Constant for accessing `angular_ortho/softness`. A factor applied to the all rotation across axes orthogonal to the slider.
- [Param] `PARAM_ANGULAR_ORTHOGONAL_RESTITUTION = 20` — Constant for accessing `angular_ortho/restitution`. The amount of restitution of the rotation across axes orthogonal to the slider.
- [Param] `PARAM_ANGULAR_ORTHOGONAL_DAMPING = 21` — Constant for accessing `angular_ortho/damping`. The amount of damping of the rotation across axes orthogonal to the slider.
- [Param] `PARAM_MAX = 22` — Represents the size of the `Param` enum.

## Property Descriptions

### `angular_limit/damping` (`float`)

The amount of damping of the rotation when the limit is surpassed.
			A lower damping value allows a rotation initiated by body A to travel to body B slower.

### `angular_limit/lower_angle` (`float`)

The lower limit of rotation in the slider.

### `angular_limit/restitution` (`float`)

The amount of restitution of the rotation when the limit is surpassed.
			Does not affect damping.

### `angular_limit/softness` (`float`)

A factor applied to the all rotation once the limit is surpassed.
			Makes all rotation slower when between 0 and 1.

### `angular_limit/upper_angle` (`float`)

The upper limit of rotation in the slider.

### `angular_motion/damping` (`float`)

The amount of damping of the rotation in the limits.

### `angular_motion/restitution` (`float`)

The amount of restitution of the rotation in the limits.

### `angular_motion/softness` (`float`)

A factor applied to the all rotation in the limits.

### `angular_ortho/damping` (`float`)

The amount of damping of the rotation across axes orthogonal to the slider.

### `angular_ortho/restitution` (`float`)

The amount of restitution of the rotation across axes orthogonal to the slider.

### `angular_ortho/softness` (`float`)

A factor applied to the all rotation across axes orthogonal to the slider.

### `linear_limit/damping` (`float`)

The amount of damping that happens once the limit defined by `linear_limit/lower_distance` and `linear_limit/upper_distance` is surpassed.

### `linear_limit/lower_distance` (`float`)

The minimum difference between the pivot points on their X axis before damping happens.

### `linear_limit/restitution` (`float`)

The amount of restitution once the limits are surpassed. The lower, the more velocity-energy gets lost.

### `linear_limit/softness` (`float`)

A factor applied to the movement across the slider axis once the limits get surpassed. The lower, the slower the movement.

### `linear_limit/upper_distance` (`float`)

The maximum difference between the pivot points on their X axis before damping happens.

### `linear_motion/damping` (`float`)

The amount of damping inside the slider limits.

### `linear_motion/restitution` (`float`)

The amount of restitution inside the slider limits.

### `linear_motion/softness` (`float`)

A factor applied to the movement across the slider axis as long as the slider is in the limits. The lower, the slower the movement.

### `linear_ortho/damping` (`float`)

The amount of damping when movement is across axes orthogonal to the slider.

### `linear_ortho/restitution` (`float`)

The amount of restitution when movement is across axes orthogonal to the slider.

### `linear_ortho/softness` (`float`)

A factor applied to the movement across axes orthogonal to the slider.

## Method Descriptions

### `get_param(param: int) const`

Returns the value of the given parameter.

### `set_param(param: int, value: float)`

Assigns `value` to the given parameter.

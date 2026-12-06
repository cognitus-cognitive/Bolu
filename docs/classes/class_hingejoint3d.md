# HingeJoint3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Joint3D](class_joint3d.md)

**A physics joint that restricts the rotation of a 3D physics body around an axis relative to another physics body.**

## Description

A physics joint that restricts the rotation of a 3D physics body around an axis relative to another physics body. For example, Body A can be a [StaticBody3D](class_staticbody3d.md) representing a door hinge that a [RigidBody3D](class_rigidbody3d.md) rotates around.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `angular_limit/bias` | `0.3` |
| [bool](class_bool.md) | `angular_limit/enable` | `false` |
| [float](class_float.md) | `angular_limit/lower` | `-1.5707964` |
| [float](class_float.md) | `angular_limit/relaxation` | `1.0` |
| [float](class_float.md) | `angular_limit/softness` | `0.9` |
| [float](class_float.md) | `angular_limit/upper` | `1.5707964` |
| [bool](class_bool.md) | `motor/enable` | `false` |
| [float](class_float.md) | `motor/max_impulse` | `1.0` |
| [float](class_float.md) | `motor/target_velocity` | `1.0` |
| [float](class_float.md) | `params/bias` | `0.3` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `get_flag(flag: int) const` |
| [float](class_float.md) | `get_param(param: int) const` |
| `void` | `set_flag(flag: int, enabled: bool)` |
| `void` | `set_param(param: int, value: float)` |

## Enumerations & Constants

- [Param] `PARAM_BIAS = 0` — The speed with which the two bodies get pulled together when they move in different directions.
- [Param] `PARAM_LIMIT_UPPER = 1` — The maximum rotation. Only active if `angular_limit/enable` is `true`.
- [Param] `PARAM_LIMIT_LOWER = 2` — The minimum rotation. Only active if `angular_limit/enable` is `true`.
- [Param] `PARAM_LIMIT_BIAS = 3` — The speed with which the rotation across the axis perpendicular to the hinge gets corrected.
- [Param] `PARAM_LIMIT_SOFTNESS = 4`
- [Param] `PARAM_LIMIT_RELAXATION = 5` — The lower this value, the more the rotation gets slowed down.
- [Param] `PARAM_MOTOR_TARGET_VELOCITY = 6` — Target speed for the motor.
- [Param] `PARAM_MOTOR_MAX_IMPULSE = 7` — Maximum acceleration for the motor.
- [Param] `PARAM_MAX = 8` — Represents the size of the `Param` enum.
- [Flag] `FLAG_USE_LIMIT = 0` — If `true`, the hinges maximum and minimum rotation, defined by `angular_limit/lower` and `angular_limit/upper` has effects.
- [Flag] `FLAG_ENABLE_MOTOR = 1` — When activated, a motor turns the hinge.
- [Flag] `FLAG_MAX = 2` — Represents the size of the `Flag` enum.

## Property Descriptions

### `angular_limit/bias` (`float`)

The speed with which the rotation across the axis perpendicular to the hinge gets corrected.

### `angular_limit/enable` (`bool`)

If `true`, the hinges maximum and minimum rotation, defined by `angular_limit/lower` and `angular_limit/upper` has effects.

### `angular_limit/lower` (`float`)

The minimum rotation. Only active if `angular_limit/enable` is `true`.

### `angular_limit/relaxation` (`float`)

The lower this value, the more the rotation gets slowed down.

### `angular_limit/upper` (`float`)

The maximum rotation. Only active if `angular_limit/enable` is `true`.

### `motor/enable` (`bool`)

When activated, a motor turns the hinge.

### `motor/max_impulse` (`float`)

Maximum acceleration for the motor.

### `motor/target_velocity` (`float`)

Target speed for the motor.

### `params/bias` (`float`)

The speed with which the two bodies get pulled together when they move in different directions.

## Method Descriptions

### `get_flag(flag: int) const`

Returns the value of the specified flag.

### `get_param(param: int) const`

Returns the value of the specified parameter.

### `set_flag(flag: int, enabled: bool)`

If `true`, enables the specified flag.

### `set_param(param: int, value: float)`

Sets the value of the specified parameter.

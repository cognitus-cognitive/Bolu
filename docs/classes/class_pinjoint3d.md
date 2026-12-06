# PinJoint3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Joint3D](class_joint3d.md)

**A physics joint that attaches two 3D physics bodies at a single point, allowing them to freely rotate.**

## Description

A physics joint that attaches two 3D physics bodies at a single point, allowing them to freely rotate. For example, a [RigidBody3D](class_rigidbody3d.md) can be attached to a [StaticBody3D](class_staticbody3d.md) to create a pendulum or a seesaw.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `params/bias` | `0.3` |
| [float](class_float.md) | `params/damping` | `1.0` |
| [float](class_float.md) | `params/impulse_clamp` | `0.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [float](class_float.md) | `get_param(param: int) const` |
| `void` | `set_param(param: int, value: float)` |

## Enumerations & Constants

- [Param] `PARAM_BIAS = 0` — The force with which the pinned objects stay in positional relation to each other. The higher, the stronger.
- [Param] `PARAM_DAMPING = 1` — The force with which the pinned objects stay in velocity relation to each other. The higher, the stronger.
- [Param] `PARAM_IMPULSE_CLAMP = 2` — If above 0, this value is the maximum value for an impulse that this Joint3D produces.

## Property Descriptions

### `params/bias` (`float`)

The force with which the pinned objects stay in positional relation to each other. The higher, the stronger.

### `params/damping` (`float`)

The force with which the pinned objects stay in velocity relation to each other. The higher, the stronger.

### `params/impulse_clamp` (`float`)

If above 0, this value is the maximum value for an impulse that this Joint3D produces.

## Method Descriptions

### `get_param(param: int) const`

Returns the value of the specified parameter.

### `set_param(param: int, value: float)`

Sets the value of the specified parameter.

# PinJoint2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Joint2D](class_joint2d.md)

**A physics joint that attaches two 2D physics bodies at a single point, allowing them to freely rotate.**

## Description

A physics joint that attaches two 2D physics bodies at a single point, allowing them to freely rotate. For example, a [RigidBody2D](class_rigidbody2d.md) can be attached to a [StaticBody2D](class_staticbody2d.md) to create a pendulum or a seesaw.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `angular_limit_enabled` | `false` |
| [float](class_float.md) | `angular_limit_lower` | `0.0` |
| [float](class_float.md) | `angular_limit_upper` | `0.0` |
| [bool](class_bool.md) | `motor_enabled` | `false` |
| [float](class_float.md) | `motor_target_velocity` | `0.0` |
| [float](class_float.md) | `softness` | `0.0` |

## Property Descriptions

### `angular_limit_enabled` (`bool`)

If `true`, the pin maximum and minimum rotation, defined by `angular_limit_lower` and `angular_limit_upper` are applied.

### `angular_limit_lower` (`float`)

The minimum rotation. Only active if `angular_limit_enabled` is `true`.

### `angular_limit_upper` (`float`)

The maximum rotation. Only active if `angular_limit_enabled` is `true`.

### `motor_enabled` (`bool`)

When activated, a motor turns the pin.

### `motor_target_velocity` (`float`)

Target speed for the motor. In radians per second.

### `softness` (`float`)

The higher this value, the more the bond to the pinned partner can flex.

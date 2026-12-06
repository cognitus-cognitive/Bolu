# StaticBody2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PhysicsBody2D](class_physicsbody2d.md)

**A 2D physics body that can't be moved by external forces. When moved manually, it doesn't affect other bodies in its path.**

## Description

A static 2D physics body. It can't be moved by external forces or contacts, but can be moved manually by other means such as code, [AnimationMixer](class_animationmixer.md)s (with `AnimationMixer.callback_mode_process` set to `AnimationMixer.ANIMATION_CALLBACK_MODE_PROCESS_PHYSICS`), and [RemoteTransform2D](class_remotetransform2d.md).
		When [StaticBody2D](class_staticbody2d.md) is moved, it is teleported to its new position without affecting other physics bodies in its path. If this is not desired, use [AnimatableBody2D](class_animatablebody2d.md) instead.
		[StaticBody2D](class_staticbody2d.md) is useful for completely static objects like floors and walls, as well as moving surfaces like conveyor belts and circular revolving platforms (by using `constant_linear_velocity` and `constant_angular_velocity`).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `constant_angular_velocity` | `0.0` |
| [Vector2](class_vector2.md) | `constant_linear_velocity` | `Vector2(0, 0)` |
| [PhysicsMaterial](class_physicsmaterial.md) | `physics_material_override` | `—` |

## Property Descriptions

### `constant_angular_velocity` (`float`)

The body's constant angular velocity. This does not rotate the body, but affects touching bodies, as if it were rotating.

### `constant_linear_velocity` (`Vector2`)

The body's constant linear velocity. This does not move the body, but affects touching bodies, as if it were moving.

### `physics_material_override` (`PhysicsMaterial`)

The physics material override for the body.
			If a material is assigned to this property, it will be used instead of any other physics material, such as an inherited one.

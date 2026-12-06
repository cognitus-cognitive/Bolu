# StaticBody3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PhysicsBody3D](class_physicsbody3d.md)

**A 3D physics body that can't be moved by external forces. When moved manually, it doesn't affect other bodies in its path.**

## Description

A static 3D physics body. It can't be moved by external forces or contacts, but can be moved manually by other means such as code, [AnimationMixer](class_animationmixer.md)s (with `AnimationMixer.callback_mode_process` set to `AnimationMixer.ANIMATION_CALLBACK_MODE_PROCESS_PHYSICS`), and [RemoteTransform3D](class_remotetransform3d.md).
		When [StaticBody3D](class_staticbody3d.md) is moved, it is teleported to its new position without affecting other physics bodies in its path. If this is not desired, use [AnimatableBody3D](class_animatablebody3d.md) instead.
		[StaticBody3D](class_staticbody3d.md) is useful for completely static objects like floors and walls, as well as moving surfaces like conveyor belts and circular revolving platforms (by using `constant_linear_velocity` and `constant_angular_velocity`).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector3](class_vector3.md) | `constant_angular_velocity` | `Vector3(0, 0, 0)` |
| [Vector3](class_vector3.md) | `constant_linear_velocity` | `Vector3(0, 0, 0)` |
| [PhysicsMaterial](class_physicsmaterial.md) | `physics_material_override` | `—` |

## Property Descriptions

### `constant_angular_velocity` (`Vector3`)

The body's constant angular velocity. This does not rotate the body, but affects touching bodies, as if it were rotating.

### `constant_linear_velocity` (`Vector3`)

The body's constant linear velocity. This does not move the body, but affects touching bodies, as if it were moving.

### `physics_material_override` (`PhysicsMaterial`)

The physics material override for the body.
			If a material is assigned to this property, it will be used instead of any other physics material, such as an inherited one.

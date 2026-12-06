# AnimatableBody2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [StaticBody2D](class_staticbody2d.md)

**A 2D physics body that can't be moved by external forces. When moved manually, it affects other bodies in its path.**

## Description

An animatable 2D physics body. It can't be moved by external forces or contacts, but can be moved manually by other means such as code, [AnimationMixer](class_animationmixer.md)s (with `AnimationMixer.callback_mode_process` set to `AnimationMixer.ANIMATION_CALLBACK_MODE_PROCESS_PHYSICS`), and [RemoteTransform2D](class_remotetransform2d.md).
		When [AnimatableBody2D](class_animatablebody2d.md) is moved, its linear and angular velocity are estimated and used to affect other physics bodies in its path. This makes it useful for moving platforms, doors, and other moving objects.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `sync_to_physics` | `true` |

## Property Descriptions

### `sync_to_physics` (`bool`)

If `true`, the body's movement will be synchronized to the physics frame. This is useful when animating movement via [AnimationPlayer](class_animationplayer.md), for example on moving platforms. Do **not** use together with `PhysicsBody2D.move_and_collide`.

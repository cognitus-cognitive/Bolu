# SpringArm3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**A 3D raycast that dynamically moves its children near the collision point.**

## Description

[SpringArm3D](class_springarm3d.md) casts a ray or a shape along its Z axis and moves all its direct children to the collision point, with an optional margin. This is useful for 3rd person cameras that move closer to the player when inside a tight space (you may need to exclude the player's collider from the [SpringArm3D](class_springarm3d.md)'s collision check).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `collision_mask` | `1` |
| [float](class_float.md) | `margin` | `0.01` |
| [Shape3D](class_shape3d.md) | `shape` | `—` |
| [float](class_float.md) | `spring_length` | `1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_excluded_object(RID: RID)` |
| `void` | `clear_excluded_objects()` |
| [float](class_float.md) | `get_hit_length()` |
| [bool](class_bool.md) | `remove_excluded_object(RID: RID)` |

## Property Descriptions

### `collision_mask` (`int`)

The layers against which the collision check will be done. See [Collision layers and masks](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/physics/physics_introduction.html#collision-layers-and-masks) in the documentation for more information.

### `margin` (`float`)

When the collision check is made, a candidate length for the SpringArm3D is given.
			The margin is then subtracted to this length and the translation is applied to the child objects of the SpringArm3D.
			This margin is useful for when the SpringArm3D has a [Camera3D](class_camera3d.md) as a child node: without the margin, the [Camera3D](class_camera3d.md) would be placed on the exact point of collision, while with the margin the [Camera3D](class_camera3d.md) would be placed close to the point of collision.

### `shape` (`Shape3D`)

The [Shape3D](class_shape3d.md) to use for the SpringArm3D.
			When the shape is set, the SpringArm3D will cast the [Shape3D](class_shape3d.md) on its z axis instead of performing a ray cast.

### `spring_length` (`float`)

The maximum extent of the SpringArm3D. This is used as a length for both the ray and the shape cast used internally to calculate the desired position of the SpringArm3D's child nodes.
			To know more about how to perform a shape cast or a ray cast, please consult the [PhysicsDirectSpaceState3D](class_physicsdirectspacestate3d.md) documentation.

## Method Descriptions

### `add_excluded_object(RID: RID)`

Adds the [PhysicsBody3D](class_physicsbody3d.md) object with the given [RID](class_rid.md) to the list of [PhysicsBody3D](class_physicsbody3d.md) objects excluded from the collision check.

### `clear_excluded_objects()`

Clears the list of [PhysicsBody3D](class_physicsbody3d.md) objects excluded from the collision check.

### `get_hit_length()`

Returns the spring arm's current length.

### `remove_excluded_object(RID: RID)`

Removes the given [RID](class_rid.md) from the list of [PhysicsBody3D](class_physicsbody3d.md) objects excluded from the collision check.

# CollisionShape2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**A node that provides a [Shape2D](class_shape2d.md) to a [CollisionObject2D](class_collisionobject2d.md) parent.**

## Description

A node that provides a [Shape2D](class_shape2d.md) to a [CollisionObject2D](class_collisionobject2d.md) parent and allows it to be edited. This can give a detection shape to an [Area2D](class_area2d.md) or turn a [PhysicsBody2D](class_physicsbody2d.md) into a solid object.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Color](class_color.md) | `debug_color` | `Color(0, 0, 0, 0)` |
| [bool](class_bool.md) | `disabled` | `false` |
| [bool](class_bool.md) | `one_way_collision` | `false` |
| [Vector2](class_vector2.md) | `one_way_collision_direction` | `Vector2(0, 1)` |
| [float](class_float.md) | `one_way_collision_margin` | `1.0` |
| [Shape2D](class_shape2d.md) | `shape` | `—` |

## Property Descriptions

### `debug_color` (`Color`)

The collision shape color that is displayed in the editor, or in the running project if **Debug > Visible Collision Shapes** is checked at the top of the editor.
			**Note:** The default value is `ProjectSettings.debug/shapes/collision/shape_color`. The `Color(0, 0, 0, 0)` value documented here is a placeholder, and not the actual default debug color.

### `disabled` (`bool`)

A disabled collision shape has no effect in the world. This property should be changed with `Object.set_deferred`.

### `one_way_collision` (`bool`)

Sets whether this collision shape should only detect collision on one side (top or bottom).
			**Note:** This property has no effect if this [CollisionShape2D](class_collisionshape2d.md) is a child of an [Area2D](class_area2d.md) node.
			**Note:** The one way collision direction can be configured by setting `one_way_collision_direction`.

### `one_way_collision_direction` (`Vector2`)

The direction used for one-way collision.

### `one_way_collision_margin` (`float`)

The margin used for one-way collision (in pixels). Higher values will make the shape thicker, and work better for colliders that enter the shape at a high velocity.

### `shape` (`Shape2D`)

The actual shape owned by this collision shape.

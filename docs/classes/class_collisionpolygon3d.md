# CollisionPolygon3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**A node that provides a thickened polygon shape (a prism) to a [CollisionObject3D](class_collisionobject3d.md) parent.**

## Description

A node that provides a thickened polygon shape (a prism) to a [CollisionObject3D](class_collisionobject3d.md) parent and allows it to be edited. The polygon can be concave or convex. This can give a detection shape to an [Area3D](class_area3d.md) or turn a [PhysicsBody3D](class_physicsbody3d.md) into a solid object.
		**Warning:** A non-uniformly scaled [CollisionShape3D](class_collisionshape3d.md) will likely not behave as expected. Make sure to keep its scale the same on all axes and adjust its shape resource instead.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Color](class_color.md) | `debug_color` | `Color(0, 0, 0, 0)` |
| [bool](class_bool.md) | `debug_fill` | `true` |
| [float](class_float.md) | `depth` | `1.0` |
| [bool](class_bool.md) | `disabled` | `false` |
| [float](class_float.md) | `margin` | `0.04` |
| [PackedVector2Array](class_packedvector2array.md) | `polygon` | `PackedVector2Array()` |

## Property Descriptions

### `debug_color` (`Color`)

The collision shape color that is displayed in the editor, or in the running project if **Debug > Visible Collision Shapes** is checked at the top of the editor.
			**Note:** The default value is `ProjectSettings.debug/shapes/collision/shape_color`. The `Color(0, 0, 0, 0)` value documented here is a placeholder, and not the actual default debug color.

### `debug_fill` (`bool`)

If `true`, when the shape is displayed, it will show a solid fill color in addition to its wireframe.

### `depth` (`float`)

Length that the resulting collision extends in either direction perpendicular to its 2D polygon.

### `disabled` (`bool`)

If `true`, no collision will be produced. This property should be changed with `Object.set_deferred`.

### `margin` (`float`)

The collision margin for the generated [Shape3D](class_shape3d.md). See `Shape3D.margin` for more details.

### `polygon` (`PackedVector2Array`)

Array of vertices which define the 2D polygon in the local XY plane.

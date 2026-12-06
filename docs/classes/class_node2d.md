# Node2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [CanvasItem](class_canvasitem.md)

**A 2D game object, inherited by all 2D-related nodes. Has a position, rotation, scale, and skew.**

## Description

A 2D game object, with a transform (position, rotation, and scale). All 2D nodes, including physics objects and sprites, inherit from Node2D. Use Node2D as a parent node to move, scale and rotate children in a 2D project. Also gives control of the node's render order.
		**Note:** Since both [Node2D](class_node2d.md) and [Control](class_control.md) inherit from [CanvasItem](class_canvasitem.md), they share several concepts from the class such as the `CanvasItem.z_index` and `CanvasItem.visible` properties.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector2](class_vector2.md) | `global_position` | `—` |
| [float](class_float.md) | `global_rotation` | `—` |
| [float](class_float.md) | `global_rotation_degrees` | `—` |
| [Vector2](class_vector2.md) | `global_scale` | `—` |
| [float](class_float.md) | `global_skew` | `—` |
| [Transform2D](class_transform2d.md) | `global_transform` | `—` |
| [Vector2](class_vector2.md) | `position` | `Vector2(0, 0)` |
| [float](class_float.md) | `rotation` | `0.0` |
| [float](class_float.md) | `rotation_degrees` | `—` |
| [Vector2](class_vector2.md) | `scale` | `Vector2(1, 1)` |
| [float](class_float.md) | `skew` | `0.0` |
| [Transform2D](class_transform2d.md) | `transform` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `apply_scale(ratio: Vector2)` |
| [float](class_float.md) | `get_angle_to(point: Vector2) const` |
| [Transform2D](class_transform2d.md) | `get_relative_transform_to_parent(parent: Node) const` |
| `void` | `global_translate(offset: Vector2)` |
| `void` | `look_at(point: Vector2)` |
| `void` | `move_local_x(delta: float, scaled: bool = false)` |
| `void` | `move_local_y(delta: float, scaled: bool = false)` |
| `void` | `rotate(radians: float)` |
| [Vector2](class_vector2.md) | `to_global(local_point: Vector2) const` |
| [Vector2](class_vector2.md) | `to_local(global_point: Vector2) const` |
| `void` | `translate(offset: Vector2)` |

## Property Descriptions

### `global_position` (`Vector2`)

Global position. See also `position`.

### `global_rotation` (`float`)

Global rotation in radians. See also `rotation`.

### `global_rotation_degrees` (`float`)

Helper property to access `global_rotation` in degrees instead of radians. See also `rotation_degrees`.

### `global_scale` (`Vector2`)

Global scale. See also `scale`.

### `global_skew` (`float`)

Global skew in radians. See also `skew`.

### `global_transform` (`Transform2D`)

Global [Transform2D](class_transform2d.md). See also `transform`.

### `position` (`Vector2`)

Position, relative to the node's parent. See also `global_position`.

### `rotation` (`float`)

Rotation in radians, relative to the node's parent. See also `global_rotation`.
			**Note:** This property is edited in the inspector in degrees. If you want to use degrees in a script, use `rotation_degrees`.

### `rotation_degrees` (`float`)

Helper property to access `rotation` in degrees instead of radians. See also `global_rotation_degrees`.

### `scale` (`Vector2`)

The node's scale, relative to the node's parent. Unscaled value: `(1, 1)`. See also `global_scale`.
			**Note:** Negative X scales in 2D are not decomposable from the transformation matrix. Due to the way scale is represented with transformation matrices in Bolu, negative scales on the X axis will be changed to negative scales on the Y axis and a rotation of 180 degrees when decomposed.

### `skew` (`float`)

If set to a non-zero value, slants the node in one direction or another. This can be used for pseudo-3D effects. See also `global_skew`.
			**Note:** Skew is performed on the X axis only, and *between* rotation and scaling.
			**Note:** This property is edited in the inspector in degrees. If you want to use degrees in a script, use `skew = deg_to_rad(value_in_degrees)`.

### `transform` (`Transform2D`)

The node's [Transform2D](class_transform2d.md), relative to the node's parent. See also `global_transform`.

## Method Descriptions

### `apply_scale(ratio: Vector2)`

Multiplies the current scale by the `ratio` vector.

### `get_angle_to(point: Vector2) const`

Returns the angle between the node and the `point` in radians. See also `look_at`.
				[Illustration of the returned angle.](https://raw.githubusercontent.com/godotengine/godot-docs/master/img/node2d_get_angle_to.png)

### `get_relative_transform_to_parent(parent: Node) const`

Returns the [Transform2D](class_transform2d.md) relative to this node's parent.

### `global_translate(offset: Vector2)`

Adds the `offset` vector to the node's global position.

### `look_at(point: Vector2)`

Rotates the node so that its local +X axis points towards the `point`, which is expected to use global coordinates. This method is a combination of both `rotate` and `get_angle_to`.
				`point` should not be the same as the node's position, otherwise the node always looks to the right.

### `move_local_x(delta: float, scaled: bool = false)`

Applies a local translation on the node's X axis with the amount specified in `delta`. If `scaled` is `false`, normalizes the movement to occur independently of the node's `scale`.

### `move_local_y(delta: float, scaled: bool = false)`

Applies a local translation on the node's Y axis with the amount specified in `delta`. If `scaled` is `false`, normalizes the movement to occur independently of the node's `scale`.

### `rotate(radians: float)`

Applies a rotation to the node, in radians, starting from its current rotation. This is equivalent to `rotation += radians`.

### `to_global(local_point: Vector2) const`

Transforms the provided local position into a position in global coordinate space. The input is expected to be local relative to the [Node2D](class_node2d.md) it is called on. e.g. Applying this method to the positions of child nodes will correctly transform their positions into the global coordinate space, but applying it to a node's own position will give an incorrect result, as it will incorporate the node's own transformation into its global position.

### `to_local(global_point: Vector2) const`

Transforms the provided global position into a position in local coordinate space. The output will be local relative to the [Node2D](class_node2d.md) it is called on. e.g. It is appropriate for determining the positions of child nodes, but it is not appropriate for determining its own position relative to its parent.

### `translate(offset: Vector2)`

Translates the node by the given `offset` in local coordinates. This is equivalent to `position += offset`.

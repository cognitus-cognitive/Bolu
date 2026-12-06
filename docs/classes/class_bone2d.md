# Bone2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**A joint used with [Skeleton2D](class_skeleton2d.md) to control and animate other nodes.**

## Description

A hierarchy of [Bone2D](class_bone2d.md)s can be bound to a [Skeleton2D](class_skeleton2d.md) to control and animate other [Node2D](class_node2d.md) nodes.
		You can use [Bone2D](class_bone2d.md) and [Skeleton2D](class_skeleton2d.md) nodes to animate 2D meshes created with the [Polygon2D](class_polygon2d.md) UV editor.
		Each bone has a `rest` transform that you can reset to with `apply_rest`. These rest poses are relative to the bone's parent.
		If in the editor, you can set the rest pose of an entire skeleton using a menu option, from the code, you need to iterate over the bones to set their individual rest poses.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Transform2D](class_transform2d.md) | `rest` | `Transform2D(0, 0, 0, 0, 0, 0)` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `apply_rest()` |
| [bool](class_bool.md) | `get_autocalculate_length_and_angle() const` |
| [float](class_float.md) | `get_bone_angle() const` |
| [int](class_int.md) | `get_index_in_skeleton() const` |
| [float](class_float.md) | `get_length() const` |
| [Transform2D](class_transform2d.md) | `get_skeleton_rest() const` |
| `void` | `set_autocalculate_length_and_angle(auto_calculate: bool)` |
| `void` | `set_bone_angle(angle: float)` |
| `void` | `set_length(length: float)` |

## Property Descriptions

### `rest` (`Transform2D`)

Rest transform of the bone. You can reset the node's transforms to this value using `apply_rest`.

## Method Descriptions

### `apply_rest()`

Resets the bone to the rest pose. This is equivalent to setting `Node2D.transform` to `rest`.

### `get_autocalculate_length_and_angle() const`

Returns whether this [Bone2D](class_bone2d.md) is going to autocalculate its length and bone angle using its first [Bone2D](class_bone2d.md) child node, if one exists. If there are no [Bone2D](class_bone2d.md) children, then it cannot autocalculate these values and will print a warning.

### `get_bone_angle() const`

Returns the angle of the bone in the [Bone2D](class_bone2d.md).
				**Note:** This is different from the [Bone2D](class_bone2d.md)'s rotation. The bone's angle is the rotation of the bone shown by the gizmo, which is unaffected by the [Bone2D](class_bone2d.md)'s `Node2D.transform`.

### `get_index_in_skeleton() const`

Returns the node's index as part of the entire skeleton. See [Skeleton2D](class_skeleton2d.md).

### `get_length() const`

Returns the length of the bone in the [Bone2D](class_bone2d.md) node.

### `get_skeleton_rest() const`

Returns the node's `rest` [Transform2D](class_transform2d.md) if it doesn't have a parent, or its rest pose relative to its parent.

### `set_autocalculate_length_and_angle(auto_calculate: bool)`

When set to `true`, the [Bone2D](class_bone2d.md) node will attempt to automatically calculate the bone angle and length using the first child [Bone2D](class_bone2d.md) node, if one exists. If none exist, the [Bone2D](class_bone2d.md) cannot automatically calculate these values and will print a warning.

### `set_bone_angle(angle: float)`

Sets the bone angle for the [Bone2D](class_bone2d.md). This is typically set to the rotation from the [Bone2D](class_bone2d.md) to a child [Bone2D](class_bone2d.md) node.
				**Note:** This is different from the [Bone2D](class_bone2d.md)'s rotation. The bone's angle is the rotation of the bone shown by the gizmo, which is unaffected by the [Bone2D](class_bone2d.md)'s `Node2D.transform`.

### `set_length(length: float)`

Sets the length of the bone in the [Bone2D](class_bone2d.md).

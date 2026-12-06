# SkeletonModification2DLookAt

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SkeletonModification2D](class_skeletonmodification2d.md)

**A modification that rotates a [Bone2D](class_bone2d.md) node to look at a target.**

## Description

This [SkeletonModification2D](class_skeletonmodification2d.md) rotates a bone to look a target. This is extremely helpful for moving character's head to look at the player, rotating a turret to look at a target, or any other case where you want to make a bone rotate towards something quickly and easily.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [NodePath](class_nodepath.md) | `bone2d_node` | `NodePath("")` |
| [int](class_int.md) | `bone_index` | `-1` |
| [NodePath](class_nodepath.md) | `target_nodepath` | `NodePath("")` |

## Methods

| Return | Signature |
| :--- | :--- |
| [float](class_float.md) | `get_additional_rotation() const` |
| [bool](class_bool.md) | `get_constraint_angle_invert() const` |
| [float](class_float.md) | `get_constraint_angle_max() const` |
| [float](class_float.md) | `get_constraint_angle_min() const` |
| [bool](class_bool.md) | `get_enable_constraint() const` |
| `void` | `set_additional_rotation(rotation: float)` |
| `void` | `set_constraint_angle_invert(invert: bool)` |
| `void` | `set_constraint_angle_max(angle_max: float)` |
| `void` | `set_constraint_angle_min(angle_min: float)` |
| `void` | `set_enable_constraint(enable_constraint: bool)` |

## Property Descriptions

### `bone2d_node` (`NodePath`)

The [Bone2D](class_bone2d.md) node that the modification will operate on.

### `bone_index` (`int`)

The index of the [Bone2D](class_bone2d.md) node that the modification will operate on.

### `target_nodepath` (`NodePath`)

The NodePath to the node that is the target for the LookAt modification. This node is what the modification will rotate the [Bone2D](class_bone2d.md) to.

## Method Descriptions

### `get_additional_rotation() const`

Returns the amount of additional rotation that is applied after the LookAt modification executes.

### `get_constraint_angle_invert() const`

Returns whether the constraints to this modification are inverted or not.

### `get_constraint_angle_max() const`

Returns the constraint's maximum allowed angle.

### `get_constraint_angle_min() const`

Returns the constraint's minimum allowed angle.

### `get_enable_constraint() const`

Returns `true` if the LookAt modification is using constraints.

### `set_additional_rotation(rotation: float)`

Sets the amount of additional rotation that is to be applied after executing the modification. This allows for offsetting the results by the inputted rotation amount.

### `set_constraint_angle_invert(invert: bool)`

When `true`, the modification will use an inverted joint constraint.
				An inverted joint constraint only constraints the [Bone2D](class_bone2d.md) to the angles *outside of* the inputted minimum and maximum angles. For this reason, it is referred to as an inverted joint constraint, as it constraints the joint to the outside of the inputted values.

### `set_constraint_angle_max(angle_max: float)`

Sets the constraint's maximum allowed angle.

### `set_constraint_angle_min(angle_min: float)`

Sets the constraint's minimum allowed angle.

### `set_enable_constraint(enable_constraint: bool)`

Sets whether this modification will use constraints or not. When `true`, constraints will be applied when solving the LookAt modification.

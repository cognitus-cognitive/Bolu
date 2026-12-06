# RootMotionView

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualInstance3D](class_visualinstance3d.md)

**Editor-only helper for setting up root motion in [AnimationMixer](class_animationmixer.md).**

## Description

*Root motion* refers to an animation technique where a mesh's skeleton is used to give impulse to a character. When working with 3D animations, a popular technique is for animators to use the root skeleton bone to give motion to the rest of the skeleton. This allows animating characters in a way where steps actually match the floor below. It also allows precise interaction with objects during cinematics. See also [AnimationMixer](class_animationmixer.md).
		**Note:** [RootMotionView](class_rootmotionview.md) is only visible in the editor. It will be hidden automatically in the running project.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [NodePath](class_nodepath.md) | `animation_path` | `NodePath("")` |
| [float](class_float.md) | `cell_size` | `1.0` |
| [Color](class_color.md) | `color` | `Color(0.5, 0.5, 1, 1)` |
| [float](class_float.md) | `radius` | `10.0` |
| [bool](class_bool.md) | `zero_y` | `true` |

## Property Descriptions

### `animation_path` (`NodePath`)

Path to an [AnimationMixer](class_animationmixer.md) node to use as a basis for root motion.

### `cell_size` (`float`)

The grid's cell size in 3D units.

### `color` (`Color`)

The grid's color.

### `radius` (`float`)

The grid's radius in 3D units. The grid's opacity will fade gradually as the distance from the origin increases until this `radius` is reached.

### `zero_y` (`bool`)

If `true`, the grid's points will all be on the same Y coordinate (*local* Y = 0). If `false`, the points' original Y coordinate is preserved.

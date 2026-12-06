# SplineIK3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [ChainIK3D](class_chainik3d.md)

**A [SkeletonModifier3D](class_skeletonmodifier3d.md) for aligning bones along a [Path3D](class_path3d.md).**

## Description

A [SkeletonModifier3D](class_skeletonmodifier3d.md) for aligning bones along a [Path3D](class_path3d.md). The smoothness of the fitting depends on the `Curve3D.bake_interval`.
		If you want the [Path3D](class_path3d.md) to attach to a specific bone, it is recommended to place a [ModifierBoneTarget3D](class_modifierbonetarget3d.md) before the [SplineIK3D](class_splineik3d.md) in the [SkeletonModifier3D](class_skeletonmodifier3d.md) list (children of the [Skeleton3D](class_skeleton3d.md)), and then place a [Path3D](class_path3d.md) as the [ModifierBoneTarget3D](class_modifierbonetarget3d.md)'s child.
		Bone twist is determined based on the `Curve3D.get_point_tilt`.
		If the root bone joint and the start point of the [Curve3D](class_curve3d.md) are separated, it assumes that there is a linear line segment between them. This means that the vector pointing toward the start point of the [Curve3D](class_curve3d.md) takes precedence over the shortest intersection point along the [Curve3D](class_curve3d.md).
		If the end bone joint exceeds the path length, it is bent as close as possible to the end point of the [Curve3D](class_curve3d.md).
		**Note:** All the methods in this class take an `index` parameter. This parameter specifies which setting list entry to return if the IK has multiple entries (e.g. `settings/<index>/root_bone_name`).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `setting_count` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [NodePath](class_nodepath.md) | `get_path_3d(index: int) const` |
| [int](class_int.md) | `get_tilt_fade_in(index: int) const` |
| [int](class_int.md) | `get_tilt_fade_out(index: int) const` |
| [bool](class_bool.md) | `is_tilt_enabled(index: int) const` |
| `void` | `set_path_3d(index: int, path_3d: NodePath)` |
| `void` | `set_tilt_enabled(index: int, enabled: bool)` |
| `void` | `set_tilt_fade_in(index: int, size: int)` |
| `void` | `set_tilt_fade_out(index: int, size: int)` |

## Property Descriptions

### `setting_count` (`int`)

The number of settings.

## Method Descriptions

### `get_path_3d(index: int) const`

Returns the node path of the [Path3D](class_path3d.md) which is describing the path.

### `get_tilt_fade_in(index: int) const`

Returns the tilt interpolation method used between the root bone and the start point of the [Curve3D](class_curve3d.md) when they are apart. See also `set_tilt_fade_in`.

### `get_tilt_fade_out(index: int) const`

Returns the tilt interpolation method used between the end bone and the end point of the [Curve3D](class_curve3d.md) when they are apart. See also `set_tilt_fade_out`.

### `is_tilt_enabled(index: int) const`

Returns if the tilt property of the [Curve3D](class_curve3d.md) affects the bone twist.

### `set_path_3d(index: int, path_3d: NodePath)`

Sets the node path of the [Path3D](class_path3d.md) which is describing the path.

### `set_tilt_enabled(index: int, enabled: bool)`

Sets if the tilt property of the [Curve3D](class_curve3d.md) should affect the bone twist.

### `set_tilt_fade_in(index: int, size: int)`

If `size` is greater than `0`, the tilt is interpolated between `size` start bones from the start point of the [Curve3D](class_curve3d.md) when they are apart.
				If `size` is equal `0`, the tilts between the root bone head and the start point of the [Curve3D](class_curve3d.md) are unified with a tilt of the start point of the [Curve3D](class_curve3d.md).
				If `size` is less than `0`, the tilts between the root bone and the start point of the [Curve3D](class_curve3d.md) are `0.0`.

### `set_tilt_fade_out(index: int, size: int)`

If `size` is greater than `0`, the tilt is interpolated between `size` end bones from the end point of the [Curve3D](class_curve3d.md) when they are apart.
				If `size` is equal `0`, the tilts between the end bone tail and the end point of the [Curve3D](class_curve3d.md) are unified with a tilt of the end point of the [Curve3D](class_curve3d.md).
				If `size` is less than `0`, the tilts between the end bone and the end point of the [Curve3D](class_curve3d.md) are `0.0`.

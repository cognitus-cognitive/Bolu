# BoneMap

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Describes a mapping of bone names for retargeting [Skeleton3D](class_skeleton3d.md) into common names defined by a [SkeletonProfile](class_skeletonprofile.md).**

## Description

This class contains a dictionary that uses a list of bone names in [SkeletonProfile](class_skeletonprofile.md) as key names.
		By assigning the actual [Skeleton3D](class_skeleton3d.md) bone name as the key value, it maps the [Skeleton3D](class_skeleton3d.md) to the [SkeletonProfile](class_skeletonprofile.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [SkeletonProfile](class_skeletonprofile.md) | `profile` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| [StringName](class_stringname.md) | `find_profile_bone_name(skeleton_bone_name: StringName) const` |
| [StringName](class_stringname.md) | `get_skeleton_bone_name(profile_bone_name: StringName) const` |
| `void` | `set_skeleton_bone_name(profile_bone_name: StringName, skeleton_bone_name: StringName)` |

## Signals

- **`bone_map_updated()`** — This signal is emitted when change the key value in the [BoneMap](class_bonemap.md). This is used to validate mapping and to update [BoneMap](class_bonemap.md) editor.
- **`profile_updated()`** — This signal is emitted when change the value in profile or change the reference of profile. This is used to update key names in the [BoneMap](class_bonemap.md) and to redraw the [BoneMap](class_bonemap.md) editor.

## Property Descriptions

### `profile` (`SkeletonProfile`)

A [SkeletonProfile](class_skeletonprofile.md) of the mapping target. Key names in the [BoneMap](class_bonemap.md) are synchronized with it.

## Method Descriptions

### `find_profile_bone_name(skeleton_bone_name: StringName) const`

Returns a profile bone name having `skeleton_bone_name`. If not found, an empty [StringName](class_stringname.md) will be returned.
				In the retargeting process, the returned bone name is the bone name of the target skeleton.

### `get_skeleton_bone_name(profile_bone_name: StringName) const`

Returns a skeleton bone name is mapped to `profile_bone_name`.
				In the retargeting process, the returned bone name is the bone name of the source skeleton.

### `set_skeleton_bone_name(profile_bone_name: StringName, skeleton_bone_name: StringName)`

Maps a skeleton bone name to `profile_bone_name`.
				In the retargeting process, the setting bone name is the bone name of the source skeleton.

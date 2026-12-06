# SkeletonProfile

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Base class for a profile of a virtual skeleton used as a target for retargeting.**

## Description

This resource is used in [EditorScenePostImport](class_editorscenepostimport.md). Some parameters are referring to bones in [Skeleton3D](class_skeleton3d.md), [Skin](class_skin.md), [Animation](class_animation.md), and some other nodes are rewritten based on the parameters of [SkeletonProfile](class_skeletonprofile.md).
		**Note:** These parameters need to be set only when creating a custom profile. In [SkeletonProfileHumanoid](class_skeletonprofilehumanoid.md), they are defined internally as read-only values.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `bone_size` | `0` |
| [int](class_int.md) | `group_size` | `0` |
| [StringName](class_stringname.md) | `root_bone` | `&""` |
| [StringName](class_stringname.md) | `scale_base_bone` | `&""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `find_bone(bone_name: StringName) const` |
| [StringName](class_stringname.md) | `get_bone_name(bone_idx: int) const` |
| [StringName](class_stringname.md) | `get_bone_parent(bone_idx: int) const` |
| [StringName](class_stringname.md) | `get_bone_tail(bone_idx: int) const` |
| [StringName](class_stringname.md) | `get_group(bone_idx: int) const` |
| [StringName](class_stringname.md) | `get_group_name(group_idx: int) const` |
| [Vector2](class_vector2.md) | `get_handle_offset(bone_idx: int) const` |
| [Transform3D](class_transform3d.md) | `get_reference_pose(bone_idx: int) const` |
| [int](class_int.md) | `get_tail_direction(bone_idx: int) const` |
| [Texture2D](class_texture2d.md) | `get_texture(group_idx: int) const` |
| [bool](class_bool.md) | `is_required(bone_idx: int) const` |
| `void` | `set_bone_name(bone_idx: int, bone_name: StringName)` |
| `void` | `set_bone_parent(bone_idx: int, bone_parent: StringName)` |
| `void` | `set_bone_tail(bone_idx: int, bone_tail: StringName)` |
| `void` | `set_group(bone_idx: int, group: StringName)` |
| `void` | `set_group_name(group_idx: int, group_name: StringName)` |
| `void` | `set_handle_offset(bone_idx: int, handle_offset: Vector2)` |
| `void` | `set_reference_pose(bone_idx: int, bone_name: Transform3D)` |
| `void` | `set_required(bone_idx: int, required: bool)` |
| `void` | `set_tail_direction(bone_idx: int, tail_direction: int)` |
| `void` | `set_texture(group_idx: int, texture: Texture2D)` |

## Signals

- **`profile_updated()`** — This signal is emitted when change the value in profile. This is used to update key name in the [BoneMap](class_bonemap.md) and to redraw the [BoneMap](class_bonemap.md) editor.
				**Note:** This signal is not connected directly to editor to simplify the reference, instead it is passed on to editor through the [BoneMap](class_bonemap.md).

## Enumerations & Constants

- [TailDirection] `TAIL_DIRECTION_AVERAGE_CHILDREN = 0` — Direction to the average coordinates of bone children.
- [TailDirection] `TAIL_DIRECTION_SPECIFIC_CHILD = 1` — Direction to the coordinates of specified bone child.
- [TailDirection] `TAIL_DIRECTION_END = 2` — Direction is not calculated.

## Property Descriptions

### `bone_size` (`int`)

The amount of bones in retargeting section's [BoneMap](class_bonemap.md) editor. For example, [SkeletonProfileHumanoid](class_skeletonprofilehumanoid.md) has 56 bones.
			The size of elements in [BoneMap](class_bonemap.md) updates when changing this property in it's assigned [SkeletonProfile](class_skeletonprofile.md).

### `group_size` (`int`)

The amount of groups of bones in retargeting section's [BoneMap](class_bonemap.md) editor. For example, [SkeletonProfileHumanoid](class_skeletonprofilehumanoid.md) has 4 groups.
			This property exists to separate the bone list into several sections in the editor.

### `root_bone` (`StringName`)

A bone name that will be used as the root bone in [AnimationTree](class_animationtree.md). This should be the bone of the parent of hips that exists at the world origin.

### `scale_base_bone` (`StringName`)

A bone name which will use model's height as the coefficient for normalization. For example, [SkeletonProfileHumanoid](class_skeletonprofilehumanoid.md) defines it as `Hips`.

## Method Descriptions

### `find_bone(bone_name: StringName) const`

Returns the bone index that matches `bone_name` as its name.

### `get_bone_name(bone_idx: int) const`

Returns the name of the bone at `bone_idx` that will be the key name in the [BoneMap](class_bonemap.md).
				In the retargeting process, the returned bone name is the bone name of the target skeleton.

### `get_bone_parent(bone_idx: int) const`

Returns the name of the bone which is the parent to the bone at `bone_idx`. The result is empty if the bone has no parent.

### `get_bone_tail(bone_idx: int) const`

Returns the name of the bone which is the tail of the bone at `bone_idx`.

### `get_group(bone_idx: int) const`

Returns the group of the bone at `bone_idx`.

### `get_group_name(group_idx: int) const`

Returns the name of the group at `group_idx` that will be the drawing group in the [BoneMap](class_bonemap.md) editor.

### `get_handle_offset(bone_idx: int) const`

Returns the offset of the bone at `bone_idx` that will be the button position in the [BoneMap](class_bonemap.md) editor.
				This is the offset with origin at the top left corner of the square.

### `get_reference_pose(bone_idx: int) const`

Returns the reference pose transform for bone `bone_idx`.

### `get_tail_direction(bone_idx: int) const`

Returns the tail direction of the bone at `bone_idx`.

### `get_texture(group_idx: int) const`

Returns the texture of the group at `group_idx` that will be the drawing group background image in the [BoneMap](class_bonemap.md) editor.

### `is_required(bone_idx: int) const`

Returns whether the bone at `bone_idx` is required for retargeting.
				This value is used by the bone map editor. If this method returns `true`, and no bone is assigned, the handle color will be red on the bone map editor.

### `set_bone_name(bone_idx: int, bone_name: StringName)`

Sets the name of the bone at `bone_idx` that will be the key name in the [BoneMap](class_bonemap.md).
				In the retargeting process, the setting bone name is the bone name of the target skeleton.

### `set_bone_parent(bone_idx: int, bone_parent: StringName)`

Sets the bone with name `bone_parent` as the parent of the bone at `bone_idx`. If an empty string is passed, then the bone has no parent.

### `set_bone_tail(bone_idx: int, bone_tail: StringName)`

Sets the bone with name `bone_tail` as the tail of the bone at `bone_idx`.

### `set_group(bone_idx: int, group: StringName)`

Sets the group of the bone at `bone_idx`.

### `set_group_name(group_idx: int, group_name: StringName)`

Sets the name of the group at `group_idx` that will be the drawing group in the [BoneMap](class_bonemap.md) editor.

### `set_handle_offset(bone_idx: int, handle_offset: Vector2)`

Sets the offset of the bone at `bone_idx` that will be the button position in the [BoneMap](class_bonemap.md) editor.
				This is the offset with origin at the top left corner of the square.

### `set_reference_pose(bone_idx: int, bone_name: Transform3D)`

Sets the reference pose transform for bone `bone_idx`.

### `set_required(bone_idx: int, required: bool)`

Sets the required status for bone `bone_idx` to `required`.

### `set_tail_direction(bone_idx: int, tail_direction: int)`

Sets the tail direction of the bone at `bone_idx`.
				**Note:** This only specifies the method of calculation. The actual coordinates required should be stored in an external skeleton, so the calculation itself needs to be done externally.

### `set_texture(group_idx: int, texture: Texture2D)`

Sets the texture of the group at `group_idx` that will be the drawing group background image in the [BoneMap](class_bonemap.md) editor.

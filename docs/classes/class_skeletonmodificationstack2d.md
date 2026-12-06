# SkeletonModificationStack2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A resource that holds a stack of [SkeletonModification2D](class_skeletonmodification2d.md)s.**

## Description

This resource is used by the Skeleton and holds a stack of [SkeletonModification2D](class_skeletonmodification2d.md)s.
		This controls the order of the modifications and how they are applied. Modification order is especially important for full-body IK setups, as you need to execute the modifications in the correct order to get the desired results. For example, you want to execute a modification on the spine *before* the arms on a humanoid skeleton.
		This resource also controls how strongly all of the modifications are applied to the [Skeleton2D](class_skeleton2d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `enabled` | `false` |
| [int](class_int.md) | `modification_count` | `0` |
| [float](class_float.md) | `strength` | `1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_modification(modification: SkeletonModification2D)` |
| `void` | `delete_modification(mod_idx: int)` |
| `void` | `enable_all_modifications(enabled: bool)` |
| `void` | `execute(delta: float, execution_mode: int)` |
| [bool](class_bool.md) | `get_is_setup() const` |
| [SkeletonModification2D](class_skeletonmodification2d.md) | `get_modification(mod_idx: int) const` |
| [Skeleton2D](class_skeleton2d.md) | `get_skeleton() const` |
| `void` | `set_modification(mod_idx: int, modification: SkeletonModification2D)` |
| `void` | `setup()` |

## Property Descriptions

### `enabled` (`bool`)

If `true`, the modification's in the stack will be called. This is handled automatically through the [Skeleton2D](class_skeleton2d.md) node.

### `modification_count` (`int`)

The number of modifications in the stack.

### `strength` (`float`)

The interpolation strength of the modifications in stack. A value of `0` will make it where the modifications are not applied, a strength of `0.5` will be half applied, and a strength of `1` will allow the modifications to be fully applied and override the [Skeleton2D](class_skeleton2d.md) [Bone2D](class_bone2d.md) poses.

## Method Descriptions

### `add_modification(modification: SkeletonModification2D)`

Adds the passed-in [SkeletonModification2D](class_skeletonmodification2d.md) to the stack.

### `delete_modification(mod_idx: int)`

Deletes the [SkeletonModification2D](class_skeletonmodification2d.md) at the index position `mod_idx`, if it exists.

### `enable_all_modifications(enabled: bool)`

Enables all [SkeletonModification2D](class_skeletonmodification2d.md)s in the stack.

### `execute(delta: float, execution_mode: int)`

Executes all of the [SkeletonModification2D](class_skeletonmodification2d.md)s in the stack that use the same execution mode as the passed-in `execution_mode`, starting from index `0` to `modification_count`.
				**Note:** The order of the modifications can matter depending on the modifications. For example, modifications on a spine should operate before modifications on the arms in order to get proper results.

### `get_is_setup() const`

Returns a boolean that indicates whether the modification stack is setup and can execute.

### `get_modification(mod_idx: int) const`

Returns the [SkeletonModification2D](class_skeletonmodification2d.md) at the passed-in index, `mod_idx`.

### `get_skeleton() const`

Returns the [Skeleton2D](class_skeleton2d.md) node that the SkeletonModificationStack2D is bound to.

### `set_modification(mod_idx: int, modification: SkeletonModification2D)`

Sets the modification at `mod_idx` to the passed-in modification, `modification`.

### `setup()`

Sets up the modification stack so it can execute. This function should be called by [Skeleton2D](class_skeleton2d.md) and shouldn't be manually called unless you know what you are doing.

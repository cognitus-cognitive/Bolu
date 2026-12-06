# SkeletonModification2DStackHolder

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SkeletonModification2D](class_skeletonmodification2d.md)

**A modification that holds and executes a [SkeletonModificationStack2D](class_skeletonmodificationstack2d.md).**

## Description

This [SkeletonModification2D](class_skeletonmodification2d.md) holds a reference to a [SkeletonModificationStack2D](class_skeletonmodificationstack2d.md), allowing you to use multiple modification stacks on a single [Skeleton2D](class_skeleton2d.md).
		**Note:** The modifications in the held [SkeletonModificationStack2D](class_skeletonmodificationstack2d.md) will only be executed if their execution mode matches the execution mode of the SkeletonModification2DStackHolder.

## Methods

| Return | Signature |
| :--- | :--- |
| [SkeletonModificationStack2D](class_skeletonmodificationstack2d.md) | `get_held_modification_stack() const` |
| `void` | `set_held_modification_stack(held_modification_stack: SkeletonModificationStack2D)` |

## Method Descriptions

### `get_held_modification_stack() const`

Returns the [SkeletonModificationStack2D](class_skeletonmodificationstack2d.md) that this modification is holding.

### `set_held_modification_stack(held_modification_stack: SkeletonModificationStack2D)`

Sets the [SkeletonModificationStack2D](class_skeletonmodificationstack2d.md) that this modification is holding. This modification stack will then be executed when this modification is executed.

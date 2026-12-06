# Container

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Control](class_control.md)

**Base class for all GUI containers.**

## Description

Base class for all GUI containers. A [Container](class_container.md) automatically arranges its child controls in a certain way. This class can be inherited to make custom container types.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `accessibility_region` | `false` |
| [int](class_int.md) | `mouse_filter` | `1` |
| [bool](class_bool.md) | `propagate_maximum_size` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| [PackedInt32Array](class_packedint32array.md) | `_get_allowed_size_flags_horizontal() virtual const` |
| [PackedInt32Array](class_packedint32array.md) | `_get_allowed_size_flags_vertical() virtual const` |
| `void` | `fit_child_in_rect(child: Control, rect: Rect2)` |
| `void` | `queue_sort()` |

## Signals

- **`pre_sort_children()`** — Emitted when children are going to be sorted.
- **`sort_children()`** — Emitted when sorting the children is needed.

## Enumerations & Constants

- `NOTIFICATION_PRE_SORT_CHILDREN = 50` — Notification just before children are going to be sorted, in case there's something to process beforehand.
- `NOTIFICATION_SORT_CHILDREN = 51` — Notification for when sorting the children, it must be obeyed immediately.

## Property Descriptions

### `accessibility_region` (`bool`)

If `true`, this container is marked as a region for accessibility. Use `Control.accessibility_name` to give the region a descriptive name. Screen readers can navigate between regions using landmark navigation.

## Method Descriptions

### `_get_allowed_size_flags_horizontal() virtual const`

Implement to return a list of allowed horizontal `Control.SizeFlags` for child nodes. This doesn't technically prevent the usages of any other size flags, if your implementation requires that. This only limits the options available to the user in the Inspector dock.
				**Note:** Having no size flags is equal to having `Control.SIZE_SHRINK_BEGIN`. As such, this value is always implicitly allowed.

### `_get_allowed_size_flags_vertical() virtual const`

Implement to return a list of allowed vertical `Control.SizeFlags` for child nodes. This doesn't technically prevent the usages of any other size flags, if your implementation requires that. This only limits the options available to the user in the Inspector dock.
				**Note:** Having no size flags is equal to having `Control.SIZE_SHRINK_BEGIN`. As such, this value is always implicitly allowed.

### `fit_child_in_rect(child: Control, rect: Rect2)`

Fit a child control in a given rect. This is mainly a helper for creating custom container classes.

### `queue_sort()`

Queue resort of the contained children. This is called automatically anyway, but can be called upon request.

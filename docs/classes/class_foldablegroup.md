# FoldableGroup

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A group of foldable containers that doesn't allow more than one container to be expanded at a time.**

## Description

A group of [FoldableContainer](class_foldablecontainer.md)-derived nodes. Only one container can be expanded at a time.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `allow_folding_all` | `false` |
| [bool](class_bool.md) | `resource_local_to_scene` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| `FoldableContainer[]` | `get_containers() const` |
| [FoldableContainer](class_foldablecontainer.md) | `get_expanded_container() const` |

## Signals

- **`expanded(container: FoldableContainer)`** — Emitted when one of the containers of the group is expanded.

## Property Descriptions

### `allow_folding_all` (`bool`)

If `true`, it is possible to fold all containers in this FoldableGroup.

## Method Descriptions

### `get_containers() const`

Returns an [Array](class_array.md) of [FoldableContainer](class_foldablecontainer.md)s that have this as their FoldableGroup (see `FoldableContainer.foldable_group`). This is equivalent to [ButtonGroup](class_buttongroup.md) but for FoldableContainers.

### `get_expanded_container() const`

Returns the current expanded container.

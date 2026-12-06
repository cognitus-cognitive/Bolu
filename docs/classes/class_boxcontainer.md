# BoxContainer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Container](class_container.md)

**A container that arranges its child controls horizontally or vertically.**

## Description

A container that arranges its child controls horizontally or vertically, rearranging them automatically when their minimum size changes.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `alignment` | `0` |
| [bool](class_bool.md) | `vertical` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Control](class_control.md) | `add_spacer(begin: bool)` |

## Enumerations & Constants

- [AlignmentMode] `ALIGNMENT_BEGIN = 0` — The child controls will be arranged at the beginning of the container, i.e. top if orientation is vertical, left if orientation is horizontal (right for RTL layout).
- [AlignmentMode] `ALIGNMENT_CENTER = 1` — The child controls will be centered in the container.
- [AlignmentMode] `ALIGNMENT_END = 2` — The child controls will be arranged at the end of the container, i.e. bottom if orientation is vertical, right if orientation is horizontal (left for RTL layout).

## Property Descriptions

### `alignment` (`int`)

The alignment of the container's children (must be one of `ALIGNMENT_BEGIN`, `ALIGNMENT_CENTER`, or `ALIGNMENT_END`).

### `vertical` (`bool`)

If `true`, the [BoxContainer](class_boxcontainer.md) will arrange its children vertically, rather than horizontally.
			Can't be changed when using [HBoxContainer](class_hboxcontainer.md) and [VBoxContainer](class_vboxcontainer.md).

## Method Descriptions

### `add_spacer(begin: bool)`

Adds a [Control](class_control.md) node to the box as a spacer. If `begin` is `true`, it will insert the [Control](class_control.md) node in front of all other children.

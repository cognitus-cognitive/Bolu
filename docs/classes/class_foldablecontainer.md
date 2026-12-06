# FoldableContainer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Container](class_container.md)

**A container that can be expanded/collapsed.**

## Description

A container that can be expanded/collapsed, with a title that can be filled with controls, such as buttons. This is also called an accordion.
		The title can be positioned at the top or bottom of the container. The container can be expanded or collapsed by clicking the title or by pressing `ui_accept` when focused. Child control nodes are hidden when the container is collapsed. Ignores non-control children.
		A FoldableContainer can be grouped with other FoldableContainers so that only one of them can be opened at a time; see `foldable_group` and [FoldableGroup](class_foldablegroup.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `focus_mode` | `2` |
| [FoldableGroup](class_foldablegroup.md) | `foldable_group` | `—` |
| [bool](class_bool.md) | `folded` | `false` |
| [String](class_string.md) | `language` | `""` |
| [int](class_int.md) | `mouse_filter` | `0` |
| [String](class_string.md) | `title` | `""` |
| [int](class_int.md) | `title_alignment` | `0` |
| [int](class_int.md) | `title_position` | `0` |
| [int](class_int.md) | `title_text_direction` | `0` |
| [int](class_int.md) | `title_text_overrun_behavior` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_title_bar_control(control: Control)` |
| `void` | `expand()` |
| `void` | `fold()` |
| `void` | `remove_title_bar_control(control: Control)` |

## Signals

- **`folding_changed(is_folded: bool)`** — Emitted when the container is folded/expanded.

## Enumerations & Constants

- [TitlePosition] `POSITION_TOP = 0` — Makes the title appear at the top of the container.
- [TitlePosition] `POSITION_BOTTOM = 1` — Makes the title appear at the bottom of the container. Also makes all StyleBoxes flipped vertically.

## Property Descriptions

### `foldable_group` (`FoldableGroup`)

The [FoldableGroup](class_foldablegroup.md) associated with the container. When multiple [FoldableContainer](class_foldablecontainer.md) nodes share the same group, only one of them is allowed to be unfolded.

### `folded` (`bool`)

If `true`, the container will become folded and will hide all its children.

### `language` (`String`)

Language code used for text shaping algorithms. If left empty, the current locale is used instead.

### `title` (`String`)

The container's title text.

### `title_alignment` (`int`)

Title's horizontal text alignment.

### `title_position` (`int`)

Title's position.

### `title_text_direction` (`int`)

Title text writing direction.

### `title_text_overrun_behavior` (`int`)

Defines the behavior of the title when the text is longer than the available space.

## Method Descriptions

### `add_title_bar_control(control: Control)`

Adds a [Control](class_control.md) that will be placed next to the container's title, obscuring the clickable area. Prime usage is adding [Button](class_button.md) nodes, but it can be any [Control](class_control.md).
				The control will be added as a child of this container and removed from previous parent if necessary. The controls will be placed aligned to the right, with the first added control being the leftmost one.

### `expand()`

Expands the container and emits `folding_changed`.

### `fold()`

Folds the container and emits `folding_changed`.

### `remove_title_bar_control(control: Control)`

Removes a [Control](class_control.md) added with `add_title_bar_control`. The node is not freed automatically, you need to use `Node.queue_free`.

# FlowContainer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Container](class_container.md)

**A container that arranges its child controls horizontally or vertically and wraps them around at the borders.**

## Description

A container that arranges its child controls horizontally or vertically and wraps them around at the borders. This is similar to how text in a book wraps around when no more words can fit on a line.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `alignment` | `0` |
| [int](class_int.md) | `last_wrap_alignment` | `0` |
| [bool](class_bool.md) | `reverse_fill` | `false` |
| [bool](class_bool.md) | `vertical` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_line_count() const` |

## Enumerations & Constants

- [AlignmentMode] `ALIGNMENT_BEGIN = 0` — The child controls will be arranged at the beginning of the container, i.e. top if orientation is vertical, left if orientation is horizontal (right for RTL layout).
- [AlignmentMode] `ALIGNMENT_CENTER = 1` — The child controls will be centered in the container.
- [AlignmentMode] `ALIGNMENT_END = 2` — The child controls will be arranged at the end of the container, i.e. bottom if orientation is vertical, right if orientation is horizontal (left for RTL layout).
- [LastWrapAlignmentMode] `LAST_WRAP_ALIGNMENT_INHERIT = 0` — The last partially filled row or column will wrap aligned to the previous row or column in accordance with `alignment`.
- [LastWrapAlignmentMode] `LAST_WRAP_ALIGNMENT_BEGIN = 1` — The last partially filled row or column will wrap aligned to the beginning of the previous row or column.
- [LastWrapAlignmentMode] `LAST_WRAP_ALIGNMENT_CENTER = 2` — The last partially filled row or column will wrap aligned to the center of the previous row or column.
- [LastWrapAlignmentMode] `LAST_WRAP_ALIGNMENT_END = 3` — The last partially filled row or column will wrap aligned to the end of the previous row or column.

## Property Descriptions

### `alignment` (`int`)

The alignment of the container's children (must be one of `ALIGNMENT_BEGIN`, `ALIGNMENT_CENTER`, or `ALIGNMENT_END`).

### `last_wrap_alignment` (`int`)

The wrap behavior of the last, partially filled row or column (must be one of `LAST_WRAP_ALIGNMENT_INHERIT`, `LAST_WRAP_ALIGNMENT_BEGIN`, `LAST_WRAP_ALIGNMENT_CENTER`, or `LAST_WRAP_ALIGNMENT_END`).

### `reverse_fill` (`bool`)

If `true`, reverses fill direction. Horizontal [FlowContainer](class_flowcontainer.md)s will fill rows bottom to top, vertical [FlowContainer](class_flowcontainer.md)s will fill columns right to left.
			When using a vertical [FlowContainer](class_flowcontainer.md) with a right to left `Control.layout_direction`, columns will fill left to right instead.

### `vertical` (`bool`)

If `true`, the [FlowContainer](class_flowcontainer.md) will arrange its children vertically, rather than horizontally.
			Can't be changed when using [HFlowContainer](class_hflowcontainer.md) and [VFlowContainer](class_vflowcontainer.md).

## Method Descriptions

### `get_line_count() const`

Returns the current line count.

# StyleBox

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Abstract base class for defining stylized boxes for UI elements.**

## Description

[StyleBox](class_stylebox.md) is an abstract base class for drawing stylized boxes for UI elements. It is used for panels, buttons, [LineEdit](class_lineedit.md) backgrounds, [Tree](class_tree.md) backgrounds, etc. and also for testing a transparency mask for pointer signals. If mask test fails on a [StyleBox](class_stylebox.md) assigned as mask to a control, clicks and motion signals will go through it to the one below.
		**Note:** For control nodes that have *Theme Properties*, the `focus` [StyleBox](class_stylebox.md) is displayed over the `normal`, `hover` or `pressed` [StyleBox](class_stylebox.md). This makes the `focus` [StyleBox](class_stylebox.md) more reusable across different nodes.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `content_margin_bottom` | `-1.0` |
| [float](class_float.md) | `content_margin_left` | `-1.0` |
| [float](class_float.md) | `content_margin_right` | `-1.0` |
| [float](class_float.md) | `content_margin_top` | `-1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_draw(to_canvas_item: RID, rect: Rect2) virtual required const` |
| [Rect2](class_rect2.md) | `_get_draw_rect(rect: Rect2) virtual const` |
| [Vector2](class_vector2.md) | `_get_minimum_size() virtual const` |
| [bool](class_bool.md) | `_test_mask(point: Vector2, rect: Rect2) virtual const` |
| `void` | `draw(canvas_item: RID, rect: Rect2) const` |
| [float](class_float.md) | `get_content_margin(margin: int) const` |
| [CanvasItem](class_canvasitem.md) | `get_current_item_drawn() const` |
| [float](class_float.md) | `get_margin(margin: int) const` |
| [Vector2](class_vector2.md) | `get_minimum_size() const` |
| [Vector2](class_vector2.md) | `get_offset() const` |
| `void` | `set_content_margin(margin: int, offset: float)` |
| `void` | `set_content_margin_all(offset: float)` |
| [bool](class_bool.md) | `test_mask(point: Vector2, rect: Rect2) const` |

## Property Descriptions

### `content_margin_bottom` (`float`)

The bottom margin for the contents of this style box. Increasing this value reduces the space available to the contents from the bottom.
			If this value is negative, it is ignored and a child-specific margin is used instead. For example, for [StyleBoxFlat](class_styleboxflat.md), the border thickness (if any) is used instead.
			It is up to the code using this style box to decide what these contents are: for example, a [Button](class_button.md) respects this content margin for the textual contents of the button.
			`get_margin` should be used to fetch this value as consumer instead of reading these properties directly. This is because it correctly respects negative values and the fallback mentioned above.

### `content_margin_left` (`float`)

The left margin for the contents of this style box. Increasing this value reduces the space available to the contents from the left.
			Refer to `content_margin_bottom` for extra considerations.

### `content_margin_right` (`float`)

The right margin for the contents of this style box. Increasing this value reduces the space available to the contents from the right.
			Refer to `content_margin_bottom` for extra considerations.

### `content_margin_top` (`float`)

The top margin for the contents of this style box. Increasing this value reduces the space available to the contents from the top.
			Refer to `content_margin_bottom` for extra considerations.

## Method Descriptions

### `_get_minimum_size() virtual const`

Virtual method to be implemented by the user. Returns a custom minimum size that the stylebox must respect when drawing. By default `get_minimum_size` only takes content margins into account. This method can be overridden to add another size restriction. A combination of the default behavior and the output of this method will be used, to account for both sizes.

### `draw(canvas_item: RID, rect: Rect2) const`

Draws this stylebox using a canvas item identified by the given [RID](class_rid.md).
				The [RID](class_rid.md) value can either be the result of `CanvasItem.get_canvas_item` called on an existing [CanvasItem](class_canvasitem.md)-derived node, or directly from creating a canvas item in the [RenderingServer](class_renderingserver.md) with `RenderingServer.canvas_item_create`.

### `get_content_margin(margin: int) const`

Returns the default margin of the specified `Side`.

### `get_current_item_drawn() const`

Returns the [CanvasItem](class_canvasitem.md) that handles its `CanvasItem.NOTIFICATION_DRAW` or `CanvasItem._draw` callback at this moment.

### `get_margin(margin: int) const`

Returns the content margin offset for the specified `Side`.
				Positive values reduce size inwards, unlike [Control](class_control.md)'s margin values.

### `get_minimum_size() const`

Returns the minimum size that this stylebox can be shrunk to.

### `get_offset() const`

Returns the "offset" of a stylebox. This helper function returns a value equivalent to `Vector2(style.get_margin(MARGIN_LEFT), style.get_margin(MARGIN_TOP))`.

### `set_content_margin(margin: int, offset: float)`

Sets the default value of the specified `Side` to `offset` pixels.

### `set_content_margin_all(offset: float)`

Sets the default margin to `offset` pixels for all sides.

### `test_mask(point: Vector2, rect: Rect2) const`

Test a position in a rectangle, return whether it passes the mask test.

# CanvasLayer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node](class_node.md)

**A node used for independent rendering of objects within a 2D scene.**

## Description

[CanvasItem](class_canvasitem.md)-derived nodes that are direct or indirect children of a [CanvasLayer](class_canvaslayer.md) will be drawn in that layer. The layer is a numeric index that defines the draw order. The default 2D scene renders with index `0`, so a [CanvasLayer](class_canvaslayer.md) with index `-1` will be drawn below, and a [CanvasLayer](class_canvaslayer.md) with index `1` will be drawn above. This order will hold regardless of the `CanvasItem.z_index` of the nodes within each layer.
		[CanvasLayer](class_canvaslayer.md)s can be hidden and they can also optionally follow the viewport. This makes them useful for HUDs like health bar overlays (on layers `1` and higher) or backgrounds (on layers `-1` and lower).
		**Note:** Embedded [Window](class_window.md)s are placed on layer `1024`. [CanvasItem](class_canvasitem.md)s on layers `1025` and higher appear in front of embedded windows.
		**Note:** Each [CanvasLayer](class_canvaslayer.md) is drawn on one specific [Viewport](class_viewport.md) and cannot be shared between multiple [Viewport](class_viewport.md)s, see `custom_viewport`. When using multiple [Viewport](class_viewport.md)s, for example in a split-screen game, you need to create an individual [CanvasLayer](class_canvaslayer.md) for each [Viewport](class_viewport.md) you want it to be drawn on.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Node](class_node.md) | `custom_viewport` | `—` |
| [bool](class_bool.md) | `follow_viewport_enabled` | `false` |
| [float](class_float.md) | `follow_viewport_scale` | `1.0` |
| [int](class_int.md) | `layer` | `1` |
| [Vector2](class_vector2.md) | `offset` | `Vector2(0, 0)` |
| [float](class_float.md) | `rotation` | `0.0` |
| [Vector2](class_vector2.md) | `scale` | `Vector2(1, 1)` |
| [Transform2D](class_transform2d.md) | `transform` | `Transform2D(1, 0, 0, 1, 0, 0)` |
| [bool](class_bool.md) | `visible` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| [RID](class_rid.md) | `get_canvas() const` |
| [Transform2D](class_transform2d.md) | `get_final_transform() const` |
| `void` | `hide()` |
| `void` | `show()` |

## Signals

- **`visibility_changed()`** — Emitted when visibility of the layer is changed. See `visible`.

## Property Descriptions

### `custom_viewport` (`Node`)

The custom [Viewport](class_viewport.md) node assigned to the [CanvasLayer](class_canvaslayer.md). If `null`, uses the default viewport instead.

### `follow_viewport_enabled` (`bool`)

If enabled, the [CanvasLayer](class_canvaslayer.md) maintains its position in world space. If disabled, the [CanvasLayer](class_canvaslayer.md) stays in a fixed position on the screen.
			Together with `follow_viewport_scale`, this can be used for a pseudo-3D effect.

### `follow_viewport_scale` (`float`)

Scales the layer when using `follow_viewport_enabled`. Layers moving into the foreground should have increasing scales, while layers moving into the background should have decreasing scales.

### `layer` (`int`)

Layer index for draw order. Lower values are drawn behind higher values.
			**Note:** If multiple CanvasLayers have the same layer index, [CanvasItem](class_canvasitem.md) children of one CanvasLayer are drawn behind the [CanvasItem](class_canvasitem.md) children of the other CanvasLayer. Which CanvasLayer is drawn in front is non-deterministic.
			**Note:** The layer index should be between `RenderingServer.CANVAS_LAYER_MIN` and `RenderingServer.CANVAS_LAYER_MAX` (inclusive). Any other value will wrap around.

### `offset` (`Vector2`)

The layer's base offset.

### `rotation` (`float`)

The layer's rotation in radians.

### `scale` (`Vector2`)

The layer's scale.

### `transform` (`Transform2D`)

The layer's transform.

### `visible` (`bool`)

If `false`, any [CanvasItem](class_canvasitem.md) under this [CanvasLayer](class_canvaslayer.md) will be hidden.
			Unlike `CanvasItem.visible`, visibility of a [CanvasLayer](class_canvaslayer.md) isn't propagated to underlying layers.

## Method Descriptions

### `get_canvas() const`

Returns the RID of the canvas used by this layer.

### `get_final_transform() const`

Returns the transform from the [CanvasLayer](class_canvaslayer.md)s coordinate system to the [Viewport](class_viewport.md)s coordinate system.

### `hide()`

Hides any [CanvasItem](class_canvasitem.md) under this [CanvasLayer](class_canvaslayer.md). This is equivalent to setting `visible` to `false`.

### `show()`

Shows any [CanvasItem](class_canvasitem.md) under this [CanvasLayer](class_canvaslayer.md). This is equivalent to setting `visible` to `true`.

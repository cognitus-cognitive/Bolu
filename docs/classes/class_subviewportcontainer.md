# SubViewportContainer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Container](class_container.md)

**A container used for displaying the contents of a [SubViewport](class_subviewport.md).**

## Description

A container that displays the contents of underlying [SubViewport](class_subviewport.md) child nodes. It uses the combined size of the [SubViewport](class_subviewport.md)s as minimum size, unless `stretch` is enabled.
		**Note:** Changing a [SubViewportContainer](class_subviewportcontainer.md)'s `Control.scale` will cause its contents to appear distorted. To change its visual size without causing distortion, adjust the node's margins instead (if it's not already in a container).
		**Note:** The [SubViewportContainer](class_subviewportcontainer.md) forwards mouse-enter and mouse-exit notifications to its sub-viewports.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `focus_mode` | `1` |
| [bool](class_bool.md) | `mouse_target` | `false` |
| [bool](class_bool.md) | `stretch` | `false` |
| [int](class_int.md) | `stretch_shrink` | `1` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `_propagate_input_event(event: InputEvent) virtual const` |

## Property Descriptions

### `mouse_target` (`bool`)

Configure, if either the [SubViewportContainer](class_subviewportcontainer.md) or alternatively the [Control](class_control.md) nodes of its [SubViewport](class_subviewport.md) children should be available as targets of mouse-related functionalities, like identifying the drop target in drag-and-drop operations or cursor shape of hovered [Control](class_control.md) node.
			If `false`, the [Control](class_control.md) nodes inside its [SubViewport](class_subviewport.md) children are considered as targets.
			If `true`, the [SubViewportContainer](class_subviewportcontainer.md) itself will be considered as a target.

### `stretch` (`bool`)

If `true`, the sub-viewport will be automatically resized to the control's size.
			**Note:** If `true`, this will prohibit changing `SubViewport.size` of its children manually.

### `stretch_shrink` (`int`)

Divides the sub-viewport's effective resolution by this value while preserving its scale. This can be used to speed up rendering.
			For example, a 1280×720 sub-viewport with `stretch_shrink` set to `2` will be rendered at 640×360 while occupying the same size in the container.
			**Note:** `stretch` must be `true` for this property to work.

## Method Descriptions

### `_propagate_input_event(event: InputEvent) virtual const`

Virtual method to be implemented by the user. If it returns `true`, the `event` is propagated to [SubViewport](class_subviewport.md) children. Propagation doesn't happen if it returns `false`. If the function is not implemented, all events are propagated to SubViewports.

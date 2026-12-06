# CanvasGroup

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**Merges several 2D nodes into a single draw operation.**

## Description

Child [CanvasItem](class_canvasitem.md) nodes of a [CanvasGroup](class_canvasgroup.md) are drawn as a single object. It allows to e.g. draw overlapping translucent 2D nodes without causing the overlapping sections to be more opaque than intended (set the `CanvasItem.self_modulate` property on the [CanvasGroup](class_canvasgroup.md) to achieve this effect).
		**Note:** The [CanvasGroup](class_canvasgroup.md) uses a custom shader to read from the backbuffer to draw its children. Assigning a [Material](class_material.md) to the [CanvasGroup](class_canvasgroup.md) overrides the built-in shader. To duplicate the behavior of the built-in shader in a custom [Shader](class_shader.md), use the following:
		
shader_type canvas_item;
		render_mode unshaded;

		uniform sampler2D screen_texture : hint_screen_texture, repeat_disable, filter_nearest;

		void fragment() {
			vec4 c = textureLod(screen_texture, SCREEN_UV, 0.0);

			if (c.a > 0.0001) {
				c.rgb /= c.a;
			}

			COLOR *= c;
		}

		**Note:** Since [CanvasGroup](class_canvasgroup.md) and `CanvasItem.clip_children` both utilize the backbuffer, children of a [CanvasGroup](class_canvasgroup.md) who have their `CanvasItem.clip_children` set to anything other than `CanvasItem.CLIP_CHILDREN_DISABLED` will not function correctly.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `clear_margin` | `10.0` |
| [float](class_float.md) | `fit_margin` | `10.0` |
| [bool](class_bool.md) | `use_mipmaps` | `false` |

## Property Descriptions

### `clear_margin` (`float`)

Sets the size of the margin used to expand the clearing rect of this [CanvasGroup](class_canvasgroup.md). This expands the area of the backbuffer that will be used by the [CanvasGroup](class_canvasgroup.md). A smaller margin will reduce the area of the backbuffer used which can increase performance, however if `use_mipmaps` is enabled, a small margin may result in mipmap errors at the edge of the [CanvasGroup](class_canvasgroup.md). Accordingly, this should be left as small as possible, but should be increased if artifacts appear along the edges of the canvas group.

### `fit_margin` (`float`)

Sets the size of a margin used to expand the drawable rect of this [CanvasGroup](class_canvasgroup.md). The size of the [CanvasGroup](class_canvasgroup.md) is determined by fitting a rect around its children then expanding that rect by `fit_margin`. This increases both the backbuffer area used and the area covered by the [CanvasGroup](class_canvasgroup.md) both of which can reduce performance. This should be kept as small as possible and should only be expanded when an increased size is needed (e.g. for custom shader effects).

### `use_mipmaps` (`bool`)

If `true`, calculates mipmaps for the backbuffer before drawing the [CanvasGroup](class_canvasgroup.md) so that mipmaps can be used in a custom [ShaderMaterial](class_shadermaterial.md) attached to the [CanvasGroup](class_canvasgroup.md). Generating mipmaps has a performance cost so this should not be enabled unless required.

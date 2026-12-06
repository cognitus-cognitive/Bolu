# CompositorEffect

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**This resource allows for creating a custom rendering effect.**

## Description

This resource defines a custom rendering effect that can be applied to [Viewport](class_viewport.md)s through the viewports' [Environment](class_environment.md). You can implement a callback that is called during rendering at a given stage of the rendering pipeline and allows you to insert additional passes. Note that this callback happens on the rendering thread. CompositorEffect is an abstract base class and must be extended to implement specific rendering logic.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `access_resolved_color` | `—` |
| [bool](class_bool.md) | `access_resolved_depth` | `—` |
| [int](class_int.md) | `effect_callback_type` | `—` |
| [bool](class_bool.md) | `enabled` | `—` |
| [bool](class_bool.md) | `needs_motion_vectors` | `—` |
| [bool](class_bool.md) | `needs_normal_roughness` | `—` |
| [bool](class_bool.md) | `needs_separate_specular` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_render_callback(effect_callback_type: int, render_data: RenderData) virtual` |

## Enumerations & Constants

- [EffectCallbackType] `EFFECT_CALLBACK_TYPE_PRE_OPAQUE = 0` — The callback is called before our opaque rendering pass, but after depth prepass (if applicable).
- [EffectCallbackType] `EFFECT_CALLBACK_TYPE_POST_OPAQUE = 1` — The callback is called after our opaque rendering pass, but before our sky is rendered.
- [EffectCallbackType] `EFFECT_CALLBACK_TYPE_POST_SKY = 2` — The callback is called after our sky is rendered, but before our back buffers are created (and if enabled, before subsurface scattering and/or screen space reflections).
- [EffectCallbackType] `EFFECT_CALLBACK_TYPE_PRE_TRANSPARENT = 3` — The callback is called before our transparent rendering pass, but after our sky is rendered and we've created our back buffers.
- [EffectCallbackType] `EFFECT_CALLBACK_TYPE_POST_TRANSPARENT = 4` — The callback is called after our transparent rendering pass, but before any built-in post-processing effects and output to our render target.
- [EffectCallbackType] `EFFECT_CALLBACK_TYPE_MAX = 5` — Represents the size of the `EffectCallbackType` enum.

## Property Descriptions

### `access_resolved_color` (`bool`)

If `true` and MSAA is enabled, this will trigger a color buffer resolve before the effect is run.
			**Note:** In `_render_callback`, to access the resolved buffer use:
			
var render_scene_buffers = render_data.get_render_scene_buffers()
			var color_buffer = render_scene_buffers.get_texture("render_buffers", "color")

### `access_resolved_depth` (`bool`)

If `true` and MSAA is enabled, this will trigger a depth buffer resolve before the effect is run.
			**Note:** In `_render_callback`, to access the resolved buffer use:
			
var render_scene_buffers = render_data.get_render_scene_buffers()
			var depth_buffer = render_scene_buffers.get_texture("render_buffers", "depth")

### `effect_callback_type` (`int`)

The type of effect that is implemented, determines at what stage of rendering the callback is called.

### `enabled` (`bool`)

If `true` this rendering effect is applied to any viewport it is added to.

### `needs_motion_vectors` (`bool`)

If `true` this triggers motion vectors being calculated during the opaque render state.
			**Note:** In `_render_callback`, to access the motion vector buffer use:
			
var render_scene_buffers = render_data.get_render_scene_buffers()
			var motion_buffer = render_scene_buffers.get_velocity_texture()

### `needs_normal_roughness` (`bool`)

If `true` this triggers normal and roughness data to be output during our depth pre-pass, only applicable for the Forward+ renderer.
			**Note:** In `_render_callback`, to access the roughness buffer use:
			
var render_scene_buffers = render_data.get_render_scene_buffers()
			var roughness_buffer = render_scene_buffers.get_texture("forward_clustered", "normal_roughness")

			The raw normal and roughness buffer is stored in an optimized format, different than the one available in Spatial shaders. When sampling the buffer, a conversion function must be applied. Use this function, copied from `here`(https://github.com/godotengine/godot/blob/da5f39889f155658cef7f7ec3cc1abb94e17d815/servers/rendering/renderer_rd/shaders/forward_clustered/scene_forward_clustered_inc.glsl#L334-L341):
			
vec4 normal_roughness_compatibility(vec4 p_normal_roughness) {
				float roughness = p_normal_roughness.w;
				if (roughness > 0.5) {
					roughness = 1.0 - roughness;
				}
				roughness /= (127.0 / 255.0);
				return vec4(normalize(p_normal_roughness.xyz * 2.0 - 1.0) * 0.5 + 0.5, roughness);
			}

### `needs_separate_specular` (`bool`)

If `true` this triggers specular data being rendered to a separate buffer and combined after effects have been applied, only applicable for the Forward+ renderer.

## Method Descriptions

### `_render_callback(effect_callback_type: int, render_data: RenderData) virtual`

Implement this function with your custom rendering code. `effect_callback_type` should always match the effect callback type you've specified in `effect_callback_type`. `render_data` provides access to the rendering state, it is only valid during rendering and should not be stored.

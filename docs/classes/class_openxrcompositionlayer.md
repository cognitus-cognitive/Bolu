# OpenXRCompositionLayer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**The parent class of all OpenXR composition layer nodes.**

## Description

Composition layers allow 2D viewports to be displayed inside of the headset by the XR compositor through special projections that retain their quality. This allows for rendering clear text while keeping the layer at a native resolution.
		**Note:** If the OpenXR runtime doesn't support the given composition layer type, a fallback mesh can be generated with a [ViewportTexture](class_viewporttexture.md), in order to emulate the composition layer.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `alpha_blend` | `false` |
| [Vector2i](class_vector2i.md) | `android_surface_size` | `Vector2i(1024, 1024)` |
| [bool](class_bool.md) | `enable_hole_punch` | `false` |
| [int](class_int.md) | `eye_visibility` | `0` |
| [SubViewport](class_subviewport.md) | `layer_viewport` | `—` |
| [bool](class_bool.md) | `protected_content` | `false` |
| [int](class_int.md) | `sort_order` | `1` |
| [int](class_int.md) | `swapchain_state_alpha_swizzle` | `3` |
| [int](class_int.md) | `swapchain_state_blue_swizzle` | `2` |
| [Color](class_color.md) | `swapchain_state_border_color` | `Color(0, 0, 0, 0)` |
| [int](class_int.md) | `swapchain_state_green_swizzle` | `1` |
| [int](class_int.md) | `swapchain_state_horizontal_wrap` | `0` |
| [int](class_int.md) | `swapchain_state_mag_filter` | `1` |
| [float](class_float.md) | `swapchain_state_max_anisotropy` | `1.0` |
| [int](class_int.md) | `swapchain_state_min_filter` | `1` |
| [int](class_int.md) | `swapchain_state_mipmap_mode` | `2` |
| [int](class_int.md) | `swapchain_state_red_swizzle` | `0` |
| [int](class_int.md) | `swapchain_state_vertical_wrap` | `0` |
| [bool](class_bool.md) | `use_android_surface` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| [JavaObject](class_javaobject.md) | `get_android_surface()` |
| [Vector2](class_vector2.md) | `intersects_ray(origin: Vector3, direction: Vector3) const` |
| [bool](class_bool.md) | `is_natively_supported() const` |

## Enumerations & Constants

- [Filter] `FILTER_NEAREST = 0` — Perform nearest-neighbor filtering when sampling the texture.
- [Filter] `FILTER_LINEAR = 1` — Perform linear filtering when sampling the texture.
- [Filter] `FILTER_CUBIC = 2` — Perform cubic filtering when sampling the texture.
- [MipmapMode] `MIPMAP_MODE_DISABLED = 0` — Disable mipmapping.
			**Note:** Mipmapping can only be disabled in the Compatibility renderer.
- [MipmapMode] `MIPMAP_MODE_NEAREST = 1` — Use the mipmap of the nearest resolution.
- [MipmapMode] `MIPMAP_MODE_LINEAR = 2` — Use linear interpolation of the two mipmaps of the nearest resolution.
- [Wrap] `WRAP_CLAMP_TO_BORDER = 0` — Clamp the texture to its specified border color.
- [Wrap] `WRAP_CLAMP_TO_EDGE = 1` — Clamp the texture to its edge color.
- [Wrap] `WRAP_REPEAT = 2` — Repeat the texture infinitely.
- [Wrap] `WRAP_MIRRORED_REPEAT = 3` — Repeat the texture infinitely, mirroring it on each repeat.
- [Wrap] `WRAP_MIRROR_CLAMP_TO_EDGE = 4` — Mirror the texture once and then clamp the texture to its edge color.
			**Note:** This wrap mode is not available in the Compatibility renderer.
- [Swizzle] `SWIZZLE_RED = 0` — Maps a color channel to the value of the red channel.
- [Swizzle] `SWIZZLE_GREEN = 1` — Maps a color channel to the value of the green channel.
- [Swizzle] `SWIZZLE_BLUE = 2` — Maps a color channel to the value of the blue channel.
- [Swizzle] `SWIZZLE_ALPHA = 3` — Maps a color channel to the value of the alpha channel.
- [Swizzle] `SWIZZLE_ZERO = 4` — Maps a color channel to the value of zero.
- [Swizzle] `SWIZZLE_ONE = 5` — Maps a color channel to the value of one.
- [EyeVisibility] `EYE_VISIBILITY_BOTH = 0` — The layer is visible to both the left and right eyes.
- [EyeVisibility] `EYE_VISIBILITY_LEFT = 1` — The layer is visible only to the left eye.
- [EyeVisibility] `EYE_VISIBILITY_RIGHT = 2` — The layer is visible only to the right eye.

## Property Descriptions

### `alpha_blend` (`bool`)

Enables the blending the layer using its alpha channel.
			Can be combined with `Viewport.transparent_bg` to give the layer a transparent background.

### `android_surface_size` (`Vector2i`)

The size of the Android surface to create if `use_android_surface` is enabled.

### `enable_hole_punch` (`bool`)

Enables a technique called "hole punching", which allows putting the composition layer behind the main projection layer (i.e. setting `sort_order` to a negative value) while "punching a hole" through everything rendered by Bolu so that the layer is still visible.
			This can be used to create the illusion that the composition layer exists in the same 3D space as everything rendered by Bolu, allowing objects to appear to pass both behind or in front of the composition layer.

### `eye_visibility` (`int`)

The eye(s) the composition layer is visible to.
			**Note:** Not all composition layer types or runtimes support restricting visibility to a single eye.

### `layer_viewport` (`SubViewport`)

The [SubViewport](class_subviewport.md) to render on the composition layer.

### `protected_content` (`bool`)

If enabled, the OpenXR swapchain will be created with the `XR_SWAPCHAIN_CREATE_PROTECTED_CONTENT_BIT` flag, which will protect its contents from CPU access.
			When used with an Android Surface, this may allow DRM content to be presented, and will only take effect when the Surface is first created; later changes to this property will have no effect.

### `sort_order` (`int`)

The sort order for this composition layer. Higher numbers will be shown in front of lower numbers.
			**Note:** This will have no effect if a fallback mesh is being used.

### `swapchain_state_alpha_swizzle` (`int`)

The swizzle value for the alpha channel of the swapchain state.
			**Note:** This property only has an effect on devices that support the OpenXR XR_FB_swapchain_update_state OpenGLES/Vulkan extensions.

### `swapchain_state_blue_swizzle` (`int`)

The swizzle value for the blue channel of the swapchain state.
			**Note:** This property only has an effect on devices that support the OpenXR XR_FB_swapchain_update_state OpenGLES/Vulkan extensions.

### `swapchain_state_border_color` (`Color`)

The border color of the swapchain state that is used when the wrap mode clamps to the border.
			**Note:** This property only has an effect on devices that support the OpenXR XR_FB_swapchain_update_state OpenGLES/Vulkan extensions.

### `swapchain_state_green_swizzle` (`int`)

The swizzle value for the green channel of the swapchain state.
			**Note:** This property only has an effect on devices that support the OpenXR XR_FB_swapchain_update_state OpenGLES/Vulkan extensions.

### `swapchain_state_horizontal_wrap` (`int`)

The horizontal wrap mode of the swapchain state.
			**Note:** This property only has an effect on devices that support the OpenXR XR_FB_swapchain_update_state OpenGLES/Vulkan extensions.

### `swapchain_state_mag_filter` (`int`)

The magnification filter of the swapchain state.
			**Note:** This property only has an effect on devices that support the OpenXR XR_FB_swapchain_update_state OpenGLES/Vulkan extensions.

### `swapchain_state_max_anisotropy` (`float`)

The max anisotropy of the swapchain state.
			**Note:** This property only has an effect on devices that support the OpenXR XR_FB_swapchain_update_state OpenGLES/Vulkan extensions.

### `swapchain_state_min_filter` (`int`)

The minification filter of the swapchain state.
			**Note:** This property only has an effect on devices that support the OpenXR XR_FB_swapchain_update_state OpenGLES/Vulkan extensions.

### `swapchain_state_mipmap_mode` (`int`)

The mipmap mode of the swapchain state.
			**Note:** This property only has an effect on devices that support the OpenXR XR_FB_swapchain_update_state OpenGLES/Vulkan extensions.

### `swapchain_state_red_swizzle` (`int`)

The swizzle value for the red channel of the swapchain state.
			**Note:** This property only has an effect on devices that support the OpenXR XR_FB_swapchain_update_state OpenGLES/Vulkan extensions.

### `swapchain_state_vertical_wrap` (`int`)

The vertical wrap mode of the swapchain state.
			**Note:** This property only has an effect on devices that support the OpenXR XR_FB_swapchain_update_state OpenGLES/Vulkan extensions.

### `use_android_surface` (`bool`)

If enabled, an Android surface will be created (with the dimensions from `android_surface_size`) which will provide the 2D content for the composition layer, rather than using `layer_viewport`.
			See `get_android_surface` for information about how to get the surface so that your application can draw to it.
			**Note:** This will only work in Android builds.

## Method Descriptions

### `get_android_surface()`

Returns a [JavaObject](class_javaobject.md) representing an `android.view.Surface` if `use_android_surface` is enabled and OpenXR has created the surface. Otherwise, this will return `null`.
				**Note:** The surface can only be created during an active OpenXR session. So, if `use_android_surface` is enabled outside of an OpenXR session, it won't be created until a new session fully starts.

### `intersects_ray(origin: Vector3, direction: Vector3) const`

Returns UV coordinates where the given ray intersects with the composition layer. `origin` and `direction` must be in global space.
				Returns `Vector2(-1.0, -1.0)` if the ray doesn't intersect.

### `is_natively_supported() const`

Returns `true` if the OpenXR runtime natively supports this composition layer type.
				**Note:** This will only return an accurate result after the OpenXR session has started.

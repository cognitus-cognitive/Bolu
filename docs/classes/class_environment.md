# Environment

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Resource for environment nodes (like [WorldEnvironment](class_worldenvironment.md)) that define multiple rendering options.**

## Description

Resource for environment nodes (like [WorldEnvironment](class_worldenvironment.md)) that define multiple environment operations (such as background [Sky](class_sky.md) or [Color](class_color.md), ambient light, fog, depth-of-field...). These parameters affect the final render of the scene. The order of these operations is:
		- Depth of Field Blur
		- Auto Exposure
		- Glow
		- Tonemap
		- Adjustments

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `adjustment_brightness` | `1.0` |
| [Texture](class_texture.md) | `adjustment_color_correction` | `—` |
| [float](class_float.md) | `adjustment_contrast` | `1.0` |
| [bool](class_bool.md) | `adjustment_enabled` | `false` |
| [float](class_float.md) | `adjustment_saturation` | `1.0` |
| [Color](class_color.md) | `ambient_light_color` | `Color(0, 0, 0, 1)` |
| [float](class_float.md) | `ambient_light_energy` | `1.0` |
| [float](class_float.md) | `ambient_light_sky_contribution` | `1.0` |
| [int](class_int.md) | `ambient_light_source` | `0` |
| [int](class_int.md) | `background_camera_feed_id` | `1` |
| [int](class_int.md) | `background_canvas_max_layer` | `0` |
| [Color](class_color.md) | `background_color` | `Color(0, 0, 0, 1)` |
| [float](class_float.md) | `background_energy_multiplier` | `1.0` |
| [float](class_float.md) | `background_intensity` | `30000.0` |
| [int](class_int.md) | `background_mode` | `0` |
| [float](class_float.md) | `fog_aerial_perspective` | `0.0` |
| [float](class_float.md) | `fog_density` | `0.01` |
| [float](class_float.md) | `fog_depth_begin` | `10.0` |
| [float](class_float.md) | `fog_depth_curve` | `1.0` |
| [float](class_float.md) | `fog_depth_end` | `100.0` |
| [bool](class_bool.md) | `fog_enabled` | `false` |
| [float](class_float.md) | `fog_height` | `0.0` |
| [float](class_float.md) | `fog_height_density` | `0.0` |
| [Color](class_color.md) | `fog_light_color` | `Color(0.518, 0.553, 0.608, 1)` |
| [float](class_float.md) | `fog_light_energy` | `1.0` |
| [int](class_int.md) | `fog_mode` | `0` |
| [float](class_float.md) | `fog_sky_affect` | `1.0` |
| [float](class_float.md) | `fog_sun_scatter` | `0.0` |
| [int](class_int.md) | `glow_blend_mode` | `1` |
| [float](class_float.md) | `glow_bloom` | `0.0` |
| [bool](class_bool.md) | `glow_enabled` | `false` |
| [float](class_float.md) | `glow_hdr_luminance_cap` | `12.0` |
| [float](class_float.md) | `glow_hdr_scale` | `2.0` |
| [float](class_float.md) | `glow_hdr_threshold` | `1.0` |
| [float](class_float.md) | `glow_intensity` | `0.3` |
| [float](class_float.md) | `glow_levels/1` | `0.0` |
| [float](class_float.md) | `glow_levels/2` | `0.8` |
| [float](class_float.md) | `glow_levels/3` | `0.4` |
| [float](class_float.md) | `glow_levels/4` | `0.1` |
| [float](class_float.md) | `glow_levels/5` | `0.0` |
| [float](class_float.md) | `glow_levels/6` | `0.0` |
| [float](class_float.md) | `glow_levels/7` | `0.0` |
| [Texture](class_texture.md) | `glow_map` | `—` |
| [float](class_float.md) | `glow_map_strength` | `0.8` |
| [float](class_float.md) | `glow_mix` | `0.05` |
| [bool](class_bool.md) | `glow_normalized` | `false` |
| [float](class_float.md) | `glow_strength` | `1.0` |
| [int](class_int.md) | `reflected_light_source` | `0` |
| [float](class_float.md) | `sdfgi_bounce_feedback` | `0.5` |
| [float](class_float.md) | `sdfgi_cascade0_distance` | `12.8` |
| [int](class_int.md) | `sdfgi_cascades` | `4` |
| [bool](class_bool.md) | `sdfgi_enabled` | `false` |
| [float](class_float.md) | `sdfgi_energy` | `1.0` |
| [float](class_float.md) | `sdfgi_max_distance` | `204.8` |
| [float](class_float.md) | `sdfgi_min_cell_size` | `0.2` |
| [float](class_float.md) | `sdfgi_normal_bias` | `1.1` |
| [float](class_float.md) | `sdfgi_probe_bias` | `1.1` |
| [bool](class_bool.md) | `sdfgi_read_sky_light` | `true` |
| [bool](class_bool.md) | `sdfgi_use_occlusion` | `false` |
| [int](class_int.md) | `sdfgi_y_scale` | `1` |
| [Sky](class_sky.md) | `sky` | `—` |
| [float](class_float.md) | `sky_custom_fov` | `0.0` |
| [Vector3](class_vector3.md) | `sky_rotation` | `Vector3(0, 0, 0)` |
| [float](class_float.md) | `ssao_ao_channel_affect` | `0.0` |
| [float](class_float.md) | `ssao_detail` | `0.5` |
| [bool](class_bool.md) | `ssao_enabled` | `false` |
| [float](class_float.md) | `ssao_horizon` | `0.06` |
| [float](class_float.md) | `ssao_intensity` | `2.0` |
| [float](class_float.md) | `ssao_light_affect` | `0.0` |
| [float](class_float.md) | `ssao_power` | `1.5` |
| [float](class_float.md) | `ssao_radius` | `1.0` |
| [float](class_float.md) | `ssao_sharpness` | `0.98` |
| [bool](class_bool.md) | `ssil_enabled` | `false` |
| [float](class_float.md) | `ssil_intensity` | `1.0` |
| [float](class_float.md) | `ssil_normal_rejection` | `1.0` |
| [float](class_float.md) | `ssil_radius` | `5.0` |
| [float](class_float.md) | `ssil_sharpness` | `0.98` |
| [float](class_float.md) | `ssr_depth_tolerance` | `0.5` |
| [bool](class_bool.md) | `ssr_enabled` | `false` |
| [float](class_float.md) | `ssr_fade_in` | `0.15` |
| [float](class_float.md) | `ssr_fade_out` | `2.0` |
| [int](class_int.md) | `ssr_max_steps` | `64` |
| [float](class_float.md) | `tonemap_agx_contrast` | `1.25` |
| [float](class_float.md) | `tonemap_agx_white` | `16.29` |
| [float](class_float.md) | `tonemap_exposure` | `1.0` |
| [int](class_int.md) | `tonemap_mode` | `0` |
| [float](class_float.md) | `tonemap_white` | `1.0` |
| [Color](class_color.md) | `volumetric_fog_albedo` | `Color(1, 1, 1, 1)` |
| [float](class_float.md) | `volumetric_fog_ambient_inject` | `0.0` |
| [float](class_float.md) | `volumetric_fog_anisotropy` | `0.2` |
| [float](class_float.md) | `volumetric_fog_density` | `0.05` |
| [float](class_float.md) | `volumetric_fog_detail_spread` | `2.0` |
| [Color](class_color.md) | `volumetric_fog_emission` | `Color(0, 0, 0, 1)` |
| [float](class_float.md) | `volumetric_fog_emission_energy` | `1.0` |
| [bool](class_bool.md) | `volumetric_fog_enabled` | `false` |
| [float](class_float.md) | `volumetric_fog_gi_inject` | `1.0` |
| [float](class_float.md) | `volumetric_fog_length` | `64.0` |
| [float](class_float.md) | `volumetric_fog_sky_affect` | `1.0` |
| [float](class_float.md) | `volumetric_fog_temporal_reprojection_amount` | `0.9` |
| [bool](class_bool.md) | `volumetric_fog_temporal_reprojection_enabled` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| [float](class_float.md) | `get_glow_level(idx: int) const` |
| `void` | `set_glow_level(idx: int, intensity: float)` |

## Enumerations & Constants

- [BGMode] `BG_CLEAR_COLOR = 0` — Clears the background using the clear color defined in `ProjectSettings.rendering/environment/defaults/default_clear_color`.
- [BGMode] `BG_COLOR = 1` — Clears the background using a custom clear color.
- [BGMode] `BG_SKY = 2` — Displays a user-defined sky in the background.
- [BGMode] `BG_CANVAS = 3` — Displays a [CanvasLayer](class_canvaslayer.md) in the background.
- [BGMode] `BG_KEEP = 4` — Keeps on screen every pixel drawn in the background. This is the fastest background mode, but it can only be safely used in fully-interior scenes (no visible sky or sky reflections). If enabled in a scene where the background is visible, "ghost trail" artifacts will be visible when moving the camera.
- [BGMode] `BG_CAMERA_FEED = 5` — Displays a camera feed in the background.
- [BGMode] `BG_MAX = 6` — Represents the size of the `BGMode` enum.
- [AmbientSource] `AMBIENT_SOURCE_BG = 0` — Gather ambient light from whichever source is specified as the background.
- [AmbientSource] `AMBIENT_SOURCE_DISABLED = 1` — Disable ambient light. This provides a slight performance boost over `AMBIENT_SOURCE_SKY`.
- [AmbientSource] `AMBIENT_SOURCE_COLOR = 2` — Specify a specific [Color](class_color.md) for ambient light. This provides a slight performance boost over `AMBIENT_SOURCE_SKY`.
- [AmbientSource] `AMBIENT_SOURCE_SKY = 3` — Gather ambient light from the [Sky](class_sky.md) regardless of what the background is.
- [ReflectionSource] `REFLECTION_SOURCE_BG = 0` — Use the background for reflections.
- [ReflectionSource] `REFLECTION_SOURCE_DISABLED = 1` — Disable reflections. This provides a slight performance boost over other options.
- [ReflectionSource] `REFLECTION_SOURCE_SKY = 2` — Use the [Sky](class_sky.md) for reflections regardless of what the background is.
- [ToneMapper] `TONE_MAPPER_LINEAR = 0` — Does not modify color data, resulting in a linear tonemapping curve which unnaturally clips bright values, causing bright lighting to look blown out. The simplest and fastest tonemapper.
- [ToneMapper] `TONE_MAPPER_REINHARDT = 1` — A simple tonemapping curve that rolls off bright values to prevent clipping. This results in an image that can appear dull and low contrast. Slower than `TONE_MAPPER_LINEAR`.
			**Note:** When `tonemap_white` is left at the default value of `1.0`, `TONE_MAPPER_REINHARDT` produces an identical image to `TONE_MAPPER_LINEAR`.
- [ToneMapper] `TONE_MAPPER_FILMIC = 2` — Uses a film-like tonemapping curve to prevent clipping of bright values and provide better contrast than `TONE_MAPPER_REINHARDT`. Slightly slower than `TONE_MAPPER_REINHARDT`.
			**Note:** This tonemapper does not support HDR output because it produces output in the SDR range. It is recommended to use a different tonemapper when rendering to an HDR screen.
- [ToneMapper] `TONE_MAPPER_ACES = 3` — Uses a high-contrast film-like tonemapping curve and desaturates bright values for a more realistic appearance. Slightly slower than `TONE_MAPPER_FILMIC`.
			**Note:** This tonemapping operator is called "ACES Fitted" in Bolu 3.x.
			**Note:** This tonemapper does not support HDR output because it produces output in the SDR range. It is recommended to use a different tonemapper when rendering to an HDR screen.
- [ToneMapper] `TONE_MAPPER_AGX = 4` — Uses an adjustable film-like tonemapping curve and desaturates bright values for a more realistic appearance. Better than other tonemappers at maintaining the hue of colors as they become brighter. The slowest tonemapping option.
- [GlowBlendMode] `GLOW_BLEND_MODE_ADDITIVE = 0` — Adds the glow effect to the scene.
- [GlowBlendMode] `GLOW_BLEND_MODE_SCREEN = 1` — Adds the glow effect to the scene after modifying the glow influence based on the scene value; dark values will be highly influenced by glow and bright values will not be influenced by glow. This approach avoids bright values becoming overly bright from the glow effect. `tonemap_white` is used to determine the maximum scene value where the glow should have no influence. When `tonemap_mode` is set to `TONE_MAPPER_LINEAR` and `Viewport.use_hdr_2d` is `true`, the parent window's `Window.get_output_max_linear_value` will be used as the maximum scene value.
- [GlowBlendMode] `GLOW_BLEND_MODE_SOFTLIGHT = 2` — Adds the glow effect to the tonemapped image after modifying the glow influence based on the image value; dark values and bright values will not be influenced by glow and mid-range values will be highly influenced by glow. This approach avoids bright values becoming overly bright from the glow effect. The glow will have the largest influence on image values of `0.25` and will have no influence when applied to image values greater than `1.0`.
			**Note:** This blend mode does not support HDR output because expects a maximum output value of `1.0`. It is recommended to use a different blend mode when rendering to an HDR screen.
- [GlowBlendMode] `GLOW_BLEND_MODE_REPLACE = 3` — Replaces all pixels' color by the glow effect. This can be used to simulate a full-screen blur effect by tweaking the glow parameters to match the original image's brightness or to preview glow configuration in the editor.
- [GlowBlendMode] `GLOW_BLEND_MODE_MIX = 4` — Mixes the glow image with the scene image. Best used with `glow_bloom` to avoid darkening the scene.
- [FogMode] `FOG_MODE_EXPONENTIAL = 0` — Use a physically-based fog model defined primarily by fog density.
- [FogMode] `FOG_MODE_DEPTH = 1` — Use a simple fog model defined by start and end positions and a custom curve. While not physically accurate, this model can be useful when you need more artistic control.
- [SDFGIYScale] `SDFGI_Y_SCALE_50_PERCENT = 0` — Use 50% scale for SDFGI on the Y (vertical) axis. SDFGI cells will be twice as short as they are wide. This allows providing increased GI detail and reduced light leaking with thin floors and ceilings. This is usually the best choice for scenes that don't feature much verticality.
- [SDFGIYScale] `SDFGI_Y_SCALE_75_PERCENT = 1` — Use 75% scale for SDFGI on the Y (vertical) axis. This is a balance between the 50% and 100% SDFGI Y scales.
- [SDFGIYScale] `SDFGI_Y_SCALE_100_PERCENT = 2` — Use 100% scale for SDFGI on the Y (vertical) axis. SDFGI cells will be as tall as they are wide. This is usually the best choice for highly vertical scenes. The downside is that light leaking may become more noticeable with thin floors and ceilings.

## Property Descriptions

### `adjustment_brightness` (`float`)

Applies a simple brightness adjustment to the rendered image after tonemaping. To adjust scene brightness use `tonemap_exposure` instead, which is applied before tonemapping and thus less prone to issues with bright colors. Effective only if `adjustment_enabled` is `true`.

### `adjustment_color_correction` (`Texture`)

The [Texture2D](class_texture2d.md) or [Texture3D](class_texture3d.md) lookup table (LUT) to use for the built-in post-process color grading. Can use a [GradientTexture1D](class_gradienttexture1d.md) for a 1-dimensional LUT, or a [Texture3D](class_texture3d.md) for a more complex LUT. Effective only if `adjustment_enabled` is `true`.
			**Note:** Color correction does not currently support HDR output due to only supporting values in the SDR (0.0 to 1.0) range.

### `adjustment_contrast` (`float`)

Increasing `adjustment_contrast` will make dark values darker and bright values brighter. This simple adjustment is applied to the rendered image after tonemaping. When set to a value greater than `1.0`, `adjustment_contrast` is prone to clipping colors that become too bright or too dark. Effective only if `adjustment_enabled` is `true`.

### `adjustment_enabled` (`bool`)

If `true`, enables the `adjustment_*` properties provided by this resource. If `false`, modifications to the `adjustment_*` properties will have no effect on the rendered scene.

### `adjustment_saturation` (`float`)

Applies a simple saturation adjustment to the rendered image after tonemaping. When `adjustment_saturation` is set to `0.0`, the rendered image will be fully converted to a grayscale image. Effective only if `adjustment_enabled` is `true`.

### `ambient_light_color` (`Color`)

The ambient light's [Color](class_color.md). Only effective if `ambient_light_sky_contribution` is lower than `1.0` (exclusive).

### `ambient_light_energy` (`float`)

The ambient light's energy. The higher the value, the stronger the light. Only effective if `ambient_light_sky_contribution` is lower than `1.0` (exclusive).

### `ambient_light_sky_contribution` (`float`)

Defines the amount of light that the sky brings on the scene. A value of `0.0` means that the sky's light emission has no effect on the scene illumination, thus all ambient illumination is provided by the ambient light. On the contrary, a value of `1.0` means that *all* the light that affects the scene is provided by the sky, thus the ambient light parameter has no effect on the scene.
			**Note:** `ambient_light_sky_contribution` is internally clamped between `0.0` and `1.0` (inclusive).

### `ambient_light_source` (`int`)

The ambient light source to use for rendering materials and global illumination.

### `background_camera_feed_id` (`int`)

The ID of the camera feed to show in the background.

### `background_canvas_max_layer` (`int`)

The maximum layer ID to display. Only effective when using the `BG_CANVAS` background mode.

### `background_color` (`Color`)

The [Color](class_color.md) displayed for clear areas of the scene. Only effective when using the `BG_COLOR` background mode.

### `background_energy_multiplier` (`float`)

Multiplier for background energy. Increase to make background brighter, decrease to make background dimmer.

### `background_intensity` (`float`)

Luminance of background measured in nits (candela per square meter). Only used when `ProjectSettings.rendering/lights_and_shadows/use_physical_light_units` is enabled. The default value is roughly equivalent to the sky at midday.

### `background_mode` (`int`)

The background mode.

### `fog_aerial_perspective` (`float`)

If set above `0.0` (exclusive), blends between the fog's color and the color of the background [Sky](class_sky.md), as read from the radiance cubemap. This has a small performance cost when set above `0.0`. Must have `background_mode` set to `BG_SKY`.
			This is useful to simulate [aerial perspective](https://en.wikipedia.org/wiki/Aerial_perspective) in large scenes with low density fog. However, it is not very useful for high-density fog, as the sky will shine through. When set to `1.0`, the fog color comes completely from the [Sky](class_sky.md). If set to `0.0`, aerial perspective is disabled.
			Notice that this does not sample the [Sky](class_sky.md) directly, but rather the radiance cubemap. The cubemap is sampled at a mipmap level depending on the depth of the rendered pixel; the farther away, the higher the resolution of the sampled mipmap. This results in the actual color being a blurred version of the sky, with more blur closer to the camera. The highest mipmap resolution is used at a depth of `Camera3D.far`.

### `fog_density` (`float`)

The fog density to be used. This is demonstrated in different ways depending on the `fog_mode` mode chosen:
			**Exponential Fog Mode:** Higher values result in denser fog. The fog rendering is exponential like in real life.
			**Depth Fog mode:** The maximum intensity of the deep fog, effect will appear in the distance (relative to the camera). At `1.0` the fog will fully obscure the scene, at `0.0` the fog will not be visible.

### `fog_depth_begin` (`float`)

The fog's depth starting distance from the camera. Only available when `fog_mode` is set to `FOG_MODE_DEPTH`.

### `fog_depth_curve` (`float`)

The fog depth's intensity curve. A number of presets are available in the Inspector by right-clicking the curve. Only available when `fog_mode` is set to `FOG_MODE_DEPTH`.

### `fog_depth_end` (`float`)

The fog's depth end distance from the camera. If this value is set to `0`, it will be equal to the current camera's `Camera3D.far` value. Only available when `fog_mode` is set to `FOG_MODE_DEPTH`.

### `fog_enabled` (`bool`)

If `true`, fog effects are enabled.

### `fog_height` (`float`)

The height at which the height fog effect begins.

### `fog_height_density` (`float`)

The density used to increase fog as height decreases. To make fog increase as height increases, use a negative value.

### `fog_light_color` (`Color`)

The fog's color.

### `fog_light_energy` (`float`)

The fog's brightness. Higher values result in brighter fog.

### `fog_mode` (`int`)

The fog mode.

### `fog_sky_affect` (`float`)

The factor to use when affecting the sky with non-volumetric fog. `1.0` means that fog can fully obscure the sky. Lower values reduce the impact of fog on sky rendering, with `0.0` not affecting sky rendering at all.
			**Note:** `fog_sky_affect` has no visual effect if `fog_aerial_perspective` is `1.0`.

### `fog_sun_scatter` (`float`)

If set above `0.0`, renders the scene's directional light(s) in the fog color depending on the view angle. This can be used to give the impression that the sun is "piercing" through the fog.

### `glow_blend_mode` (`int`)

The glow blending mode.
			**Note:** The Compatibility renderer always uses `GLOW_BLEND_MODE_SCREEN` and `glow_blend_mode` will have no effect.

### `glow_bloom` (`float`)

The bloom's intensity. If set to a value higher than `0`, this will make glow visible in areas darker than the `glow_hdr_threshold`.

### `glow_enabled` (`bool`)

If `true`, the glow effect is enabled. This simulates real world atmosphere and eye/camera behavior by causing bright pixels to bleed onto surrounding pixels.
			**Note:** When using the Mobile rendering method, glow looks different due to the lower dynamic range available in the Mobile rendering method.
			**Note:** When using the Compatibility rendering method, glow uses a different implementation with some properties being unavailable and hidden from the inspector: `glow_levels/*`, `glow_normalized`, `glow_strength`, `glow_blend_mode`, `glow_mix`, `glow_map`, and `glow_map_strength`. This implementation is optimized to run on low-end devices and is less flexible as a result.

### `glow_hdr_luminance_cap` (`float`)

The higher threshold of the HDR glow. Areas brighter than this threshold will be clamped for the purposes of the glow effect.

### `glow_hdr_scale` (`float`)

Smooths the transition between values that are below and above `glow_hdr_threshold` by reducing the amount of glow generated by values that are close to `glow_hdr_threshold`. Values above `glow_hdr_threshold + glow_hdr_scale` will not have glow reduced in this way.

### `glow_hdr_threshold` (`float`)

The lower threshold of the HDR glow. When using the Mobile rendering method (which only supports a lower dynamic range up to `2.0`), this may need to be below `1.0` for glow to be visible. A value of `0.9` works well in this case. This value also needs to be decreased below `1.0` when using glow in 2D, as 2D rendering is performed in SDR.

### `glow_intensity` (`float`)

The overall brightness multiplier that is applied to the glow effect just before it is blended with the scene. When using the Mobile rendering method (which only supports a lower dynamic range up to `2.0`), this should be increased to `1.5` to compensate.

### `glow_levels/1` (`float`)

The intensity of the 1st level of glow. This is the most "local" level (least blurry).
			**Note:** `glow_levels/1` has no effect when using the Compatibility rendering method, due to this rendering method using a simpler glow implementation optimized for low-end devices.

### `glow_levels/2` (`float`)

The intensity of the 2nd level of glow.
			**Note:** `glow_levels/2` has no effect when using the Compatibility rendering method, due to this rendering method using a simpler glow implementation optimized for low-end devices.

### `glow_levels/3` (`float`)

The intensity of the 3rd level of glow.
			**Note:** `glow_levels/3` has no effect when using the Compatibility rendering method, due to this rendering method using a simpler glow implementation optimized for low-end devices.

### `glow_levels/4` (`float`)

The intensity of the 4th level of glow.
			**Note:** `glow_levels/4` has no effect when using the Compatibility rendering method, due to this rendering method using a simpler glow implementation optimized for low-end devices.

### `glow_levels/5` (`float`)

The intensity of the 5th level of glow.
			**Note:** `glow_levels/5` has no effect when using the Compatibility rendering method, due to this rendering method using a simpler glow implementation optimized for low-end devices.

### `glow_levels/6` (`float`)

The intensity of the 6th level of glow.
			**Note:** `glow_levels/6` has no effect when using the Compatibility rendering method, due to this rendering method using a simpler glow implementation optimized for low-end devices.

### `glow_levels/7` (`float`)

The intensity of the 7th level of glow. This is the most "global" level (blurriest).
			**Note:** `glow_levels/7` has no effect when using the Compatibility rendering method, due to this rendering method using a simpler glow implementation optimized for low-end devices.

### `glow_map` (`Texture`)

The texture that should be used as a glow map to *multiply* the resulting glow color according to `glow_map_strength`. This can be used to create a "lens dirt" effect. The texture's RGB color channels are used for modulation, but the alpha channel is ignored.
			**Note:** The texture will be stretched to fit the screen. Therefore, it's recommended to use a texture with an aspect ratio that matches your project's base aspect ratio (typically 16:9).
			**Note:** `glow_map` has no effect when using the Compatibility rendering method, due to this rendering method using a simpler glow implementation optimized for low-end devices.

### `glow_map_strength` (`float`)

How strong of an influence the `glow_map` should have on the overall glow effect. A strength of `0.0` means the glow map has no influence, while a strength of `1.0` means the glow map has full influence.
			**Note:** If the glow map has black areas, a value of `1.0` can also turn off the glow effect entirely in specific areas of the screen.
			**Note:** `glow_map_strength` has no effect when using the Compatibility rendering method, due to this rendering method using a simpler glow implementation optimized for low-end devices.

### `glow_mix` (`float`)

When using the `GLOW_BLEND_MODE_MIX` `glow_blend_mode`, this controls how much the source image is blended with the glow layer. A value of `0.0` makes the glow rendering invisible, while a value of `1.0` is equivalent to `GLOW_BLEND_MODE_REPLACE`.
			**Note:** `glow_mix` has no effect when using the Compatibility rendering method, due to this rendering method using a simpler glow implementation optimized for low-end devices.

### `glow_normalized` (`bool`)

If `true`, glow levels will be normalized so that summed together their intensities equal `1.0`.
			**Note:** `glow_normalized` has no effect when using the Compatibility rendering method, due to this rendering method using a simpler glow implementation optimized for low-end devices.

### `glow_strength` (`float`)

The strength that is used when blurring across the screen to generate the glow effect. This affects the distance and intensity of the blur. When using the Mobile rendering method, this should be increased to compensate for the lower dynamic range.
			**Note:** `glow_strength` has no effect when using the Compatibility rendering method, due to this rendering method using a simpler glow implementation optimized for low-end devices.

### `reflected_light_source` (`int`)

The reflected (specular) light source.

### `sdfgi_bounce_feedback` (`float`)

The energy multiplier applied to light every time it bounces from a surface when using SDFGI. Values greater than `0.0` will simulate multiple bounces, resulting in a more realistic appearance. Increasing `sdfgi_bounce_feedback` generally has no performance impact. See also `sdfgi_energy`.
			**Note:** Values greater than `0.5` can cause infinite feedback loops and should be avoided in scenes with bright materials.
			**Note:** If `sdfgi_bounce_feedback` is `0.0`, indirect lighting will not be represented in reflections as light will only bounce one time.

### `sdfgi_cascade0_distance` (`float`)

**Note:** This property is linked to `sdfgi_min_cell_size` and `sdfgi_max_distance`. Changing its value will automatically change those properties as well.

### `sdfgi_cascades` (`int`)

The number of cascades to use for SDFGI (between 1 and 8). A higher number of cascades allows displaying SDFGI further away while preserving detail up close, at the cost of performance. When using SDFGI on small-scale levels, `sdfgi_cascades` can often be decreased between `1` and `4` to improve performance.

### `sdfgi_enabled` (`bool`)

If `true`, enables signed distance field global illumination for meshes that have their `GeometryInstance3D.gi_mode` set to `GeometryInstance3D.GI_MODE_STATIC`. SDFGI is a real-time global illumination technique that works well with procedurally generated and user-built levels, including in situations where geometry is created during gameplay. The signed distance field is automatically generated around the camera as it moves. Dynamic lights are supported, but dynamic occluders and emissive surfaces are not.
			**Note:** SDFGI is only supported in the Forward+ rendering method, not Mobile or Compatibility.
			**Performance:** SDFGI is relatively demanding on the GPU and is not suited to low-end hardware such as integrated graphics (consider [LightmapGI](class_lightmapgi.md) instead). To improve SDFGI performance, enable `ProjectSettings.rendering/global_illumination/gi/use_half_resolution` in the Project Settings.
			**Note:** Meshes should have sufficiently thick walls to avoid light leaks (avoid one-sided walls). For interior levels, enclose your level geometry in a sufficiently large box and bridge the loops to close the mesh.

### `sdfgi_energy` (`float`)

The energy multiplier to use for SDFGI. Higher values will result in brighter indirect lighting and reflections. See also `sdfgi_bounce_feedback`.

### `sdfgi_max_distance` (`float`)

The maximum distance at which SDFGI is visible. Beyond this distance, environment lighting or other sources of GI such as [ReflectionProbe](class_reflectionprobe.md) will be used as a fallback.
			**Note:** This property is linked to `sdfgi_min_cell_size` and `sdfgi_cascade0_distance`. Changing its value will automatically change those properties as well.

### `sdfgi_min_cell_size` (`float`)

The cell size to use for the closest SDFGI cascade (in 3D units). Lower values allow SDFGI to be more precise up close, at the cost of making SDFGI updates more demanding. This can cause stuttering when the camera moves fast. Higher values allow SDFGI to cover more ground, while also reducing the performance impact of SDFGI updates.
			**Note:** This property is linked to `sdfgi_max_distance` and `sdfgi_cascade0_distance`. Changing its value will automatically change those properties as well.

### `sdfgi_normal_bias` (`float`)

The normal bias to use for SDFGI probes. Increasing this value can reduce visible streaking artifacts on sloped surfaces, at the cost of increased light leaking.

### `sdfgi_probe_bias` (`float`)

The constant bias to use for SDFGI probes. Increasing this value can reduce visible streaking artifacts on sloped surfaces, at the cost of increased light leaking.

### `sdfgi_read_sky_light` (`bool`)

If `true`, SDFGI takes the environment lighting into account. This should be set to `false` for interior scenes.

### `sdfgi_use_occlusion` (`bool`)

If `true`, SDFGI uses an occlusion detection approach to reduce light leaking. Occlusion may however introduce dark blotches in certain spots, which may be undesired in mostly outdoor scenes. `sdfgi_use_occlusion` has a performance impact and should only be enabled when needed.

### `sdfgi_y_scale` (`int`)

The Y scale to use for SDFGI cells. Lower values will result in SDFGI cells being packed together more closely on the Y axis. This is used to balance between quality and covering a lot of vertical ground. `sdfgi_y_scale` should be set depending on how vertical your scene is (and how fast your camera may move on the Y axis).

### `sky` (`Sky`)

The [Sky](class_sky.md) resource used for this [Environment](class_environment.md).

### `sky_custom_fov` (`float`)

If set to a value greater than `0.0`, overrides the field of view to use for sky rendering. If set to `0.0`, the same FOV as the current [Camera3D](class_camera3d.md) is used for sky rendering.

### `sky_rotation` (`Vector3`)

The rotation to use for sky rendering.

### `ssao_ao_channel_affect` (`float`)

The screen-space ambient occlusion intensity on materials that have an AO texture defined. Values higher than `0` will make the SSAO effect visible in areas darkened by AO textures.

### `ssao_detail` (`float`)

Sets the strength of the additional level of detail for the screen-space ambient occlusion effect. A high value makes the detail pass more prominent, but it may contribute to aliasing in your final image.

### `ssao_enabled` (`bool`)

If `true`, the screen-space ambient occlusion effect is enabled. This darkens objects' corners and cavities to simulate ambient light not reaching the entire object as in real life. This works well for small, dynamic objects, but baked lighting or ambient occlusion textures will do a better job at displaying ambient occlusion on large static objects. Bolu uses a form of SSAO called Adaptive Screen Space Ambient Occlusion which is itself a form of Horizon Based Ambient Occlusion.
			**Note:** SSAO is only supported in the Forward+ and Compatibility rendering methods, not Mobile.

### `ssao_horizon` (`float`)

The threshold for considering whether a given point on a surface is occluded or not represented as an angle from the horizon mapped into the `0.0-1.0` range. A value of `1.0` results in no occlusion.

### `ssao_intensity` (`float`)

The primary screen-space ambient occlusion intensity. Acts as a multiplier for the screen-space ambient occlusion effect. A higher value results in darker occlusion.

### `ssao_light_affect` (`float`)

The screen-space ambient occlusion intensity in direct light. In real life, ambient occlusion only applies to indirect light, which means its effects can't be seen in direct light. Values higher than `0` will make the SSAO effect visible in direct light.

### `ssao_power` (`float`)

The distribution of occlusion. A higher value results in darker occlusion, similar to `ssao_intensity`, but with a sharper falloff.

### `ssao_radius` (`float`)

The distance at which objects can occlude each other when calculating screen-space ambient occlusion. Higher values will result in occlusion over a greater distance at the cost of performance and quality.

### `ssao_sharpness` (`float`)

The amount that the screen-space ambient occlusion effect is allowed to blur over the edges of objects. Setting too high will result in aliasing around the edges of objects. Setting too low will make object edges appear blurry.

### `ssil_enabled` (`bool`)

If `true`, the screen-space indirect lighting effect is enabled. Screen space indirect lighting is a form of indirect lighting that allows diffuse light to bounce between nearby objects. Screen-space indirect lighting works very similarly to screen-space ambient occlusion, in that it only affects a limited range. It is intended to be used along with a form of proper global illumination like SDFGI or [VoxelGI](class_voxelgi.md). Screen-space indirect lighting is not affected by individual light's `Light3D.light_indirect_energy`.
			**Note:** SSIL is only supported in the Forward+ rendering method, not Mobile or Compatibility.

### `ssil_intensity` (`float`)

The brightness multiplier for the screen-space indirect lighting effect. A higher value will result in brighter light.

### `ssil_normal_rejection` (`float`)

Amount of normal rejection used when calculating screen-space indirect lighting. Normal rejection uses the normal of a given sample point to reject samples that are facing away from the current pixel. Normal rejection is necessary to avoid light leaking when only one side of an object is illuminated. However, normal rejection can be disabled if light leaking is desirable, such as when the scene mostly contains emissive objects that emit light from faces that cannot be seen from the camera.

### `ssil_radius` (`float`)

The distance that bounced lighting can travel when using the screen space indirect lighting effect. A larger value will result in light bouncing further in a scene, but may result in under-sampling artifacts which look like long spikes surrounding light sources.

### `ssil_sharpness` (`float`)

The amount that the screen-space indirect lighting effect is allowed to blur over the edges of objects. Setting too high will result in aliasing around the edges of objects. Setting too low will make object edges appear blurry.

### `ssr_depth_tolerance` (`float`)

The depth tolerance for screen-space reflections.

### `ssr_enabled` (`bool`)

If `true`, screen-space reflections are enabled. Screen-space reflections are more accurate than reflections from [VoxelGI](class_voxelgi.md)s or [ReflectionProbe](class_reflectionprobe.md)s, but are slower and can't reflect surfaces occluded by others.
			**Note:** SSR is only supported in the Forward+ rendering method, not Mobile or Compatibility.
			**Note:** SSR is not supported on viewports that have a transparent background (where `Viewport.transparent_bg` is `true`).

### `ssr_fade_in` (`float`)

The fade-in distance for screen-space reflections. Affects the area from the reflected material to the screen-space reflection. Only positive values are valid (negative values will be clamped to `0.0`).

### `ssr_fade_out` (`float`)

The fade-out distance for screen-space reflections. Affects the area from the screen-space reflection to the "global" reflection. Only positive values are valid (negative values will be clamped to `0.0`).

### `ssr_max_steps` (`int`)

The maximum number of steps for screen-space reflections. Higher values are slower.

### `tonemap_agx_contrast` (`float`)

Increasing `tonemap_agx_contrast` will make dark values darker and bright values brighter. Produces a higher quality result than `adjustment_contrast` without any additional performance cost, but is only available when using the `TONE_MAPPER_AGX` tonemapper.

### `tonemap_agx_white` (`float`)

The white reference value for tonemapping, which indicates where bright white is located in the scale of values provided to the tonemapper. For photorealistic lighting, it is recommended to set `tonemap_agx_white` to at least `6.0`. Higher values result in less blown out highlights, but may make the scene appear lower contrast. `tonemap_agx_white` is the same as `tonemap_white`, but is only effective with the `TONE_MAPPER_AGX` tonemapper. See also `tonemap_exposure`.
			**Note:** When using the Mobile renderer with `Viewport.use_hdr_2d` disabled, `tonemap_agx_white` is ignored and a white value of `2.0` will always be used instead. Otherwise, `tonemap_agx_white` will be dynamically adjusted at runtime by multiplying it by the parent window's `Window.get_output_max_linear_value` when using `Viewport.use_hdr_2d` to ensure good behavior with both SDR and HDR output.

### `tonemap_exposure` (`float`)

Adjusts the brightness of values before they are provided to the tonemapper. Higher `tonemap_exposure` values result in a brighter image. See also `tonemap_white`.
			**Note:** Values provided to the tonemapper will also be multiplied by `2.0` and `1.8` for `TONE_MAPPER_FILMIC` and `TONE_MAPPER_ACES` respectively to produce a similar apparent brightness as `TONE_MAPPER_LINEAR`.

### `tonemap_mode` (`int`)

The tonemapping mode to use. Tonemapping is the process that "converts" HDR values to be suitable for rendering on an LDR display. (Bolu doesn't support rendering on HDR displays yet.)

### `tonemap_white` (`float`)

The white reference value for tonemapping, which indicates where bright white is located in the scale of values provided to the tonemapper. For photorealistic lighting, it is recommended to set `tonemap_white` to at least `6.0`. Higher values result in less blown out highlights, but may make the scene appear lower contrast. `tonemap_agx_white` will be used instead when using the `TONE_MAPPER_AGX` tonemapper. See also `tonemap_exposure`.
			**Note:** `tonemap_white` must be set to `2.0` or lower on the Mobile renderer to produce bright images.
			**Note:** `tonemap_white` is ignored when using `TONE_MAPPER_LINEAR` and will be dynamically adjusted at runtime to never be less than the parent window's `Window.get_output_max_linear_value` when using `TONE_MAPPER_REINHARDT` with `Viewport.use_hdr_2d`.

### `volumetric_fog_albedo` (`Color`)

The [Color](class_color.md) of the volumetric fog when interacting with lights. Mist and fog have an albedo close to `Color(1, 1, 1, 1)` while smoke has a darker albedo.

### `volumetric_fog_ambient_inject` (`float`)

Scales the strength of ambient light used in the volumetric fog. A value of `0.0` means that ambient light will not impact the volumetric fog. `volumetric_fog_ambient_inject` has a small performance cost when set above `0.0`.
			**Note:** This has no visible effect if `volumetric_fog_density` is `0.0` or if `volumetric_fog_albedo` is a fully black color.

### `volumetric_fog_anisotropy` (`float`)

The direction of scattered light as it goes through the volumetric fog. A value close to `1.0` means almost all light is scattered forward. A value close to `0.0` means light is scattered equally in all directions. A value close to `-1.0` means light is scattered mostly backward. Fog and mist scatter light slightly forward, while smoke scatters light equally in all directions.

### `volumetric_fog_density` (`float`)

The base *exponential* density of the volumetric fog. Set this to the lowest density you want to have globally. [FogVolume](class_fogvolume.md)s can be used to add to or subtract from this density in specific areas. Fog rendering is exponential as in real life.
			A value of `0.0` disables global volumetric fog while allowing [FogVolume](class_fogvolume.md)s to display volumetric fog in specific areas.
			To make volumetric fog work as a volumetric *lighting* solution, set `volumetric_fog_density` to the lowest non-zero value (`0.0001`) then increase lights' `Light3D.light_volumetric_fog_energy` to values between `10000` and `100000` to compensate for the very low density.

### `volumetric_fog_detail_spread` (`float`)

The distribution of size down the length of the froxel buffer. A higher value compresses the froxels closer to the camera and places more detail closer to the camera.

### `volumetric_fog_emission` (`Color`)

The emitted light from the volumetric fog. Even with emission, volumetric fog will not cast light onto other surfaces. Emission is useful to establish an ambient color. As the volumetric fog effect uses single-scattering only, fog tends to need a little bit of emission to soften the harsh shadows.

### `volumetric_fog_emission_energy` (`float`)

The brightness of the emitted light from the volumetric fog.

### `volumetric_fog_enabled` (`bool`)

Enables the volumetric fog effect. Volumetric fog uses a screen-aligned froxel buffer to calculate accurate volumetric scattering in the short to medium range. Volumetric fog interacts with [FogVolume](class_fogvolume.md)s and lights to calculate localized and global fog. Volumetric fog uses a PBR single-scattering model based on extinction, scattering, and emission which it exposes to users as density, albedo, and emission.
			**Note:** Volumetric fog is only supported in the Forward+ rendering method, not Mobile or Compatibility.

### `volumetric_fog_gi_inject` (`float`)

Scales the strength of Global Illumination used in the volumetric fog's albedo color. A value of `0.0` means that Global Illumination will not impact the volumetric fog. `volumetric_fog_gi_inject` has a small performance cost when set above `0.0`.
			**Note:** This has no visible effect if `volumetric_fog_density` is `0.0` or if `volumetric_fog_albedo` is a fully black color.
			**Note:** Only [VoxelGI](class_voxelgi.md) and SDFGI (`Environment.sdfgi_enabled`) are taken into account when using `volumetric_fog_gi_inject`. Global illumination from [LightmapGI](class_lightmapgi.md), [ReflectionProbe](class_reflectionprobe.md) and SSIL (see `ssil_enabled`) will be ignored by volumetric fog.

### `volumetric_fog_length` (`float`)

The distance over which the volumetric fog is computed. Increase to compute fog over a greater range, decrease to add more detail when a long range is not needed. For best quality fog, keep this as low as possible. See also `ProjectSettings.rendering/environment/volumetric_fog/volume_depth`.

### `volumetric_fog_sky_affect` (`float`)

The factor to use when affecting the sky with volumetric fog. `1.0` means that volumetric fog can fully obscure the sky. Lower values reduce the impact of volumetric fog on sky rendering, with `0.0` not affecting sky rendering at all.
			**Note:** `volumetric_fog_sky_affect` also affects [FogVolume](class_fogvolume.md)s, even if `volumetric_fog_density` is `0.0`. If you notice [FogVolume](class_fogvolume.md)s are disappearing when looking towards the sky, set `volumetric_fog_sky_affect` to `1.0`.

### `volumetric_fog_temporal_reprojection_amount` (`float`)

The amount by which to blend the last frame with the current frame. A higher number results in smoother volumetric fog, but makes "ghosting" much worse. A lower value reduces ghosting but can result in the per-frame temporal jitter becoming visible.

### `volumetric_fog_temporal_reprojection_enabled` (`bool`)

Enables temporal reprojection in the volumetric fog. Temporal reprojection blends the current frame's volumetric fog with the last frame's volumetric fog to smooth out jagged edges. The performance cost is minimal; however, it leads to moving [FogVolume](class_fogvolume.md)s and [Light3D](class_light3d.md)s "ghosting" and leaving a trail behind them. When temporal reprojection is enabled, try to avoid moving [FogVolume](class_fogvolume.md)s or [Light3D](class_light3d.md)s too fast. Short-lived dynamic lighting effects should have `Light3D.light_volumetric_fog_energy` set to `0.0` to avoid ghosting.

## Method Descriptions

### `get_glow_level(idx: int) const`

Returns the intensity of the glow level `idx`.

### `set_glow_level(idx: int, intensity: float)`

Sets the intensity of the glow level `idx`. A value above `0.0` enables the level. Each level relies on the previous level. This means that enabling higher glow levels will slow down the glow effect rendering, even if previous levels aren't enabled.

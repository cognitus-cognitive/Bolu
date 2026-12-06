# LightmapGI

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualInstance3D](class_visualinstance3d.md)

**Computes and stores baked lightmaps for fast global illumination.**

## Description

The [LightmapGI](class_lightmapgi.md) node is used to compute and store baked lightmaps. Lightmaps are used to provide high-quality indirect lighting with very little light leaking. [LightmapGI](class_lightmapgi.md) can also provide rough reflections using spherical harmonics if `directional` is enabled. Dynamic objects can receive indirect lighting thanks to *light probes*, which can be automatically placed by setting `generate_probes_subdiv` to a value other than `GENERATE_PROBES_DISABLED`. Additional lightmap probes can also be added by creating [LightmapProbe](class_lightmapprobe.md) nodes. The downside is that lightmaps are fully static and cannot be baked in an exported project. Baking a [LightmapGI](class_lightmapgi.md) node is also slower compared to [VoxelGI](class_voxelgi.md).
		**Procedural generation:** Lightmap baking functionality is only available in the editor. This means [LightmapGI](class_lightmapgi.md) is not suited to procedurally generated or user-built levels. For procedurally generated or user-built levels, use [VoxelGI](class_voxelgi.md) or SDFGI instead (see `Environment.sdfgi_enabled`).
		**Performance:** [LightmapGI](class_lightmapgi.md) provides the best possible run-time performance for global illumination. It is suitable for low-end hardware including integrated graphics and mobile devices.
		**Note:** Due to how lightmaps work, most properties only have a visible effect once lightmaps are baked again.
		**Note:** Lightmap baking on [CSGShape3D](class_csgshape3d.md)s and [PrimitiveMesh](class_primitivemesh.md)es is not supported, as these cannot store UV2 data required for baking.
		**Note:** If no custom lightmappers are installed, [LightmapGI](class_lightmapgi.md) can only be baked from devices that support the Forward+ or Mobile renderers.
		**Note:** The [LightmapGI](class_lightmapgi.md) node only bakes light data for child nodes of its parent. Nodes further up the hierarchy of the scene will not be baked.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `bias` | `0.0005` |
| [float](class_float.md) | `bounce_indirect_energy` | `1.0` |
| [int](class_int.md) | `bounces` | `3` |
| [CameraAttributes](class_cameraattributes.md) | `camera_attributes` | `—` |
| [int](class_int.md) | `denoiser_range` | `10` |
| [float](class_float.md) | `denoiser_strength` | `0.1` |
| [bool](class_bool.md) | `directional` | `false` |
| [Color](class_color.md) | `environment_custom_color` | `Color(1, 1, 1, 1)` |
| [float](class_float.md) | `environment_custom_energy` | `1.0` |
| [Sky](class_sky.md) | `environment_custom_sky` | `—` |
| [int](class_int.md) | `environment_mode` | `1` |
| [int](class_int.md) | `generate_probes_subdiv` | `2` |
| [bool](class_bool.md) | `interior` | `false` |
| [LightmapGIData](class_lightmapgidata.md) | `light_data` | `—` |
| [int](class_int.md) | `max_texture_size` | `16384` |
| [int](class_int.md) | `quality` | `1` |
| [int](class_int.md) | `shadowmask_mode` | `0` |
| [bool](class_bool.md) | `supersampling` | `false` |
| [float](class_float.md) | `supersampling_factor` | `2.0` |
| [float](class_float.md) | `texel_scale` | `1.0` |
| [bool](class_bool.md) | `use_denoiser` | `true` |
| [bool](class_bool.md) | `use_texture_for_bounces` | `true` |

## Enumerations & Constants

- [BakeQuality] `BAKE_QUALITY_LOW = 0` — Low bake quality (fastest bake times). The quality of this preset can be adjusted by changing `ProjectSettings.rendering/lightmapping/bake_quality/low_quality_ray_count` and `ProjectSettings.rendering/lightmapping/bake_quality/low_quality_probe_ray_count`.
- [BakeQuality] `BAKE_QUALITY_MEDIUM = 1` — Medium bake quality (fast bake times). The quality of this preset can be adjusted by changing `ProjectSettings.rendering/lightmapping/bake_quality/medium_quality_ray_count` and `ProjectSettings.rendering/lightmapping/bake_quality/medium_quality_probe_ray_count`.
- [BakeQuality] `BAKE_QUALITY_HIGH = 2` — High bake quality (slow bake times). The quality of this preset can be adjusted by changing `ProjectSettings.rendering/lightmapping/bake_quality/high_quality_ray_count` and `ProjectSettings.rendering/lightmapping/bake_quality/high_quality_probe_ray_count`.
- [BakeQuality] `BAKE_QUALITY_ULTRA = 3` — Highest bake quality (slowest bake times). The quality of this preset can be adjusted by changing `ProjectSettings.rendering/lightmapping/bake_quality/ultra_quality_ray_count` and `ProjectSettings.rendering/lightmapping/bake_quality/ultra_quality_probe_ray_count`.
- [GenerateProbes] `GENERATE_PROBES_DISABLED = 0` — Don't generate lightmap probes for lighting dynamic objects.
- [GenerateProbes] `GENERATE_PROBES_SUBDIV_4 = 1` — Lowest level of subdivision (fastest bake times, smallest file sizes).
- [GenerateProbes] `GENERATE_PROBES_SUBDIV_8 = 2` — Low level of subdivision (fast bake times, small file sizes).
- [GenerateProbes] `GENERATE_PROBES_SUBDIV_16 = 3` — High level of subdivision (slow bake times, large file sizes).
- [GenerateProbes] `GENERATE_PROBES_SUBDIV_32 = 4` — Highest level of subdivision (slowest bake times, largest file sizes).
- [BakeError] `BAKE_ERROR_OK = 0` — Lightmap baking was successful.
- [BakeError] `BAKE_ERROR_NO_SCENE_ROOT = 1` — Lightmap baking failed because the root node for the edited scene could not be accessed.
- [BakeError] `BAKE_ERROR_FOREIGN_DATA = 2` — Lightmap baking failed as the lightmap data resource is embedded in a foreign resource.
- [BakeError] `BAKE_ERROR_NO_LIGHTMAPPER = 3` — Lightmap baking failed as there is no lightmapper available in this Bolu build.
- [BakeError] `BAKE_ERROR_NO_SAVE_PATH = 4` — Lightmap baking failed as the [LightmapGIData](class_lightmapgidata.md) save path isn't configured in the resource.
- [BakeError] `BAKE_ERROR_NO_MESHES = 5` — Lightmap baking failed as there are no meshes whose `GeometryInstance3D.gi_mode` is `GeometryInstance3D.GI_MODE_STATIC` and with valid UV2 mapping in the current scene. You may need to select 3D scenes in the Import dock and change their global illumination mode accordingly.
- [BakeError] `BAKE_ERROR_MESHES_INVALID = 6` — Lightmap baking failed as the lightmapper failed to analyze some of the meshes marked as static for baking.
- [BakeError] `BAKE_ERROR_CANT_CREATE_IMAGE = 7` — Lightmap baking failed as the resulting image couldn't be saved or imported by Bolu after it was saved.
- [BakeError] `BAKE_ERROR_USER_ABORTED = 8` — The user aborted the lightmap baking operation (typically by clicking the **Cancel** button in the progress dialog).
- [BakeError] `BAKE_ERROR_TEXTURE_SIZE_TOO_SMALL = 9` — Lightmap baking failed as the maximum texture size is too small to fit some of the meshes marked for baking.
- [BakeError] `BAKE_ERROR_LIGHTMAP_TOO_SMALL = 10` — Lightmap baking failed as the lightmap is too small.
- [BakeError] `BAKE_ERROR_ATLAS_TOO_SMALL = 11` — Lightmap baking failed as the lightmap was unable to fit into an atlas.
- [EnvironmentMode] `ENVIRONMENT_MODE_DISABLED = 0` — Ignore environment lighting when baking lightmaps.
- [EnvironmentMode] `ENVIRONMENT_MODE_SCENE = 1` — Use the scene's environment lighting when baking lightmaps.
			**Note:** If baking lightmaps in a scene with no [WorldEnvironment](class_worldenvironment.md) node, this will act like `ENVIRONMENT_MODE_DISABLED`. The editor's preview sky and sun is *not* taken into account by [LightmapGI](class_lightmapgi.md) when baking lightmaps.
- [EnvironmentMode] `ENVIRONMENT_MODE_CUSTOM_SKY = 2` — Use `environment_custom_sky` as a source of environment lighting when baking lightmaps.
- [EnvironmentMode] `ENVIRONMENT_MODE_CUSTOM_COLOR = 3` — Use `environment_custom_color` multiplied by `environment_custom_energy` as a constant source of environment lighting when baking lightmaps.

## Property Descriptions

### `bias` (`float`)

The bias to use when computing shadows. Increasing `bias` can fix shadow acne on the resulting baked lightmap, but can introduce peter-panning (shadows not connecting to their casters). Real-time [Light3D](class_light3d.md) shadows are not affected by this `bias` property.

### `bounce_indirect_energy` (`float`)

The energy multiplier for each bounce. Higher values will make indirect lighting brighter. A value of `1.0` represents physically accurate behavior, but higher values can be used to make indirect lighting propagate more visibly when using a low number of bounces. This can be used to speed up bake times by lowering the number of `bounces` then increasing `bounce_indirect_energy`.
			**Note:** `bounce_indirect_energy` only has an effect if `bounces` is set to a value greater than or equal to `1`.

### `bounces` (`int`)

Number of light bounces that are taken into account during baking. Higher values result in brighter, more realistic lighting, at the cost of longer bake times. If set to `0`, only environment lighting, direct light and emissive lighting is baked.

### `camera_attributes` (`CameraAttributes`)

The [CameraAttributes](class_cameraattributes.md) resource that specifies exposure levels to bake at. Auto-exposure and non exposure properties will be ignored. Exposure settings should be used to reduce the dynamic range present when baking. If exposure is too high, the [LightmapGI](class_lightmapgi.md) will have banding artifacts or may have over-exposure artifacts.

### `denoiser_range` (`int`)

The distance in pixels from which the denoiser samples. Lower values preserve more details, but may give blotchy results if the lightmap quality is not high enough. Only effective if `use_denoiser` is `true` and `ProjectSettings.rendering/lightmapping/denoising/denoiser` is set to JNLM.

### `denoiser_strength` (`float`)

The strength of denoising step applied to the generated lightmaps. Only effective if `use_denoiser` is `true` and `ProjectSettings.rendering/lightmapping/denoising/denoiser` is set to JNLM.

### `directional` (`bool`)

If `true`, bakes lightmaps to contain directional information as spherical harmonics. This results in more realistic lighting appearance, especially with normal mapped materials and for lights that have their direct light baked (`Light3D.light_bake_mode` set to `Light3D.BAKE_STATIC` and with `Light3D.editor_only` set to `false`). The directional information is also used to provide rough reflections for static and dynamic objects. This has a small run-time performance cost as the shader has to perform more work to interpret the direction information from the lightmap. Directional lightmaps also take longer to bake and result in larger file sizes.
			**Note:** The property's name has no relationship with [DirectionalLight3D](class_directionallight3d.md). `directional` works with all light types.

### `environment_custom_color` (`Color`)

The color to use for environment lighting. Only effective if `environment_mode` is `ENVIRONMENT_MODE_CUSTOM_COLOR`.

### `environment_custom_energy` (`float`)

The color multiplier to use for environment lighting. Only effective if `environment_mode` is `ENVIRONMENT_MODE_CUSTOM_COLOR`.

### `environment_custom_sky` (`Sky`)

The sky to use as a source of environment lighting. Only effective if `environment_mode` is `ENVIRONMENT_MODE_CUSTOM_SKY`.

### `environment_mode` (`int`)

The environment mode to use when baking lightmaps.

### `generate_probes_subdiv` (`int`)

The level of subdivision to use when automatically generating [LightmapProbe](class_lightmapprobe.md)s for dynamic object lighting. Higher values result in more accurate indirect lighting on dynamic objects, at the cost of longer bake times and larger file sizes.
			**Note:** Automatically generated [LightmapProbe](class_lightmapprobe.md)s are not visible as nodes in the Scene tree dock, and cannot be modified this way after they are generated.
			**Note:** Regardless of `generate_probes_subdiv`, direct lighting on dynamic objects is always applied using [Light3D](class_light3d.md) nodes in real-time.

### `interior` (`bool`)

If `true`, ignore environment lighting when baking lightmaps.

### `light_data` (`LightmapGIData`)

The [LightmapGIData](class_lightmapgidata.md) associated to this [LightmapGI](class_lightmapgi.md) node. This resource is automatically created after baking, and is not meant to be created manually.

### `max_texture_size` (`int`)

The maximum texture size for the generated texture atlas. Higher values will result in fewer slices being generated, but may not work on all hardware as a result of hardware limitations on texture sizes. Leave `max_texture_size` at its default value of `16384` if unsure.

### `quality` (`int`)

The quality preset to use when baking lightmaps. This affects bake times, but output file sizes remain mostly identical across quality levels.
			To further speed up bake times, decrease `bounces`, disable `use_denoiser` and/or decrease `texel_scale`.
			To further increase quality, enable `supersampling` and/or increase `texel_scale`.

### `shadowmask_mode` (`int`)

The shadowmasking policy to use for directional shadows on static objects that are baked with this [LightmapGI](class_lightmapgi.md) instance.
			Shadowmasking allows [DirectionalLight3D](class_directionallight3d.md) nodes to cast shadows even outside the range defined by their `DirectionalLight3D.directional_shadow_max_distance` property. This is done by baking a texture that contains a shadowmap for the directional light, then using this texture according to the current shadowmask mode.
			**Note:** The shadowmask texture is only created if `shadowmask_mode` is not `LightmapGIData.SHADOWMASK_MODE_NONE`. To see a difference, you need to bake lightmaps again after switching from `LightmapGIData.SHADOWMASK_MODE_NONE` to any other mode.

### `supersampling` (`bool`)

If `true`, lightmaps are baked with the texel scale multiplied with `supersampling_factor` and downsampled before saving the lightmap (so the effective texel density is identical to having supersampling disabled).
			Supersampling provides increased lightmap quality with less noise, smoother shadows and better shadowing of small-scale features in objects. However, it may result in significantly increased bake times and memory usage while baking lightmaps. Padding is automatically adjusted to avoid increasing light leaking.

### `supersampling_factor` (`float`)

The factor by which the texel density is multiplied for supersampling. For best results, use an integer value. While fractional values are allowed, they can result in increased light leaking and a blurry lightmap.
			Higher values may result in better quality, but also increase bake times and memory usage while baking.
			See `supersampling` for more information.

### `texel_scale` (`float`)

Scales the lightmap texel density of all meshes for the current bake. This is a multiplier that builds upon the existing lightmap texel size defined in each imported 3D scene, along with the per-mesh density multiplier (which is designed to be used when the same mesh is used at different scales). Lower values will result in faster bake times.
			For example, doubling `texel_scale` doubles the lightmap texture resolution for all objects *on each axis*, so it will *quadruple* the texel count.

### `use_denoiser` (`bool`)

If `true`, uses a GPU-based denoising algorithm on the generated lightmap. This eliminates most noise within the generated lightmap at the cost of longer bake times. File sizes are generally not impacted significantly by the use of a denoiser, although lossless compression may do a better job at compressing a denoised image.

### `use_texture_for_bounces` (`bool`)

If `true`, a texture with the lighting information will be generated to speed up the generation of indirect lighting at the cost of some accuracy. The geometry might exhibit extra light leak artifacts when using low resolution lightmaps or UVs that stretch the lightmap significantly across surfaces. Leave `use_texture_for_bounces` at its default value of `true` if unsure.
			**Note:** `use_texture_for_bounces` only has an effect if `bounces` is set to a value greater than or equal to `1`.

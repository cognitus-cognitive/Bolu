# ReflectionProbe

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualInstance3D](class_visualinstance3d.md)

**Captures its surroundings to create fast, accurate reflections from a given point.**

## Description

Captures its surroundings as a cubemap, and stores versions of it with increasing levels of blur to simulate different material roughnesses.
		The [ReflectionProbe](class_reflectionprobe.md) is used to create high-quality reflections at a low performance cost (when `update_mode` is `UPDATE_ONCE`). [ReflectionProbe](class_reflectionprobe.md)s can be blended together and with the rest of the scene smoothly. [ReflectionProbe](class_reflectionprobe.md)s can also be combined with [VoxelGI](class_voxelgi.md), SDFGI (`Environment.sdfgi_enabled`) and screen-space reflections (`Environment.ssr_enabled`) to get more accurate reflections in specific areas. [ReflectionProbe](class_reflectionprobe.md)s render all objects within their `cull_mask`, so updating them can be quite expensive. It is best to update them once with the important static objects and then leave them as-is.
		**Note:** Unlike [VoxelGI](class_voxelgi.md) and SDFGI, [ReflectionProbe](class_reflectionprobe.md)s only source their environment from a [WorldEnvironment](class_worldenvironment.md) node. If you specify an [Environment](class_environment.md) resource within a [Camera3D](class_camera3d.md) node, it will be ignored by the [ReflectionProbe](class_reflectionprobe.md). This can lead to incorrect lighting within the [ReflectionProbe](class_reflectionprobe.md).
		**Note:** When using the Mobile rendering method, only `8` reflection probes can be displayed on each mesh resource, while the Compatibility rendering method only supports up to `2` reflection probes on each mesh. Attempting to display more than `8` reflection probes on a single mesh resource using the Mobile renderer will result in reflection probes flickering in and out as the camera moves, while the Compatibility renderer will not render any additional probes if more than `2` reflection probes are being used.
		**Note:** When using the Mobile rendering method, reflection probes will only correctly affect meshes whose visibility AABB intersects with the reflection probe's AABB. If using a shader to deform the mesh in a way that makes it go outside its AABB, `GeometryInstance3D.extra_cull_margin` must be increased on the mesh. Otherwise, the reflection probe may not be visible on the mesh.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Color](class_color.md) | `ambient_color` | `Color(0, 0, 0, 1)` |
| [float](class_float.md) | `ambient_color_energy` | `1.0` |
| [int](class_int.md) | `ambient_mode` | `1` |
| [float](class_float.md) | `blend_distance` | `1.0` |
| [bool](class_bool.md) | `box_projection` | `false` |
| [int](class_int.md) | `cull_mask` | `1048575` |
| [bool](class_bool.md) | `enable_shadows` | `false` |
| [float](class_float.md) | `intensity` | `1.0` |
| [bool](class_bool.md) | `interior` | `false` |
| [float](class_float.md) | `max_distance` | `0.0` |
| [float](class_float.md) | `mesh_lod_threshold` | `1.0` |
| [Vector3](class_vector3.md) | `origin_offset` | `Vector3(0, 0, 0)` |
| [int](class_int.md) | `reflection_mask` | `1048575` |
| [Vector3](class_vector3.md) | `size` | `Vector3(20, 20, 20)` |
| [int](class_int.md) | `update_mode` | `0` |

## Enumerations & Constants

- [UpdateMode] `UPDATE_ONCE = 0` — Update the probe once on the next frame (recommended for most objects). The corresponding radiance map will be generated over the following six frames. This takes more time to update than `UPDATE_ALWAYS`, but it has a lower performance cost and can result in higher-quality reflections. The ReflectionProbe is updated when its transform changes, but not when nearby geometry changes. You can force a [ReflectionProbe](class_reflectionprobe.md) update by moving the [ReflectionProbe](class_reflectionprobe.md) slightly in any direction.
- [UpdateMode] `UPDATE_ALWAYS = 1` — Update the probe every frame. This provides better results for fast-moving dynamic objects (such as cars). However, it has a significant performance cost. Due to the cost, it's recommended to only use one ReflectionProbe with `UPDATE_ALWAYS` at most per scene. For all other use cases, use `UPDATE_ONCE`.
- [AmbientMode] `AMBIENT_DISABLED = 0` — Do not apply any ambient lighting inside the [ReflectionProbe](class_reflectionprobe.md)'s box defined by its `size`.
- [AmbientMode] `AMBIENT_ENVIRONMENT = 1` — Apply automatically-sourced environment lighting inside the [ReflectionProbe](class_reflectionprobe.md)'s box defined by its `size`.
- [AmbientMode] `AMBIENT_COLOR = 2` — Apply custom ambient lighting inside the [ReflectionProbe](class_reflectionprobe.md)'s box defined by its `size`. See `ambient_color` and `ambient_color_energy`.

## Property Descriptions

### `ambient_color` (`Color`)

The custom ambient color to use within the [ReflectionProbe](class_reflectionprobe.md)'s box defined by its `size`. Only effective if `ambient_mode` is `AMBIENT_COLOR`.

### `ambient_color_energy` (`float`)

The custom ambient color energy to use within the [ReflectionProbe](class_reflectionprobe.md)'s box defined by its `size`. Only effective if `ambient_mode` is `AMBIENT_COLOR`.

### `ambient_mode` (`int`)

The ambient color to use within the [ReflectionProbe](class_reflectionprobe.md)'s box defined by its `size`. The ambient color will smoothly blend with other [ReflectionProbe](class_reflectionprobe.md)s and the rest of the scene (outside the [ReflectionProbe](class_reflectionprobe.md)'s box defined by its `size`).

### `blend_distance` (`float`)

Defines the distance in meters over which a probe blends into the scene.

### `box_projection` (`bool`)

If `true`, enables box projection. This makes reflections look more correct in rectangle-shaped rooms by offsetting the reflection center depending on the camera's location.
			**Note:** To better fit rectangle-shaped rooms that are not aligned to the grid, you can rotate the [ReflectionProbe](class_reflectionprobe.md) node.

### `cull_mask` (`int`)

Sets the cull mask which determines what objects are drawn by this probe. Every [VisualInstance3D](class_visualinstance3d.md) with a layer included in this cull mask will be rendered by the probe. It is best to only include large objects which are likely to take up a lot of space in the reflection in order to save on rendering cost.
			This can also be used to prevent an object from reflecting upon itself (for instance, a [ReflectionProbe](class_reflectionprobe.md) centered on a vehicle).

### `enable_shadows` (`bool`)

If `true`, computes shadows in the reflection probe. This makes the reflection probe slower to render; you may want to disable this if using the `UPDATE_ALWAYS` `update_mode`.

### `intensity` (`float`)

Defines the reflection intensity. Intensity modulates the strength of the reflection.

### `interior` (`bool`)

If `true`, reflections will ignore sky contribution.

### `max_distance` (`float`)

The maximum distance away from the [ReflectionProbe](class_reflectionprobe.md) an object can be before it is culled. Decrease this to improve performance, especially when using the `UPDATE_ALWAYS` `update_mode`.
			**Note:** The maximum reflection distance is always at least equal to the probe's extents. This means that decreasing `max_distance` will not always cull objects from reflections, especially if the reflection probe's box defined by its `size` is already large.

### `mesh_lod_threshold` (`float`)

The automatic LOD bias to use for meshes rendered within the [ReflectionProbe](class_reflectionprobe.md) (this is analog to `Viewport.mesh_lod_threshold`). Higher values will use less detailed versions of meshes that have LOD variations generated. If set to `0.0`, automatic LOD is disabled. Increase `mesh_lod_threshold` to improve performance at the cost of geometry detail, especially when using the `UPDATE_ALWAYS` `update_mode`.
			**Note:** `mesh_lod_threshold` does not affect [GeometryInstance3D](class_geometryinstance3d.md) visibility ranges (also known as "manual" LOD or hierarchical LOD).

### `origin_offset` (`Vector3`)

Sets the origin offset to be used when this [ReflectionProbe](class_reflectionprobe.md) is in `box_projection` mode. This can be set to a non-zero value to ensure a reflection fits a rectangle-shaped room, while reducing the number of objects that "get in the way" of the reflection.

### `reflection_mask` (`int`)

Sets the reflection mask which determines what objects have reflections applied from this probe. Every [VisualInstance3D](class_visualinstance3d.md) with a layer included in this reflection mask will have reflections applied from this probe. See also `cull_mask`, which can be used to exclude objects from appearing in the reflection while still making them affected by the [ReflectionProbe](class_reflectionprobe.md).

### `size` (`Vector3`)

The size of the reflection probe. The larger the size, the more space covered by the probe, which will lower the perceived resolution. It is best to keep the size only as large as you need it.
			**Note:** To better fit areas that are not aligned to the grid, you can rotate the [ReflectionProbe](class_reflectionprobe.md) node.

### `update_mode` (`int`)

Sets how frequently the [ReflectionProbe](class_reflectionprobe.md) is updated. Can be `UPDATE_ONCE` or `UPDATE_ALWAYS`.

# CameraAttributesPractical

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [CameraAttributes](class_cameraattributes.md)

**Camera settings in an easy to use format.**

## Description

Controls camera-specific attributes such as auto-exposure, depth of field, and exposure override.
		When used in a [WorldEnvironment](class_worldenvironment.md) it provides default settings for exposure, auto-exposure, and depth of field that will be used by all cameras without their own [CameraAttributes](class_cameraattributes.md), including the editor camera. When used in a [Camera3D](class_camera3d.md) it will override any [CameraAttributes](class_cameraattributes.md) set in the [WorldEnvironment](class_worldenvironment.md). When used in [VoxelGI](class_voxelgi.md) or [LightmapGI](class_lightmapgi.md), only the exposure settings will be used.
		**Note:** Depth of field blur is only supported in the Forward+ and Mobile rendering methods, not Compatibility.
		**Note:** Auto-exposure is only supported in the Forward+ rendering method, not Mobile or Compatibility.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `auto_exposure_max_sensitivity` | `800.0` |
| [float](class_float.md) | `auto_exposure_min_sensitivity` | `0.0` |
| [float](class_float.md) | `dof_blur_amount` | `0.1` |
| [float](class_float.md) | `dof_blur_far_distance` | `10.0` |
| [bool](class_bool.md) | `dof_blur_far_enabled` | `false` |
| [float](class_float.md) | `dof_blur_far_transition` | `5.0` |
| [float](class_float.md) | `dof_blur_near_distance` | `2.0` |
| [bool](class_bool.md) | `dof_blur_near_enabled` | `false` |
| [float](class_float.md) | `dof_blur_near_transition` | `1.0` |

## Property Descriptions

### `auto_exposure_max_sensitivity` (`float`)

The maximum sensitivity (in ISO) used when calculating auto exposure. When calculating scene average luminance, color values will be clamped to at least this value. This limits the auto-exposure from exposing below a certain brightness, resulting in a cut off point where the scene will remain bright.

### `auto_exposure_min_sensitivity` (`float`)

The minimum sensitivity (in ISO) used when calculating auto exposure. When calculating scene average luminance, color values will be clamped to at least this value. This limits the auto-exposure from exposing above a certain brightness, resulting in a cut off point where the scene will remain dark.

### `dof_blur_amount` (`float`)

Sets the maximum amount of blur. When using physically-based blur amounts, will instead act as a multiplier. High values lead to an increased amount of blurriness, but can be much more expensive to calculate. It is best to keep this as low as possible for a given art style.

### `dof_blur_far_distance` (`float`)

Objects further from the [Camera3D](class_camera3d.md) by this amount will be blurred by the depth of field effect. Measured in meters.

### `dof_blur_far_enabled` (`bool`)

Enables depth of field blur for objects further than `dof_blur_far_distance`. Strength of blur is controlled by `dof_blur_amount` and modulated by `dof_blur_far_transition`.
			**Note:** Depth of field blur is only supported in the Forward+ and Mobile rendering methods, not Compatibility.
			**Note:** Depth of field blur is not supported on viewports that have a transparent background (where `Viewport.transparent_bg` is `true`).

### `dof_blur_far_transition` (`float`)

When positive, distance over which (starting from `dof_blur_far_distance`) blur effect will scale from 0 to `dof_blur_amount`. When negative, uses physically-based scaling so depth of field effect will scale from 0 at `dof_blur_far_distance` and will increase in a physically accurate way as objects get further from the [Camera3D](class_camera3d.md).

### `dof_blur_near_distance` (`float`)

Objects closer from the [Camera3D](class_camera3d.md) by this amount will be blurred by the depth of field effect. Measured in meters.

### `dof_blur_near_enabled` (`bool`)

Enables depth of field blur for objects closer than `dof_blur_near_distance`. Strength of blur is controlled by `dof_blur_amount` and modulated by `dof_blur_near_transition`.
			**Note:** Depth of field blur is only supported in the Forward+ and Mobile rendering methods, not Compatibility.
			**Note:** Depth of field blur is not supported on viewports that have a transparent background (where `Viewport.transparent_bg` is `true`).

### `dof_blur_near_transition` (`float`)

When positive, distance over which blur effect will scale from 0 to `dof_blur_amount`, ending at `dof_blur_near_distance`. When negative, uses physically-based scaling so depth of field effect will scale from 0 at `dof_blur_near_distance` and will increase in a physically accurate way as objects get closer to the [Camera3D](class_camera3d.md).

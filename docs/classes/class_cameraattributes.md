# CameraAttributes

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Parent class for camera settings.**

## Description

Controls camera-specific attributes such as depth of field and exposure override.
		When used in a [WorldEnvironment](class_worldenvironment.md) it provides default settings for exposure, auto-exposure, and depth of field that will be used by all cameras without their own [CameraAttributes](class_cameraattributes.md), including the editor camera. When used in a [Camera3D](class_camera3d.md) it will override any [CameraAttributes](class_cameraattributes.md) set in the [WorldEnvironment](class_worldenvironment.md). When used in [VoxelGI](class_voxelgi.md) or [LightmapGI](class_lightmapgi.md), only the exposure settings will be used.
		See also [Environment](class_environment.md) for general 3D environment settings.
		This is a pure virtual class that is inherited by [CameraAttributesPhysical](class_cameraattributesphysical.md) and [CameraAttributesPractical](class_cameraattributespractical.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `auto_exposure_enabled` | `false` |
| [float](class_float.md) | `auto_exposure_scale` | `0.4` |
| [float](class_float.md) | `auto_exposure_speed` | `0.5` |
| [float](class_float.md) | `exposure_multiplier` | `1.0` |
| [float](class_float.md) | `exposure_sensitivity` | `100.0` |

## Property Descriptions

### `auto_exposure_enabled` (`bool`)

If `true`, enables the tonemapping auto exposure mode of the scene renderer. If `true`, the renderer will automatically determine the exposure setting to adapt to the scene's illumination and the observed light.
			**Note:** Auto-exposure is only supported in the Forward+ rendering method, not Mobile or Compatibility.

### `auto_exposure_scale` (`float`)

The scale of the auto exposure effect. Affects the intensity of auto exposure.

### `auto_exposure_speed` (`float`)

The speed of the auto exposure effect. Affects the time needed for the camera to perform auto exposure.

### `exposure_multiplier` (`float`)

Multiplier for the exposure amount. A higher value results in a brighter image.

### `exposure_sensitivity` (`float`)

Sensitivity of camera sensors, measured in ISO. A higher sensitivity results in a brighter image.
			If `auto_exposure_enabled` is `true`, this can be used as a method of exposure compensation, doubling the value will increase the exposure value (measured in EV100) by 1 stop.
			**Note:** Only available when `ProjectSettings.rendering/lights_and_shadows/use_physical_light_units` is enabled.

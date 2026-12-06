# MobileVRInterface

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [XRInterface](class_xrinterface.md)

**Generic mobile VR implementation.**

## Description

This is a generic mobile VR implementation where you need to provide details about the phone and HMD used. It does not rely on any existing framework. This is the most basic interface we have. For the best effect, you need a mobile phone with a gyroscope and accelerometer.
		Note that even though there is no positional tracking, the camera will assume the headset is at a height of 1.85 meters. You can change this by setting `eye_height`.
		You can initialize this interface as follows:
		
var interface = XRServer.find_interface("Native mobile")
		if interface and interface.initialize():
			get_viewport().use_xr = true

		**Note:** For Android, `ProjectSettings.input_devices/sensors/enable_accelerometer`, `ProjectSettings.input_devices/sensors/enable_gravity`, `ProjectSettings.input_devices/sensors/enable_gyroscope` and `ProjectSettings.input_devices/sensors/enable_magnetometer` must be enabled.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `display_to_lens` | `4.0` |
| [float](class_float.md) | `display_width` | `14.5` |
| [float](class_float.md) | `eye_height` | `1.85` |
| [float](class_float.md) | `iod` | `6.0` |
| [float](class_float.md) | `k1` | `0.215` |
| [float](class_float.md) | `k2` | `0.215` |
| [Rect2](class_rect2.md) | `offset_rect` | `Rect2(0, 0, 1, 1)` |
| [float](class_float.md) | `oversample` | `1.5` |
| [float](class_float.md) | `vrs_min_radius` | `20.0` |
| [float](class_float.md) | `vrs_strength` | `1.0` |
| [int](class_int.md) | `xr_play_area_mode` | `1` |

## Property Descriptions

### `display_to_lens` (`float`)

The distance between the display and the lenses inside of the device in centimeters.

### `display_width` (`float`)

The width of the display in centimeters.

### `eye_height` (`float`)

The height at which the camera is placed in relation to the ground (i.e. [XROrigin3D](class_xrorigin3d.md) node).

### `iod` (`float`)

The interocular distance, also known as the interpupillary distance. The distance between the pupils of the left and right eye.

### `k1` (`float`)

The k1 lens factor is one of the two constants that define the strength of the lens used and directly influences the lens distortion effect.

### `k2` (`float`)

The k2 lens factor, see k1.

### `offset_rect` (`Rect2`)

Set the offset rect relative to the area being rendered. A length of 1 represents the whole rendering area on that axis.

### `oversample` (`float`)

The oversample setting. Because of the lens distortion we have to render our buffers at a higher resolution then the screen can natively handle. A value between 1.5 and 2.0 often provides good results but at the cost of performance.

### `vrs_min_radius` (`float`)

The minimum radius around the focal point where full quality is guaranteed if VRS is used as a percentage of screen size.
			**Note:** Mobile and Forward+ renderers only. Requires `Viewport.vrs_mode` to be set to `Viewport.VRS_XR`.

### `vrs_strength` (`float`)

The strength used to calculate the VRS density map. The greater this value, the more noticeable VRS is. This improves performance at the cost of quality.
			**Note:** Mobile and Forward+ renderers only. Requires `Viewport.vrs_mode` to be set to `Viewport.VRS_XR`.

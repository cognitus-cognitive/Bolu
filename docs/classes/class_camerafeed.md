# CameraFeed

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**A camera feed gives you access to a single physical camera attached to your device.**

## Description

A camera feed gives you access to a single physical camera attached to your device. When enabled, Bolu will start capturing frames from the camera which can then be used. See also [CameraServer](class_cameraserver.md).
		**Note:** Many cameras will return YCbCr images which are split into two textures and need to be combined in a shader. Bolu does this automatically for you if you set the environment to show the camera image in the background.
		**Note:** This class is currently only implemented on Linux, Android, macOS, and iOS. On other platforms no [CameraFeed](class_camerafeed.md)s will be available. To get a [CameraFeed](class_camerafeed.md) on iOS, enable `EditorExportPlatformIOS.modules/camera`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `feed_is_active` | `false` |
| [Transform2D](class_transform2d.md) | `feed_transform` | `Transform2D(1, 0, 0, -1, 0, 1)` |
| [Array](class_array.md) | `formats` | `[]` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `_activate_feed() virtual` |
| `void` | `_deactivate_feed() virtual` |
| [Array](class_array.md) | `_get_formats() virtual const` |
| [bool](class_bool.md) | `_set_format(index: int, parameters: Dictionary) virtual` |
| [int](class_int.md) | `get_datatype() const` |
| [int](class_int.md) | `get_id() const` |
| [String](class_string.md) | `get_name() const` |
| [int](class_int.md) | `get_position() const` |
| [int](class_int.md) | `get_texture_tex_id(feed_image_type: int)` |
| `void` | `set_external(width: int, height: int)` |
| [bool](class_bool.md) | `set_format(index: int, parameters: Dictionary)` |
| `void` | `set_name(name: String)` |
| `void` | `set_position(position: int)` |
| `void` | `set_rgb_image(rgb_image: Image)` |
| `void` | `set_ycbcr_image(ycbcr_image: Image)` |
| `void` | `set_ycbcr_images(y_image: Image, cbcr_image: Image)` |

## Signals

- **`format_changed()`** — Emitted when the format has changed.
- **`frame_changed()`** — Emitted when a new frame is available.

## Enumerations & Constants

- [FeedDataType] `FEED_NOIMAGE = 0` — No image set for the feed.
- [FeedDataType] `FEED_RGB = 1` — Feed supplies RGB images.
- [FeedDataType] `FEED_YCBCR = 2` — Feed supplies YCbCr images that need to be converted to RGB.
- [FeedDataType] `FEED_YCBCR_SEP = 3` — Feed supplies separate Y and CbCr images that need to be combined and converted to RGB.
- [FeedDataType] `FEED_EXTERNAL = 4` — Feed supplies external image.
- [FeedPosition] `FEED_UNSPECIFIED = 0` — Unspecified position.
- [FeedPosition] `FEED_FRONT = 1` — Camera is mounted at the front of the device.
- [FeedPosition] `FEED_BACK = 2` — Camera is mounted at the back of the device.

## Property Descriptions

### `feed_is_active` (`bool`)

If `true`, the feed is active.

### `feed_transform` (`Transform2D`)

The transform applied to the camera's image.

### `formats` (`Array`)

Formats supported by the feed. Each entry is a [Dictionary](class_dictionary.md) describing format parameters.

## Method Descriptions

### `_activate_feed() virtual`

Called when the camera feed is activated.

### `_deactivate_feed() virtual`

Called when the camera feed is deactivated.

### `_get_formats() virtual const`

Override this method to define supported formats of the camera feed.

### `_set_format(index: int, parameters: Dictionary) virtual`

Override this method to set the format of the camera feed.

### `get_datatype() const`

Returns feed image data type.

### `get_id() const`

Returns the unique ID for this feed.

### `get_name() const`

Returns the camera's name.

### `get_position() const`

Returns the position of camera on the device.

### `get_texture_tex_id(feed_image_type: int)`

Returns the texture backend ID (usable by some external libraries that need a handle to a texture to write data).

### `set_external(width: int, height: int)`

Sets the feed as external feed provided by another library.

### `set_format(index: int, parameters: Dictionary)`

Sets the feed format parameters for the given `index` in the `formats` array. Returns `true` on success. By default, the YUYV encoded stream is transformed to `FEED_RGB`. The YUYV encoded stream output format can be changed by setting `parameters`'s `output` entry to one of the following:
				- `"separate"` will result in `FEED_YCBCR_SEP`;
				- `"grayscale"` will result in desaturated `FEED_RGB`;
				- `"copy"` will result in `FEED_YCBCR`.

### `set_name(name: String)`

Sets the camera's name.

### `set_position(position: int)`

Sets the position of this camera.

### `set_rgb_image(rgb_image: Image)`

Sets RGB image for this feed.

### `set_ycbcr_image(ycbcr_image: Image)`

Sets YCbCr image for this feed.

### `set_ycbcr_images(y_image: Image, cbcr_image: Image)`

Sets Y and CbCr images for this feed.

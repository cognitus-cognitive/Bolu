# ExternalTexture

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture2D](class_texture2d.md)

**Texture which displays the content of an external buffer.**

## Description

Displays the content of an external buffer provided by the platform.
		Requires the `OES_EGL_image_external`(https://registry.khronos.org/OpenGL/extensions/OES/OES_EGL_image_external.txt) extension (OpenGL) or `VK_ANDROID_external_memory_android_hardware_buffer`(https://registry.khronos.org/vulkan/specs/1.1-extensions/html/vkspec.html#VK_ANDROID_external_memory_android_hardware_buffer) extension (Vulkan).
		**Note:** This is currently only supported in Android builds.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `resource_local_to_scene` | `false` |
| [Vector2](class_vector2.md) | `size` | `Vector2(256, 256)` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_external_texture_id() const` |
| `void` | `set_external_buffer_id(external_buffer_id: int)` |

## Property Descriptions

### `size` (`Vector2`)

External texture size.

## Method Descriptions

### `get_external_texture_id() const`

Returns the external texture ID.
				Depending on your use case, you may need to pass this to platform APIs, for example, when creating an `android.graphics.SurfaceTexture` on Android.

### `set_external_buffer_id(external_buffer_id: int)`

Sets the external buffer ID.
				Depending on your use case, you may need to call this with data received from a platform API, for example, `SurfaceTexture.getHardwareBuffer()` on Android.

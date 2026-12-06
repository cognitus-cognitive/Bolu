# CameraTexture

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture2D](class_texture2d.md)

**Texture provided by a [CameraFeed](class_camerafeed.md).**

## Description

This texture gives access to the camera texture provided by a [CameraFeed](class_camerafeed.md).
		**Note:** Many cameras supply YCbCr images which need to be converted in a shader.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `camera_feed_id` | `0` |
| [bool](class_bool.md) | `camera_is_active` | `false` |
| [bool](class_bool.md) | `resource_local_to_scene` | `false` |
| [int](class_int.md) | `which_feed` | `0` |

## Property Descriptions

### `camera_feed_id` (`int`)

The ID of the [CameraFeed](class_camerafeed.md) for which we want to display the image.

### `camera_is_active` (`bool`)

Convenience property that gives access to the active property of the [CameraFeed](class_camerafeed.md).

### `which_feed` (`int`)

Which image within the [CameraFeed](class_camerafeed.md) we want access to, important if the camera image is split in a Y and CbCr component.

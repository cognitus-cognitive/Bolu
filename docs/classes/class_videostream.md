# VideoStream

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Base resource for video streams.**

## Description

Base resource type for all video streams. Classes that derive from [VideoStream](class_videostream.md) can all be used as resource types to play back videos in [VideoStreamPlayer](class_videostreamplayer.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `file` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [VideoStreamPlayback](class_videostreamplayback.md) | `_instantiate_playback() virtual required` |

## Property Descriptions

### `file` (`String`)

The video file path or URI that this [VideoStream](class_videostream.md) resource handles.
			For [VideoStreamTheora](class_videostreamtheora.md), this filename should be an Ogg Theora video file with the `.ogv` extension.

## Method Descriptions

### `_instantiate_playback() virtual required`

Called when the video starts playing, to initialize and return a subclass of [VideoStreamPlayback](class_videostreamplayback.md).

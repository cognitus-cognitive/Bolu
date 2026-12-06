# AudioStreamPlaybackInteractive

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioStreamPlayback](class_audiostreamplayback.md)

**Playback component of [AudioStreamInteractive](class_audiostreaminteractive.md).**

## Description

Playback component of [AudioStreamInteractive](class_audiostreaminteractive.md). Contains functions to change the currently played clip.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_current_clip_index() const` |
| `void` | `switch_to_clip(clip_index: int)` |
| `void` | `switch_to_clip_by_name(clip_name: StringName)` |

## Method Descriptions

### `get_current_clip_index() const`

Return the index of the currently playing clip. You can use this to get the name of the currently playing clip with `AudioStreamInteractive.get_clip_name`.
				**Example:** Get the currently playing clip name from inside an [AudioStreamPlayer](class_audiostreamplayer.md) node.
				

```gdscript
var playing_clip_name = stream.get_clip_name(get_stream_playback().get_current_clip_index())
```

### `switch_to_clip(clip_index: int)`

Switch to a clip (by index).

### `switch_to_clip_by_name(clip_name: StringName)`

Switch to a clip (by name).

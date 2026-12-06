# AudioStreamPolyphonic

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioStream](class_audiostream.md)

**AudioStream that lets the user play custom streams at any time from code, simultaneously using a single player.**

## Description

AudioStream that lets the user play custom streams at any time from code, simultaneously using a single player.
		Playback control is done via the [AudioStreamPlaybackPolyphonic](class_audiostreamplaybackpolyphonic.md) instance set inside the player, which can be obtained via `AudioStreamPlayer.get_stream_playback`, `AudioStreamPlayer2D.get_stream_playback` or `AudioStreamPlayer3D.get_stream_playback` methods. Obtaining the playback instance is only valid after the `stream` property is set as an [AudioStreamPolyphonic](class_audiostreampolyphonic.md) in those players.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `polyphony` | `32` |

## Property Descriptions

### `polyphony` (`int`)

Maximum amount of simultaneous streams that can be played.

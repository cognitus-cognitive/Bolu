# ResourceImporterOggVorbis

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [ResourceImporter](class_resourceimporter.md)

**Imports an Ogg Vorbis audio file for playback.**

## Description

Ogg Vorbis is a lossy audio format, with better audio quality compared to [ResourceImporterMP3](class_resourceimportermp3.md) at a given bitrate.
		In most cases, it's recommended to use Ogg Vorbis over MP3. However, if you're using an MP3 sound source with no higher quality source available, then it's recommended to use the MP3 file directly to avoid double lossy compression.
		Ogg Vorbis requires more CPU to decode than [ResourceImporterWAV](class_resourceimporterwav.md). If you need to play a lot of simultaneous sounds, it's recommended to use WAV for those sounds instead, especially if targeting low-end devices.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `bar_beats` | `4` |
| [int](class_int.md) | `beat_count` | `0` |
| [float](class_float.md) | `bpm` | `0` |
| [bool](class_bool.md) | `loop` | `false` |
| [float](class_float.md) | `loop_offset` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [AudioStreamOggVorbis](class_audiostreamoggvorbis.md) | `load_from_buffer(stream_data: PackedByteArray) static` |
| [AudioStreamOggVorbis](class_audiostreamoggvorbis.md) | `load_from_file(path: String) static` |

## Property Descriptions

### `bar_beats` (`int`)

The number of beats within a single bar in the audio track. This is only relevant for music that wishes to make use of interactive music functionality, not sound effects.
			A more convenient editor for `bar_beats` is provided in the **Advanced Import Settings** dialog, as it lets you preview your changes without having to reimport the audio.

### `beat_count` (`int`)

The length of the audio track, in beats. The actual duration of the audio file might be longer than what is indicated by this property. This is only relevant for music that wishes to make use of interactive music functionality, not sound effects.
			A more convenient editor for `beat_count` is provided in the **Advanced Import Settings** dialog, as it lets you preview your changes without having to reimport the audio.

### `bpm` (`float`)

The tempo of the audio track, measured in beats per minute. This should match the BPM measure that was used to compose the track. This is only relevant for music that wishes to make use of interactive music functionality, not sound effects.
			A more convenient editor for `bpm` is provided in the **Advanced Import Settings** dialog, as it lets you preview your changes without having to reimport the audio.

### `loop` (`bool`)

If enabled, the audio will begin playing either from the beginning or from `loop_offset`, after playback ends by either reaching the end of the audio or reaching the end of the last beat according to the amount specified in `beat_count`.
			**Note:** In [AudioStreamPlayer](class_audiostreamplayer.md), the `AudioStreamPlayer.finished` signal won't be emitted for looping audio when it reaches the end of the audio file, as the audio will keep playing indefinitely.

### `loop_offset` (`float`)

Determines where audio will start to loop after playback reaches the end of the audio. This can be used to only loop a part of the audio file, which is useful for some ambient sounds or music. The value is determined in seconds relative to the beginning of the audio. A value of `0.0` will loop the entire audio file.
			Only has an effect if `loop` is `true`.
			A more convenient editor for `loop_offset` is provided in the **Advanced Import Settings** dialog, as it lets you preview your changes without having to reimport the audio.

## Method Descriptions

### `load_from_buffer(stream_data: PackedByteArray) static`

Creates a new [AudioStreamOggVorbis](class_audiostreamoggvorbis.md) instance from the given buffer. The buffer must contain Ogg Vorbis data.

### `load_from_file(path: String) static`

Creates a new [AudioStreamOggVorbis](class_audiostreamoggvorbis.md) instance from the given file path. The file must be in Ogg Vorbis format.

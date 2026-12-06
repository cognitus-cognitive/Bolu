# AudioStreamOggVorbis

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioStream](class_audiostream.md)

**A class representing an Ogg Vorbis audio stream.**

## Description

The AudioStreamOggVorbis class is a specialized [AudioStream](class_audiostream.md) for handling Ogg Vorbis file formats. It offers functionality for loading and playing back Ogg Vorbis files, as well as managing looping and other playback properties. More info can be found in [ResourceImporterOggVorbis](class_resourceimporteroggvorbis.md).
		This class is part of the audio stream system, which also supports WAV files through the [AudioStreamWAV](class_audiostreamwav.md) class, and MP3 files through the [AudioStreamMP3](class_audiostreammp3.md) class.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `bar_beats` | `4` |
| [int](class_int.md) | `beat_count` | `0` |
| [float](class_float.md) | `bpm` | `0.0` |
| [bool](class_bool.md) | `loop` | `false` |
| [float](class_float.md) | `loop_offset` | `0.0` |
| [OggPacketSequence](class_oggpacketsequence.md) | `packet_sequence` | `—` |
| [Dictionary](class_dictionary.md) | `tags` | `{}` |

## Methods

| Return | Signature |
| :--- | :--- |
| [AudioStreamOggVorbis](class_audiostreamoggvorbis.md) | `load_from_buffer(stream_data: PackedByteArray) static` |
| [AudioStreamOggVorbis](class_audiostreamoggvorbis.md) | `load_from_file(path: String) static` |

## Property Descriptions

### `bar_beats` (`int`)

The number of beats within a single bar in the audio track.

### `beat_count` (`int`)

The length of the audio track, in beats. The actual duration of the audio file might be longer than what is indicated by this property. It defines the end of the audio for looping, [AudioStreamPlaylist](class_audiostreamplaylist.md), and [AudioStreamInteractive](class_audiostreaminteractive.md).

### `bpm` (`float`)

The tempo of the audio track, measured in beats per minute.

### `loop` (`bool`)

If `true`, the stream will play again from the specified `loop_offset` once it reaches the end of the audio track, or once it reaches the end of the last beat according to the amount specified in `beat_count`. Useful for ambient sounds and background music.

### `loop_offset` (`float`)

Time in seconds at which the stream starts after being looped.

### `packet_sequence` (`OggPacketSequence`)

Contains the raw Ogg data for this stream.

### `tags` (`Dictionary`)

Contains user-defined tags if found in the Ogg Vorbis data.
			Commonly used tags include `title`, `artist`, `album`, `tracknumber`, and `date` (`date` does not have a standard date format).
			**Note:** No tag is *guaranteed* to be present in every file, so make sure to account for the keys not always existing.

## Method Descriptions

### `load_from_buffer(stream_data: PackedByteArray) static`

Creates a new [AudioStreamOggVorbis](class_audiostreamoggvorbis.md) instance from the given buffer. The buffer must contain Ogg Vorbis data.

### `load_from_file(path: String) static`

Creates a new [AudioStreamOggVorbis](class_audiostreamoggvorbis.md) instance from the given file path. The file must be in Ogg Vorbis format.

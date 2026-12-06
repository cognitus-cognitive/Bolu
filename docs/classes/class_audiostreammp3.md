# AudioStreamMP3

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioStream](class_audiostream.md)

**MP3 audio stream driver.**

## Description

MP3 audio stream driver. See `data` if you want to load an MP3 file at run-time. More info can be found in [ResourceImporterMP3](class_resourceimportermp3.md).
		**Note:** This class can optionally support legacy MP1 and MP2 formats, provided that the engine is compiled with the `minimp3_extra_formats=yes` SCons option. These extra formats are not enabled by default.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `bar_beats` | `4` |
| [int](class_int.md) | `beat_count` | `0` |
| [float](class_float.md) | `bpm` | `0.0` |
| [PackedByteArray](class_packedbytearray.md) | `data` | `PackedByteArray()` |
| [bool](class_bool.md) | `loop` | `false` |
| [float](class_float.md) | `loop_offset` | `0.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [AudioStreamMP3](class_audiostreammp3.md) | `load_from_buffer(stream_data: PackedByteArray) static` |
| [AudioStreamMP3](class_audiostreammp3.md) | `load_from_file(path: String) static` |

## Property Descriptions

### `bar_beats` (`int`)

The number of beats within a single bar in the audio track.

### `beat_count` (`int`)

The length of the audio track, in beats. The actual duration of the audio file might be longer than what is indicated by this property. It defines the end of the audio for looping, [AudioStreamPlaylist](class_audiostreamplaylist.md), and [AudioStreamInteractive](class_audiostreaminteractive.md).

### `bpm` (`float`)

The tempo of the audio track, measured in beats per minute.

### `data` (`PackedByteArray`)

Contains the audio data in bytes.
			You can load a file without having to import it beforehand using the code snippet below. Keep in mind that this snippet loads the whole file into memory and may not be ideal for huge files (hundreds of megabytes or more).
			

```gdscript
func load_mp3(path):
				var file = FileAccess.open(path, FileAccess.READ)
				var sound = AudioStreamMP3.new()
				sound.data = file.get_buffer(file.get_length())
				return sound
```

			
```csharp
public AudioStreamMP3 LoadMP3(string path)
			{
				using var file = FileAccess.Open(path, FileAccess.ModeFlags.Read);
				var sound = new AudioStreamMP3();
				sound.Data = file.GetBuffer(file.GetLength());
				return sound;
			}
```

### `loop` (`bool`)

If `true`, the stream will play again from the specified `loop_offset` once it reaches the end of the audio track, or once it reaches the end of the last beat according to the amount specified in `beat_count`. Useful for ambient sounds and background music.

### `loop_offset` (`float`)

Time in seconds at which the stream starts after being looped.

## Method Descriptions

### `load_from_buffer(stream_data: PackedByteArray) static`

Creates a new [AudioStreamMP3](class_audiostreammp3.md) instance from the given buffer. The buffer must contain MP3 data.

### `load_from_file(path: String) static`

Creates a new [AudioStreamMP3](class_audiostreammp3.md) instance from the given file path. The file must be in MP3 format.

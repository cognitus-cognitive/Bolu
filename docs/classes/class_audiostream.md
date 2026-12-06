# AudioStream

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Base class for audio streams.**

## Description

Base class for audio streams. Audio streams are used for sound effects and music playback, and support WAV (via [AudioStreamWAV](class_audiostreamwav.md)), Ogg (via [AudioStreamOggVorbis](class_audiostreamoggvorbis.md)), and MP3 (via [AudioStreamMP3](class_audiostreammp3.md)) file formats.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `_get_bar_beats() virtual const` |
| [int](class_int.md) | `_get_beat_count() virtual const` |
| [float](class_float.md) | `_get_bpm() virtual const` |
| [float](class_float.md) | `_get_length() virtual const` |
| `Dictionary[]` | `_get_parameter_list() virtual const` |
| [String](class_string.md) | `_get_stream_name() virtual const` |
| [Dictionary](class_dictionary.md) | `_get_tags() virtual const` |
| [bool](class_bool.md) | `_has_loop() virtual const` |
| [AudioStreamPlayback](class_audiostreamplayback.md) | `_instantiate_playback() virtual required const` |
| [bool](class_bool.md) | `_is_monophonic() virtual const` |
| [bool](class_bool.md) | `can_be_sampled() const` |
| [AudioSample](class_audiosample.md) | `generate_sample() const` |
| [float](class_float.md) | `get_length() const` |
| [AudioStreamPlayback](class_audiostreamplayback.md) | `instantiate_playback()` |
| [bool](class_bool.md) | `is_meta_stream() const` |
| [bool](class_bool.md) | `is_monophonic() const` |

## Signals

- **`parameter_list_changed()`** — Signal to be emitted to notify when the parameter list changed.

## Method Descriptions

### `_get_bar_beats() virtual const`

Override this method to return the bar beats of this stream.

### `_get_beat_count() virtual const`

Overridable method. Should return the total number of beats of this audio stream. Used by the engine to determine the position of every beat.
				Ideally, the returned value should be based off the stream's sample rate (`AudioStreamWAV.mix_rate`, for example).

### `_get_bpm() virtual const`

Overridable method. Should return the tempo of this audio stream, in beats per minute (BPM). Used by the engine to determine the position of every beat.
				Ideally, the returned value should be based off the stream's sample rate (`AudioStreamWAV.mix_rate`, for example).

### `_get_length() virtual const`

Override this method to customize the returned value of `get_length`. Should return the length of this audio stream, in seconds.

### `_get_parameter_list() virtual const`

Return the controllable parameters of this stream. This array contains dictionaries with a property info description format (see `Object.get_property_list`). Additionally, the default value for this parameter must be added tho each dictionary in "default_value" field.

### `_get_stream_name() virtual const`

Override this method to customize the name assigned to this audio stream. Unused by the engine.

### `_get_tags() virtual const`

Override this method to customize the tags for this audio stream. Should return a [Dictionary](class_dictionary.md) of strings with the tag as the key and its content as the value.
				Commonly used tags include `title`, `artist`, `album`, `tracknumber`, and `date`.

### `_has_loop() virtual const`

Override this method to return `true` if this stream has a loop.

### `_instantiate_playback() virtual required const`

Override this method to customize the returned value of `instantiate_playback`. Should return a new [AudioStreamPlayback](class_audiostreamplayback.md) created when the stream is played (such as by an [AudioStreamPlayer](class_audiostreamplayer.md)).

### `_is_monophonic() virtual const`

Override this method to customize the returned value of `is_monophonic`. Should return `true` if this audio stream only supports one channel.

### `can_be_sampled() const`

Returns if the current [AudioStream](class_audiostream.md) can be used as a sample. Only static streams can be sampled.

### `generate_sample() const`

Generates an [AudioSample](class_audiosample.md) based on the current stream.

### `get_length() const`

Returns the length of the audio stream in seconds. If this stream is an [AudioStreamRandomizer](class_audiostreamrandomizer.md), returns the length of the last played stream. If this stream has an indefinite length (such as for [AudioStreamGenerator](class_audiostreamgenerator.md) and [AudioStreamMicrophone](class_audiostreammicrophone.md)), returns `0.0`.

### `instantiate_playback()`

Returns a newly created [AudioStreamPlayback](class_audiostreamplayback.md) intended to play this audio stream. Useful for when you want to extend `_instantiate_playback` but call `instantiate_playback` from an internally held AudioStream subresource. An example of this can be found in the source code for `AudioStreamRandomPitch::instantiate_playback`.

### `is_meta_stream() const`

Returns `true` if the stream is a collection of other streams, `false` otherwise.

### `is_monophonic() const`

Returns `true` if this audio stream only supports one channel (*monophony*), or `false` if the audio stream supports two or more channels (*polyphony*).

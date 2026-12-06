# AudioStreamMicrophone

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AudioStream](class_audiostream.md)

**Plays real-time audio input data.**

## Description

When used directly in an [AudioStreamPlayer](class_audiostreamplayer.md) node, [AudioStreamMicrophone](class_audiostreammicrophone.md) plays back microphone input in real-time. This can be used in conjunction with [AudioEffectCapture](class_audioeffectcapture.md) to process the data or save it.
		**Note:** `ProjectSettings.audio/driver/enable_input` must be `true` for audio input to work. See also that setting's description for caveats related to permissions and operating system privacy settings.

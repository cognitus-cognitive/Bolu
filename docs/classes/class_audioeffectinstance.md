# AudioEffectInstance

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Manipulates the audio it receives for a given effect.**

## Description

An audio effect instance manipulates the audio it receives for a given effect. This instance is automatically created by an [AudioEffect](class_audioeffect.md) when it is added to a bus, and should usually not be created directly. If necessary, it can be fetched at run-time with `AudioServer.get_bus_effect_instance`.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_process(src_buffer: const void*, r_dst_buffer: AudioFrame*, frame_count: int) virtual required` |
| [bool](class_bool.md) | `_process_silence() virtual const` |

## Method Descriptions

### `_process(src_buffer: const void*, r_dst_buffer: AudioFrame*, frame_count: int) virtual required`

Called by the [AudioServer](class_audioserver.md) to process this effect. When `_process_silence` is not overridden or it returns `false`, this method is called only when the bus is active.
				**Note:** It is not useful to override this method in GDScript or C#. Only GDExtension can take advantage of it.

### `_process_silence() virtual const`

Override this method to customize the processing behavior of this effect instance.
				Should return `true` to force the [AudioServer](class_audioserver.md) to always call `_process`, even if the bus has been muted or cannot otherwise be heard.

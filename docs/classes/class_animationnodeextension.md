# AnimationNodeExtension

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AnimationNode](class_animationnode.md)

**Base class for extending [AnimationRootNode](class_animationrootnode.md)s from GDScript, C#, or C++.**

## Description

[AnimationNodeExtension](class_animationnodeextension.md) exposes the APIs of [AnimationRootNode](class_animationrootnode.md) to allow users to extend it from GDScript, C#, or C++. This class is not meant to be used directly, but to be extended by other classes. It is used to create custom nodes for the [AnimationTree](class_animationtree.md) system.

## Methods

| Return | Signature |
| :--- | :--- |
| [PackedFloat32Array](class_packedfloat32array.md) | `_process_animation_node(playback_info: PackedFloat64Array, test_only: bool) virtual required` |
| [float](class_float.md) | `get_remaining_time(node_info: PackedFloat32Array, break_loop: bool) static` |
| [bool](class_bool.md) | `is_looping(node_info: PackedFloat32Array) static` |

## Method Descriptions

### `_process_animation_node(playback_info: PackedFloat64Array, test_only: bool) virtual required`

A version of the `AnimationNode._process` method that is meant to be overridden by custom nodes. It returns a [PackedFloat32Array](class_packedfloat32array.md) with the processed animation data.
				The [PackedFloat64Array](class_packedfloat64array.md) parameter contains the playback information, containing the following values encoded as floating point numbers (in order): playback time and delta, start and end times, whether a seek was requested (encoded as a float greater than `0`), whether the seek request was externally requested (encoded as a float greater than `0`), the current `Animation.LoopedFlag` (encoded as a float), and the current blend weight.
				The function must return a [PackedFloat32Array](class_packedfloat32array.md) of the node's time info, containing the following values (in order): animation length, time position, delta, `Animation.LoopMode` (encoded as a float), whether the animation is about to end (encoded as a float greater than `0`) and whether the animation is infinite (encoded as a float greater than `0`). All values must be included in the returned array.

### `get_remaining_time(node_info: PackedFloat32Array, break_loop: bool) static`

Returns the animation's remaining time for the given node info. For looping animations, it will only return the remaining time if `break_loop` is `true`, a large integer value will be returned otherwise.

### `is_looping(node_info: PackedFloat32Array) static`

Returns `true` if the animation for the given `node_info` is looping.

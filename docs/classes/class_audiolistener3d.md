# AudioListener3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**Overrides the location sounds are heard from.**

## Description

Once added to the scene tree and enabled using `make_current`, this node will override the location sounds are heard from. This can be used to listen from a location different from the [Camera3D](class_camera3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `doppler_tracking` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `clear_current()` |
| [Transform3D](class_transform3d.md) | `get_listener_transform() const` |
| [bool](class_bool.md) | `is_current() const` |
| `void` | `make_current()` |

## Enumerations & Constants

- [DopplerTracking] `DOPPLER_TRACKING_DISABLED = 0` — Disables [Doppler effect](https://en.wikipedia.org/wiki/Doppler_effect) simulation (default).
- [DopplerTracking] `DOPPLER_TRACKING_IDLE_STEP = 1` — Simulate [Doppler effect](https://en.wikipedia.org/wiki/Doppler_effect) by tracking positions of objects that are changed in `_process`. Changes in the relative velocity of this listener compared to those objects affect how audio is perceived (changing the audio's `AudioStreamPlayer3D.pitch_scale`).
- [DopplerTracking] `DOPPLER_TRACKING_PHYSICS_STEP = 2` — Simulate [Doppler effect](https://en.wikipedia.org/wiki/Doppler_effect) by tracking positions of objects that are changed in `_physics_process`. Changes in the relative velocity of this listener compared to those objects affect how audio is perceived (changing the audio's `AudioStreamPlayer3D.pitch_scale`).

## Property Descriptions

### `doppler_tracking` (`int`)

If not `DOPPLER_TRACKING_DISABLED`, this listener will simulate the [Doppler effect](https://en.wikipedia.org/wiki/Doppler_effect) for objects changed in particular `_process` methods.
			**Note:** The Doppler effect will only be heard on [AudioStreamPlayer3D](class_audiostreamplayer3d.md)s if `AudioStreamPlayer3D.doppler_tracking` is not set to `AudioStreamPlayer3D.DOPPLER_TRACKING_DISABLED`.

## Method Descriptions

### `clear_current()`

Disables the listener to use the current camera's listener instead.

### `get_listener_transform() const`

Returns the listener's global orthonormalized [Transform3D](class_transform3d.md).

### `is_current() const`

Returns `true` if the listener was made current using `make_current`, `false` otherwise.
				**Note:** There may be more than one AudioListener3D marked as "current" in the scene tree, but only the one that was made current last will be used.

### `make_current()`

Enables the listener. This will override the current camera's listener.

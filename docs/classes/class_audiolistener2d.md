# AudioListener2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**Overrides the location sounds are heard from.**

## Description

Once added to the scene tree and enabled using `make_current`, this node will override the location sounds are heard from. Only one [AudioListener2D](class_audiolistener2d.md) can be current. Using `make_current` will disable the previous [AudioListener2D](class_audiolistener2d.md).
		If there is no active [AudioListener2D](class_audiolistener2d.md) in the current [Viewport](class_viewport.md), center of the screen will be used as a hearing point for the audio. [AudioListener2D](class_audiolistener2d.md) needs to be inside [SceneTree](class_scenetree.md) to function.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `clear_current()` |
| [bool](class_bool.md) | `is_current() const` |
| `void` | `make_current()` |

## Method Descriptions

### `clear_current()`

Disables the [AudioListener2D](class_audiolistener2d.md). If it's not set as current, this method will have no effect.

### `is_current() const`

Returns `true` if this [AudioListener2D](class_audiolistener2d.md) is currently active.

### `make_current()`

Makes the [AudioListener2D](class_audiolistener2d.md) active, setting it as the hearing point for the sounds. If there is already another active [AudioListener2D](class_audiolistener2d.md), it will be disabled.
				This method will have no effect if the [AudioListener2D](class_audiolistener2d.md) is not added to [SceneTree](class_scenetree.md).

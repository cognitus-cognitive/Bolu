# AnimationLibrary

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Container for [Animation](class_animation.md) resources.**

## Description

An animation library stores a set of animations accessible through [StringName](class_stringname.md) keys, for use with [AnimationPlayer](class_animationplayer.md) nodes.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `add_animation(name: StringName, animation: Animation)` |
| [Animation](class_animation.md) | `get_animation(name: StringName) const` |
| `StringName[]` | `get_animation_list() const` |
| [int](class_int.md) | `get_animation_list_size() const` |
| [bool](class_bool.md) | `has_animation(name: StringName) const` |
| `void` | `remove_animation(name: StringName)` |
| `void` | `rename_animation(name: StringName, newname: StringName)` |

## Signals

- **`animation_added(anim_name: StringName)`** — Emitted when an [Animation](class_animation.md) is added, under the key `anim_name`.
- **`animation_changed(anim_name: StringName)`** — Emitted when there's a change in one of the animations, e.g. tracks are added, moved or have changed paths. `anim_name` is the key of the animation that was changed.
				See also `Resource.changed`, which this acts as a relay for.
- **`animation_removed(anim_name: StringName)`** — Emitted when an [Animation](class_animation.md) stored with the key `anim_name` is removed.
- **`animation_renamed(old_name: StringName, new_name: StringName)`** — Emitted when the key for an [Animation](class_animation.md) is changed, from `old_name` to `new_name`.

## Method Descriptions

### `add_animation(name: StringName, animation: Animation)`

Adds the `animation` to the library, accessible by the key `name`.

### `get_animation(name: StringName) const`

Returns the [Animation](class_animation.md) with the key `name`. If the animation does not exist, `null` is returned and an error is logged.

### `get_animation_list() const`

Returns the keys for the [Animation](class_animation.md)s stored in the library.

### `get_animation_list_size() const`

Returns the key count for the [Animation](class_animation.md)s stored in the library.

### `has_animation(name: StringName) const`

Returns `true` if the library stores an [Animation](class_animation.md) with `name` as the key.

### `remove_animation(name: StringName)`

Removes the [Animation](class_animation.md) with the key `name`.

### `rename_animation(name: StringName, newname: StringName)`

Changes the key of the [Animation](class_animation.md) associated with the key `name` to `newname`.

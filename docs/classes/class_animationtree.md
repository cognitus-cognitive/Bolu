# AnimationTree

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AnimationMixer](class_animationmixer.md)

**A node used for advanced animation transitions in an [AnimationPlayer](class_animationplayer.md).**

## Description

A node used for advanced animation transitions in an [AnimationPlayer](class_animationplayer.md).
		**Note:** When linked with an [AnimationPlayer](class_animationplayer.md), several properties and methods of the corresponding [AnimationPlayer](class_animationplayer.md) will not function as expected. Playback and transitions should be handled using only the [AnimationTree](class_animationtree.md) and its constituent [AnimationNode](class_animationnode.md)(s). The [AnimationPlayer](class_animationplayer.md) node should be used solely for adding, deleting, and editing animations.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [NodePath](class_nodepath.md) | `advance_expression_base_node` | `NodePath(".")` |
| [NodePath](class_nodepath.md) | `anim_player` | `NodePath("")` |
| [int](class_int.md) | `callback_mode_discrete` | `2` |
| [bool](class_bool.md) | `deterministic` | `true` |
| [AnimationRootNode](class_animationrootnode.md) | `tree_root` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_process_callback() const` |
| `void` | `set_process_callback(mode: int)` |

## Signals

- **`animation_player_changed()`** — Emitted when the `anim_player` is changed.

## Enumerations & Constants

- [AnimationProcessCallback] `ANIMATION_PROCESS_PHYSICS = 0`
- [AnimationProcessCallback] `ANIMATION_PROCESS_IDLE = 1`
- [AnimationProcessCallback] `ANIMATION_PROCESS_MANUAL = 2`

## Property Descriptions

### `advance_expression_base_node` (`NodePath`)

The path to the [Node](class_node.md) used to evaluate the [AnimationNode](class_animationnode.md) [Expression](class_expression.md) if one is not explicitly specified internally.

### `anim_player` (`NodePath`)

The path to the [AnimationPlayer](class_animationplayer.md) used for animating.

### `tree_root` (`AnimationRootNode`)

The root animation node of this [AnimationTree](class_animationtree.md). See [AnimationRootNode](class_animationrootnode.md).

## Method Descriptions

### `get_process_callback() const`

Returns the process notification in which to update animations.

### `set_process_callback(mode: int)`

Sets the process notification in which to update animations.

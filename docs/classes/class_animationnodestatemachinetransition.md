# AnimationNodeStateMachineTransition

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A transition within an [AnimationNodeStateMachine](class_animationnodestatemachine.md) connecting two [AnimationRootNode](class_animationrootnode.md)s.**

## Description

The path generated when using `AnimationNodeStateMachinePlayback.travel` is limited to the nodes connected by [AnimationNodeStateMachineTransition](class_animationnodestatemachinetransition.md).
		You can set the timing and conditions of the transition in detail.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [StringName](class_stringname.md) | `advance_condition` | `&""` |
| [String](class_string.md) | `advance_expression` | `""` |
| [int](class_int.md) | `advance_mode` | `1` |
| [bool](class_bool.md) | `break_loop_at_end` | `false` |
| [int](class_int.md) | `priority` | `1` |
| [bool](class_bool.md) | `reset` | `true` |
| [int](class_int.md) | `switch_mode` | `0` |
| [Curve](class_curve.md) | `xfade_curve` | `—` |
| [float](class_float.md) | `xfade_time` | `0.0` |

## Signals

- **`advance_condition_changed()`** — Emitted when `advance_condition` is changed.

## Enumerations & Constants

- [SwitchMode] `SWITCH_MODE_IMMEDIATE = 0` — Switch to the next state immediately. The current state will end and blend into the beginning of the new one.
- [SwitchMode] `SWITCH_MODE_SYNC = 1` — Switch to the next state immediately, but will seek the new state to the playback position of the old state.
- [SwitchMode] `SWITCH_MODE_AT_END = 2` — Wait for the current state playback to end, then switch to the beginning of the next state animation.
- [AdvanceMode] `ADVANCE_MODE_DISABLED = 0` — Don't use this transition.
- [AdvanceMode] `ADVANCE_MODE_ENABLED = 1` — Only use this transition during `AnimationNodeStateMachinePlayback.travel`.
- [AdvanceMode] `ADVANCE_MODE_AUTO = 2` — Automatically use this transition if the `advance_condition` and `advance_expression` checks are `true` (if assigned).

## Property Descriptions

### `advance_condition` (`StringName`)

Turn on auto advance when this condition is set. The provided name will become a boolean parameter on the [AnimationTree](class_animationtree.md) that can be controlled from code (see [Using AnimationTree](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/animation/animation_tree.html#controlling-from-code)). For example, if `AnimationTree.tree_root` is an [AnimationNodeStateMachine](class_animationnodestatemachine.md) and `advance_condition` is set to `"idle"`:
			

```gdscript
$animation_tree.set("parameters/conditions/idle", is_on_floor and (linear_velocity.x == 0))
```

			
```csharp
GetNode<AnimationTree>("animation_tree").Set("parameters/conditions/idle", IsOnFloor && (LinearVelocity.X == 0));
```

### `advance_expression` (`String`)

Use an expression as a condition for state machine transitions. It is possible to create complex animation advance conditions for switching between states and gives much greater flexibility for creating complex state machines by directly interfacing with the script code.

### `advance_mode` (`int`)

Determines whether the transition should be disabled, enabled when using `AnimationNodeStateMachinePlayback.travel`, or traversed automatically if the `advance_condition` and `advance_expression` checks are `true` (if assigned).

### `break_loop_at_end` (`bool`)

If `true`, breaks the loop at the end of the loop cycle for transition, even if the animation is looping.

### `priority` (`int`)

Lower priority transitions are preferred when travelling through the tree via `AnimationNodeStateMachinePlayback.travel` or `advance_mode` is set to `ADVANCE_MODE_AUTO`.

### `reset` (`bool`)

If `true`, the destination animation is played back from the beginning when switched.

### `switch_mode` (`int`)

The transition type.

### `xfade_curve` (`Curve`)

Ease curve for better control over cross-fade between this state and the next. Should be a unit [Curve](class_curve.md).

### `xfade_time` (`float`)

The time to cross-fade between this state and the next.
			**Note:** [AnimationNodeStateMachine](class_animationnodestatemachine.md) transitions the current state immediately after the start of the fading. The precise remaining time can only be inferred from the main animation. When [AnimationNodeOutput](class_animationnodeoutput.md) is considered as the most upstream, so the `xfade_time` is not scaled depending on the downstream delta. See also `AnimationNodeOneShot.fadeout_time`.

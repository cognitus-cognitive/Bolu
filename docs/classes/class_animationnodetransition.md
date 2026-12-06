# AnimationNodeTransition

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AnimationNodeSync](class_animationnodesync.md)

**A transition within an [AnimationTree](class_animationtree.md) connecting two [AnimationNode](class_animationnode.md)s.**

## Description

Simple state machine for cases which don't require a more advanced [AnimationNodeStateMachine](class_animationnodestatemachine.md). Animations can be connected to the inputs and transition times can be specified.
		After setting the request and changing the animation playback, the transition node automatically clears the request on the next process frame by setting its `transition_request` value to empty.
		**Note:** When using a cross-fade, `current_state` and `current_index` change to the next state immediately after the cross-fade begins.
		

```gdscript
# Play child animation connected to "state_2" port.
		animation_tree.set("parameters/Transition/transition_request", "state_2")
		# Alternative syntax (same result as above).
		animation_tree["parameters/Transition/transition_request"] = "state_2"

		# Get current state name (read-only).
		animation_tree.get("parameters/Transition/current_state")
		# Alternative syntax (same result as above).
		animation_tree["parameters/Transition/current_state"]

		# Get current state index (read-only).
		animation_tree.get("parameters/Transition/current_index")
		# Alternative syntax (same result as above).
		animation_tree["parameters/Transition/current_index"]
```

		
```csharp
// Play child animation connected to "state_2" port.
		animationTree.Set("parameters/Transition/transition_request", "state_2");

		// Get current state name (read-only).
		animationTree.Get("parameters/Transition/current_state");

		// Get current state index (read-only).
		animationTree.Get("parameters/Transition/current_index");
```

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `allow_transition_to_self` | `false` |
| [int](class_int.md) | `input_count` | `0` |
| [Curve](class_curve.md) | `xfade_curve` | `—` |
| [float](class_float.md) | `xfade_time` | `0.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `is_input_loop_broken_at_end(input: int) const` |
| [bool](class_bool.md) | `is_input_reset(input: int) const` |
| [bool](class_bool.md) | `is_input_set_as_auto_advance(input: int) const` |
| `void` | `set_input_as_auto_advance(input: int, enable: bool)` |
| `void` | `set_input_break_loop_at_end(input: int, enable: bool)` |
| `void` | `set_input_reset(input: int, enable: bool)` |

## Property Descriptions

### `allow_transition_to_self` (`bool`)

If `true`, allows transition to the self state. When the reset option is enabled in input, the animation is restarted. If `false`, nothing happens on the transition to the self state.

### `input_count` (`int`)

The number of enabled input ports for this animation node.

### `xfade_curve` (`Curve`)

Determines how cross-fading between animations is eased. If empty, the transition will be linear. Should be a unit [Curve](class_curve.md).

### `xfade_time` (`float`)

Cross-fading time (in seconds) between each animation connected to the inputs.
			**Note:** [AnimationNodeTransition](class_animationnodetransition.md) transitions the current state immediately after the start of the fading. The precise remaining time can only be inferred from the main animation. When [AnimationNodeOutput](class_animationnodeoutput.md) is considered as the most upstream, so the `xfade_time` is not scaled depending on the downstream delta. See also `AnimationNodeOneShot.fadeout_time`.

## Method Descriptions

### `is_input_loop_broken_at_end(input: int) const`

Returns whether the animation breaks the loop at the end of the loop cycle for transition.

### `is_input_reset(input: int) const`

Returns whether the animation restarts when the animation transitions from the other animation.

### `is_input_set_as_auto_advance(input: int) const`

Returns `true` if auto-advance is enabled for the given `input` index.

### `set_input_as_auto_advance(input: int, enable: bool)`

Enables or disables auto-advance for the given `input` index. If enabled, state changes to the next input after playing the animation once. If enabled for the last input state, it loops to the first.

### `set_input_break_loop_at_end(input: int, enable: bool)`

If `true`, breaks the loop at the end of the loop cycle for transition, even if the animation is looping.

### `set_input_reset(input: int, enable: bool)`

If `true`, the destination animation is restarted when the animation transitions.

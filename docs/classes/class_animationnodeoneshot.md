# AnimationNodeOneShot

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AnimationNodeSync](class_animationnodesync.md)

**Plays an animation once in an [AnimationNodeBlendTree](class_animationnodeblendtree.md).**

## Description

A resource to add to an [AnimationNodeBlendTree](class_animationnodeblendtree.md). This animation node will execute a sub-animation and return once it finishes. Blend times for fading in and out can be customized, as well as filters.
		After setting the request and changing the animation playback, the one-shot node automatically clears the request on the next process frame by setting its `request` value to `ONE_SHOT_REQUEST_NONE`.
		

```gdscript
# Play child animation connected to "shot" port.
		animation_tree.set("parameters/OneShot/request", AnimationNodeOneShot.ONE_SHOT_REQUEST_FIRE)
		# Alternative syntax (same result as above).
		animation_tree["parameters/OneShot/request"] = AnimationNodeOneShot.ONE_SHOT_REQUEST_FIRE

		# Abort child animation connected to "shot" port.
		animation_tree.set("parameters/OneShot/request", AnimationNodeOneShot.ONE_SHOT_REQUEST_ABORT)
		# Alternative syntax (same result as above).
		animation_tree["parameters/OneShot/request"] = AnimationNodeOneShot.ONE_SHOT_REQUEST_ABORT

		# Abort child animation with fading out connected to "shot" port.
		animation_tree.set("parameters/OneShot/request", AnimationNodeOneShot.ONE_SHOT_REQUEST_FADE_OUT)
		# Alternative syntax (same result as above).
		animation_tree["parameters/OneShot/request"] = AnimationNodeOneShot.ONE_SHOT_REQUEST_FADE_OUT

		# Get current state (read-only).
		animation_tree.get("parameters/OneShot/active")
		# Alternative syntax (same result as above).
		animation_tree["parameters/OneShot/active"]

		# Get current internal state (read-only).
		animation_tree.get("parameters/OneShot/internal_active")
		# Alternative syntax (same result as above).
		animation_tree["parameters/OneShot/internal_active"]
```

		
```csharp
// Play child animation connected to "shot" port.
		animationTree.Set("parameters/OneShot/request", (int)AnimationNodeOneShot.OneShotRequest.Fire);

		// Abort child animation connected to "shot" port.
		animationTree.Set("parameters/OneShot/request", (int)AnimationNodeOneShot.OneShotRequest.Abort);

		// Abort child animation with fading out connected to "shot" port.
		animationTree.Set("parameters/OneShot/request", (int)AnimationNodeOneShot.OneShotRequest.FadeOut);

		// Get current state (read-only).
		animationTree.Get("parameters/OneShot/active");

		// Get current internal state (read-only).
		animationTree.Get("parameters/OneShot/internal_active");
```

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `abort_on_reset` | `false` |
| [bool](class_bool.md) | `autorestart` | `false` |
| [float](class_float.md) | `autorestart_delay` | `1.0` |
| [float](class_float.md) | `autorestart_random_delay` | `0.0` |
| [bool](class_bool.md) | `break_loop_at_end` | `false` |
| [Curve](class_curve.md) | `fadein_curve` | `—` |
| [float](class_float.md) | `fadein_time` | `0.0` |
| [Curve](class_curve.md) | `fadeout_curve` | `—` |
| [float](class_float.md) | `fadeout_time` | `0.0` |
| [int](class_int.md) | `mix_mode` | `0` |

## Enumerations & Constants

- [OneShotRequest] `ONE_SHOT_REQUEST_NONE = 0` — The default state of the request. Nothing is done.
- [OneShotRequest] `ONE_SHOT_REQUEST_FIRE = 1` — The request to play the animation connected to "shot" port.
- [OneShotRequest] `ONE_SHOT_REQUEST_ABORT = 2` — The request to stop the animation connected to "shot" port.
- [OneShotRequest] `ONE_SHOT_REQUEST_FADE_OUT = 3` — The request to fade out the animation connected to "shot" port.
- [MixMode] `MIX_MODE_BLEND = 0` — Blends two animations. See also [AnimationNodeBlend2](class_animationnodeblend2.md).
- [MixMode] `MIX_MODE_ADD = 1` — Blends two animations additively. See also [AnimationNodeAdd2](class_animationnodeadd2.md).

## Property Descriptions

### `abort_on_reset` (`bool`)

If `true`, the sub-animation will abort if resumed with a reset after a prior interruption.

### `autorestart` (`bool`)

If `true`, the sub-animation will restart automatically after finishing.
			In other words, to start auto restarting, the animation must be played once with the `ONE_SHOT_REQUEST_FIRE` request. The `ONE_SHOT_REQUEST_ABORT` request stops the auto restarting, but it does not disable the `autorestart` itself. So, the `ONE_SHOT_REQUEST_FIRE` request will start auto restarting again.

### `autorestart_delay` (`float`)

The delay after which the automatic restart is triggered, in seconds.

### `autorestart_random_delay` (`float`)

If `autorestart` is `true`, a random additional delay (in seconds) between 0 and this value will be added to `autorestart_delay`.

### `break_loop_at_end` (`bool`)

If `true`, breaks the loop at the end of the loop cycle for transition, even if the animation is looping.

### `fadein_curve` (`Curve`)

Determines how cross-fading between animations is eased. If empty, the transition will be linear. Should be a unit [Curve](class_curve.md).

### `fadein_time` (`float`)

The fade-in duration. For example, setting this to `1.0` for a 5 second length animation will produce a cross-fade that starts at 0 second and ends at 1 second during the animation.
			**Note:** [AnimationNodeOneShot](class_animationnodeoneshot.md) transitions the current state after the fading has finished.

### `fadeout_curve` (`Curve`)

Determines how cross-fading between animations is eased. If empty, the transition will be linear. Should be a unit [Curve](class_curve.md).

### `fadeout_time` (`float`)

The fade-out duration. For example, setting this to `1.0` for a 5 second length animation will produce a cross-fade that starts at 4 second and ends at 5 second during the animation.
			**Note:** [AnimationNodeOneShot](class_animationnodeoneshot.md) transitions the current state after the fading has finished.

### `mix_mode` (`int`)

The blend type.

# Tween

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Lightweight object used for general-purpose animation via script, using [Tweener](class_tweener.md)s.**

## Description

Tweens are mostly useful for animations requiring a numerical property to be interpolated over a range of values. The name *tween* comes from *in-betweening*, an animation technique where you specify *keyframes* and the computer interpolates the frames that appear between them. Animating something with a [Tween](class_tween.md) is called tweening.
		[Tween](class_tween.md) is more suited than [AnimationPlayer](class_animationplayer.md) for animations where you don't know the final values in advance. For example, interpolating a dynamically-chosen camera zoom value is best done with a [Tween](class_tween.md); it would be difficult to do the same thing with an [AnimationPlayer](class_animationplayer.md) node. Tweens are also more light-weight than [AnimationPlayer](class_animationplayer.md), so they are very much suited for simple animations or general tasks that don't require visual tweaking provided by the editor. They can be used in a "fire-and-forget" manner for some logic that normally would be done by code. You can e.g. make something shoot periodically by using a looped [CallbackTweener](class_callbacktweener.md) with a delay.
		A [Tween](class_tween.md) can be created by using either `SceneTree.create_tween` or `Node.create_tween`. [Tween](class_tween.md)s created manually (i.e. by using `Tween.new()`) are invalid and can't be used for tweening values.
		A tween animation is created by adding [Tweener](class_tweener.md)s to the [Tween](class_tween.md) object, using `tween_property`, `tween_interval`, `tween_callback`, `tween_method`, `tween_subtween`, or `tween_await`:
		

```gdscript
var tween = get_tree().create_tween()
		tween.tween_property($Sprite, "modulate", Color.RED, 1.0)
		tween.tween_property($Sprite, "scale", Vector2(), 1.0)
		tween.tween_callback($Sprite.queue_free)
```

		
```csharp
Tween tween = GetTree().CreateTween();
		tween.TweenProperty(GetNode("Sprite"), "modulate", Colors.Red, 1.0f);
		tween.TweenProperty(GetNode("Sprite"), "scale", Vector2.Zero, 1.0f);
		tween.TweenCallback(Callable.From(GetNode("Sprite").QueueFree));
```

		This sequence will make the `$Sprite` node turn red, then shrink, before finally calling `Node.queue_free` to free the sprite. [Tweener](class_tweener.md)s are executed one after another by default. This behavior can be changed using `parallel` and `set_parallel`.
		When a [Tweener](class_tweener.md) is created with one of the `tween_*` methods, a chained method call can be used to tweak the properties of this [Tweener](class_tweener.md). For example, if you want to set a different transition type in the above example, you can use `set_trans`:
		

```gdscript
var tween = get_tree().create_tween()
		tween.tween_property($Sprite, "modulate", Color.RED, 1.0).set_trans(Tween.TRANS_SINE)
		tween.tween_property($Sprite, "scale", Vector2(), 1.0).set_trans(Tween.TRANS_BOUNCE)
		tween.tween_callback($Sprite.queue_free)
```

		
```csharp
Tween tween = GetTree().CreateTween();
		tween.TweenProperty(GetNode("Sprite"), "modulate", Colors.Red, 1.0f).SetTrans(Tween.TransitionType.Sine);
		tween.TweenProperty(GetNode("Sprite"), "scale", Vector2.Zero, 1.0f).SetTrans(Tween.TransitionType.Bounce);
		tween.TweenCallback(Callable.From(GetNode("Sprite").QueueFree));
```

		Most of the [Tween](class_tween.md) methods can be chained this way too. In the following example the [Tween](class_tween.md) is bound to the running script's node and a default transition is set for its [Tweener](class_tweener.md)s:
		

```gdscript
var tween = get_tree().create_tween().bind_node(self).set_trans(Tween.TRANS_ELASTIC)
		tween.tween_property($Sprite, "modulate", Color.RED, 1.0)
		tween.tween_property($Sprite, "scale", Vector2(), 1.0)
		tween.tween_callback($Sprite.queue_free)
```

		
```csharp
var tween = GetTree().CreateTween().BindNode(this).SetTrans(Tween.TransitionType.Elastic);
		tween.TweenProperty(GetNode("Sprite"), "modulate", Colors.Red, 1.0f);
		tween.TweenProperty(GetNode("Sprite"), "scale", Vector2.Zero, 1.0f);
		tween.TweenCallback(Callable.From(GetNode("Sprite").QueueFree));
```

		Another interesting use for [Tween](class_tween.md)s is animating arbitrary sets of objects:
		

```gdscript
var tween = create_tween()
		for sprite in get_children():
			tween.tween_property(sprite, "position", Vector2(0, 0), 1.0)
```

		
```csharp
Tween tween = CreateTween();
		foreach (Node sprite in GetChildren())
			tween.TweenProperty(sprite, "position", Vector2.Zero, 1.0f);
```

		In the example above, all children of a node are moved one after another to position `(0, 0)`.
		You should avoid using more than one [Tween](class_tween.md) per object's property. If two or more tweens animate one property at the same time, the last one created will take priority and assign the final value. If you want to interrupt and restart an animation, consider assigning the [Tween](class_tween.md) to a variable:
		

```gdscript
var tween
		func animate():
			if tween:
				tween.kill() # Abort the previous animation.
			tween = create_tween()
```

		
```csharp
private Tween _tween;

		public void Animate()
		{
			if (_tween != null)
				_tween.Kill(); // Abort the previous animation
			_tween = CreateTween();
		}
```

		Some [Tweener](class_tweener.md)s use transitions and eases. The first accepts a `TransitionType` constant, and refers to the way the timing of the animation is handled (see [easings.net](https://easings.net/) for some examples). The second accepts an `EaseType` constant, and controls where the `trans_type` is applied to the interpolation (in the beginning, the end, or both). If you don't know which transition and easing to pick, you can try different `TransitionType` constants with `EASE_IN_OUT`, and use the one that looks best.
		[Tween easing and transition types cheatsheet](https://raw.githubusercontent.com/godotengine/godot-docs/master/img/tween_cheatsheet.webp)
		**Note:** Tweens are not designed to be reused and trying to do so results in an undefined behavior. Create a new Tween for each animation and every time you replay an animation from start. Keep in mind that Tweens start immediately, so only create a Tween when you want to start animating.
		**Note:** The tween is processed after all of the nodes in the current frame, i.e. node's `Node._process` method would be called before the tween (or `Node._physics_process` depending on the value passed to `set_process_mode`).

## Methods

| Return | Signature |
| :--- | :--- |
| [Tween](class_tween.md) | `bind_node(node: Node)` |
| [Tween](class_tween.md) | `chain()` |
| [bool](class_bool.md) | `custom_step(delta: float)` |
| [int](class_int.md) | `get_loops_left() const` |
| [float](class_float.md) | `get_total_elapsed_time() const` |
| [bool](class_bool.md) | `has_tweeners() const` |
| [Variant](class_variant.md) | `interpolate_value(initial_value: Variant, delta_value: Variant, elapsed_time: float, duration: float, trans_type: int, ease_type: int) static` |
| [bool](class_bool.md) | `is_running()` |
| [bool](class_bool.md) | `is_valid()` |
| `void` | `kill()` |
| [Tween](class_tween.md) | `parallel()` |
| `void` | `pause()` |
| `void` | `play()` |
| [Tween](class_tween.md) | `set_ease(ease: int)` |
| [Tween](class_tween.md) | `set_ignore_time_scale(ignore: bool = true)` |
| [Tween](class_tween.md) | `set_loops(loops: int = 0)` |
| [Tween](class_tween.md) | `set_parallel(parallel: bool = true)` |
| [Tween](class_tween.md) | `set_pause_mode(mode: int)` |
| [Tween](class_tween.md) | `set_process_mode(mode: int)` |
| [Tween](class_tween.md) | `set_speed_scale(speed: float)` |
| [Tween](class_tween.md) | `set_trans(trans: int)` |
| `void` | `stop()` |
| [AwaitTweener](class_awaittweener.md) | `tween_await(signal: Signal)` |
| [CallbackTweener](class_callbacktweener.md) | `tween_callback(callback: Callable)` |
| [IntervalTweener](class_intervaltweener.md) | `tween_interval(time: float)` |
| [MethodTweener](class_methodtweener.md) | `tween_method(method: Callable, from: Variant, to: Variant, duration: float)` |
| [PropertyTweener](class_propertytweener.md) | `tween_property(object: Object, property: NodePath, final_val: Variant, duration: float)` |
| [SubtweenTweener](class_subtweentweener.md) | `tween_subtween(subtween: Tween)` |

## Signals

- **`finished()`** — Emitted when the [Tween](class_tween.md) has finished all tweening. Never emitted when the [Tween](class_tween.md) is set to infinite looping (see `set_loops`).
- **`loop_finished(loop_count: int)`** — Emitted when a full loop is complete (see `set_loops`), providing the loop index. This signal is not emitted after the final loop, use `finished` instead for this case.
- **`step_finished(idx: int)`** — Emitted when one step of the [Tween](class_tween.md) is complete, providing the step index. One step is either a single [Tweener](class_tweener.md) or a group of [Tweener](class_tweener.md)s running in parallel.

## Enumerations & Constants

- [TweenProcessMode] `TWEEN_PROCESS_PHYSICS = 0` — The [Tween](class_tween.md) updates after each physics frame (see `Node._physics_process`).
- [TweenProcessMode] `TWEEN_PROCESS_IDLE = 1` — The [Tween](class_tween.md) updates after each process frame (see `Node._process`).
- [TweenPauseMode] `TWEEN_PAUSE_BOUND = 0` — If the [Tween](class_tween.md) has a bound node, it will process when that node can process (see `Node.process_mode`). Otherwise it's the same as `TWEEN_PAUSE_STOP`.
- [TweenPauseMode] `TWEEN_PAUSE_STOP = 1` — If [SceneTree](class_scenetree.md) is paused, the [Tween](class_tween.md) will also pause.
- [TweenPauseMode] `TWEEN_PAUSE_PROCESS = 2` — The [Tween](class_tween.md) will process regardless of whether [SceneTree](class_scenetree.md) is paused.
- [TransitionType] `TRANS_LINEAR = 0` — The animation is interpolated linearly.
- [TransitionType] `TRANS_SINE = 1` — The animation is interpolated using a sine function.
- [TransitionType] `TRANS_QUINT = 2` — The animation is interpolated with a quintic (to the power of 5) function.
- [TransitionType] `TRANS_QUART = 3` — The animation is interpolated with a quartic (to the power of 4) function.
- [TransitionType] `TRANS_QUAD = 4` — The animation is interpolated with a quadratic (to the power of 2) function.
- [TransitionType] `TRANS_EXPO = 5` — The animation is interpolated with an exponential (to the power of x) function.
- [TransitionType] `TRANS_ELASTIC = 6` — The animation is interpolated with elasticity, wiggling around the edges.
- [TransitionType] `TRANS_CUBIC = 7` — The animation is interpolated with a cubic (to the power of 3) function.
- [TransitionType] `TRANS_CIRC = 8` — The animation is interpolated with a function using square roots.
- [TransitionType] `TRANS_BOUNCE = 9` — The animation is interpolated by bouncing at the end.
- [TransitionType] `TRANS_BACK = 10` — The animation is interpolated backing out at ends.
- [TransitionType] `TRANS_SPRING = 11` — The animation is interpolated like a spring towards the end.
- [EaseType] `EASE_IN = 0` — The interpolation starts slowly and speeds up towards the end.
- [EaseType] `EASE_OUT = 1` — The interpolation starts quickly and slows down towards the end.
- [EaseType] `EASE_IN_OUT = 2` — A combination of `EASE_IN` and `EASE_OUT`. The interpolation is slowest at both ends.
- [EaseType] `EASE_OUT_IN = 3` — A combination of `EASE_IN` and `EASE_OUT`. The interpolation is fastest at both ends.

## Method Descriptions

### `bind_node(node: Node)`

Binds this [Tween](class_tween.md) with the given `node`. [Tween](class_tween.md)s are processed directly by the [SceneTree](class_scenetree.md), so they run independently of the animated nodes. When you bind a [Node](class_node.md) with the [Tween](class_tween.md), the [Tween](class_tween.md) will halt the animation when the object is not inside tree and the [Tween](class_tween.md) will be automatically killed when the bound object is freed. Also `TWEEN_PAUSE_BOUND` will make the pausing behavior dependent on the bound node.
				For a shorter way to create and bind a [Tween](class_tween.md), you can use `Node.create_tween`.

### `chain()`

Used to chain two [Tweener](class_tweener.md)s after `set_parallel` is called with `true`.
				

```gdscript
var tween = create_tween().set_parallel(true)
				tween.tween_property(...)
				tween.tween_property(...) # Will run parallelly with above.
				tween.chain().tween_property(...) # Will run after two above are finished.
```

				
```csharp
Tween tween = CreateTween().SetParallel(true);
				tween.TweenProperty(...);
				tween.TweenProperty(...); // Will run parallelly with above.
				tween.Chain().TweenProperty(...); // Will run after two above are finished.
```

### `custom_step(delta: float)`

Processes the [Tween](class_tween.md) by the given `delta` value, in seconds. This is mostly useful for manual control when the [Tween](class_tween.md) is paused. It can also be used to end the [Tween](class_tween.md) animation immediately, by setting `delta` longer than the whole duration of the [Tween](class_tween.md) animation.
				Returns `true` if the [Tween](class_tween.md) still has [Tweener](class_tweener.md)s that haven't finished.

### `get_loops_left() const`

Returns the number of remaining loops for this [Tween](class_tween.md) (see `set_loops`). A return value of `-1` indicates an infinitely looping [Tween](class_tween.md), and a return value of `0` indicates that the [Tween](class_tween.md) has already finished.

### `get_total_elapsed_time() const`

Returns the total time in seconds the [Tween](class_tween.md) has been animating (i.e. the time since it started, not counting pauses etc.). The time is affected by `set_speed_scale`, and `stop` will reset it to `0`.
				**Note:** As it results from accumulating frame deltas, the time returned after the [Tween](class_tween.md) has finished animating will be slightly greater than the actual [Tween](class_tween.md) duration.

### `has_tweeners() const`

Returns `true` if any [Tweener](class_tweener.md) has been added to the [Tween](class_tween.md) and the [Tween](class_tween.md) is valid. Useful when tweeners are added dynamically and the tween can end up empty. Killing an empty tween before it starts will prevent errors.

### `interpolate_value(initial_value: Variant, delta_value: Variant, elapsed_time: float, duration: float, trans_type: int, ease_type: int) static`

This method can be used for manual interpolation of a value, when you don't want [Tween](class_tween.md) to do animating for you. It's similar to `@GlobalScope.lerp`, but with support for custom transition and easing.
				`initial_value` is the starting value of the interpolation.
				`delta_value` is the change of the value in the interpolation, i.e. it's equal to `final_value - initial_value`.
				`elapsed_time` is the time in seconds that passed after the interpolation started and it's used to control the position of the interpolation. E.g. when it's equal to half of the `duration`, the interpolated value will be halfway between initial and final values. This value can also be greater than `duration` or lower than 0, which will extrapolate the value.
				`duration` is the total time of the interpolation.
				**Note:** If `duration` is equal to `0`, the method will always return the final value, regardless of `elapsed_time` provided.

### `is_running()`

Returns whether the [Tween](class_tween.md) is currently running, i.e. it wasn't paused and it's not finished.

### `is_valid()`

Returns whether the [Tween](class_tween.md) is valid. A valid [Tween](class_tween.md) is a [Tween](class_tween.md) contained by the scene tree (i.e. the array from `SceneTree.get_processed_tweens` will contain this [Tween](class_tween.md)). A [Tween](class_tween.md) might become invalid when it has finished tweening, is killed, or when created with `Tween.new()`. Invalid [Tween](class_tween.md)s can't have [Tweener](class_tweener.md)s appended.

### `kill()`

Aborts all tweening operations and invalidates the [Tween](class_tween.md).

### `parallel()`

Makes the next [Tweener](class_tweener.md) run parallelly to the previous one.
				

```gdscript
var tween = create_tween()
				tween.tween_property(...)
				tween.parallel().tween_property(...)
				tween.parallel().tween_property(...)
```

				
```csharp
Tween tween = CreateTween();
				tween.TweenProperty(...);
				tween.Parallel().TweenProperty(...);
				tween.Parallel().TweenProperty(...);
```

				All [Tweener](class_tweener.md)s in the example will run at the same time.
				You can make the [Tween](class_tween.md) parallel by default by using `set_parallel`.

### `pause()`

Pauses the tweening. The animation can be resumed by using `play`.
				**Note:** If a Tween is paused and not bound to any node, it will exist indefinitely until manually started or invalidated. If you lose a reference to such Tween, you can retrieve it using `SceneTree.get_processed_tweens`.

### `play()`

Resumes a paused or stopped [Tween](class_tween.md).

### `set_ease(ease: int)`

Sets the default ease type for [PropertyTweener](class_propertytweener.md)s and [MethodTweener](class_methodtweener.md)s appended after this method.
				Before this method is called, the default ease type is `EASE_IN_OUT`.
				

```gdscript
var tween = create_tween()
				tween.tween_property(self, "position", Vector2(300, 0), 0.5) # Uses EASE_IN_OUT.
				tween.set_ease(Tween.EASE_IN)
				tween.tween_property(self, "rotation_degrees", 45.0, 0.5) # Uses EASE_IN.
```

				
```csharp
Tween tween = CreateTween();
				tween.TweenProperty(this, "position", new Vector2(300, 0), 0.5); // Uses EaseType.InOut.
				tween.SetEase(Tween.EaseType.In);
				tween.TweenProperty(this, "rotation_degrees", 45.0, 0.5); // Uses EaseType.In.
```

### `set_ignore_time_scale(ignore: bool = true)`

If `ignore` is `true`, the tween will ignore `Engine.time_scale` and update with the real, elapsed time. This affects all [Tweener](class_tweener.md)s and their delays. Default value is `false`.

### `set_loops(loops: int = 0)`

Sets the number of times the tweening sequence will be repeated, i.e. `set_loops(2)` will run the animation twice.
				Calling this method without arguments will make the [Tween](class_tween.md) run infinitely, until either it is killed with `kill`, the [Tween](class_tween.md)'s bound node is freed, or all the animated objects have been freed (which makes further animation impossible).
				**Warning:** Make sure to always add some duration/delay when using infinite loops. To prevent the game freezing, 0-duration looped animations (e.g. a single [CallbackTweener](class_callbacktweener.md) with no delay) are stopped after a small number of loops, which may produce unexpected results. If a [Tween](class_tween.md)'s lifetime depends on some node, always use `bind_node`.

### `set_parallel(parallel: bool = true)`

If `parallel` is `true`, the [Tweener](class_tweener.md)s appended after this method will by default run simultaneously, as opposed to sequentially.
				**Note:** Just like with `parallel`, the tweener added right before this method will also be part of the parallel step.
				
tween.tween_property(self, "position", Vector2(300, 0), 0.5)
				tween.set_parallel()
				tween.tween_property(self, "modulate", Color.GREEN, 0.5) # Runs together with the position tweener.

### `set_pause_mode(mode: int)`

Determines the behavior of the [Tween](class_tween.md) when the [SceneTree](class_scenetree.md) is paused.
				Default value is `TWEEN_PAUSE_BOUND`.

### `set_process_mode(mode: int)`

Determines whether the [Tween](class_tween.md) should run after process frames (see `Node._process`) or physics frames (see `Node._physics_process`).
				Default value is `TWEEN_PROCESS_IDLE`.

### `set_speed_scale(speed: float)`

Scales the speed of tweening. This affects all [Tweener](class_tweener.md)s and their delays.

### `set_trans(trans: int)`

Sets the default transition type for [PropertyTweener](class_propertytweener.md)s and [MethodTweener](class_methodtweener.md)s appended after this method.
				Before this method is called, the default transition type is `TRANS_LINEAR`.
				
var tween = create_tween()
				tween.tween_property(self, "position", Vector2(300, 0), 0.5) # Uses TRANS_LINEAR.
				tween.set_trans(Tween.TRANS_SINE)
				tween.tween_property(self, "rotation_degrees", 45.0, 0.5) # Uses TRANS_SINE.

### `stop()`

Stops the tweening and resets the [Tween](class_tween.md) to its initial state. This will not remove any appended [Tweener](class_tweener.md)s.
				**Note:** This does *not* reset targets of [PropertyTweener](class_propertytweener.md)s to their values when the [Tween](class_tween.md) first started.
				
var tween = create_tween()

				# Will move from 0 to 500 over 1 second.
				position.x = 0.0
				tween.tween_property(self, "position:x", 500, 1.0)

				# Will be at (about) 250 when the timer finishes.
				await get_tree().create_timer(0.5).timeout

				# Will now move from (about) 250 to 500 over 1 second,
				# thus at half the speed as before.
				tween.stop()
				tween.play()

				**Note:** If a Tween is stopped and not bound to any node, it will exist indefinitely until manually started or invalidated. If you lose a reference to such Tween, you can retrieve it using `SceneTree.get_processed_tweens`.

### `tween_await(signal: Signal)`

Creates and appends an [AwaitTweener](class_awaittweener.md). This method can be used to await a signal to be emitted and create asynchronous animations or cutscenes.
				The animation will not progress to the next step until the awaited signal is emitted or the connection becomes invalid (e.g. as a result of freeing the target object). If you know that the emission may not happen, use `AwaitTweener.set_timeout`.
				**Note:** The awaited signal should be emitted during the step when [AwaitTweener](class_awaittweener.md) is active.
				**Example:** An object launches itself and explodes upon collision or after 4 seconds.
				
var tween = create_tween()
				tween.tween_callback(launch)
				tween.tween_await(collided).set_timeout(4.0)
				tween.tween_callback(explode)

				**Example:** A character walks to a specific point, says some lines and walks back when the player closes the message box.
				
var tween = create_tween()
				tween.tween_callback(walk_to.bind(600.0))
				tween.tween_await(destination_reached)
				tween.tween_callback(say_dialogue.bind("Good day, sir!"))
				tween.tween_await(dialogue_closed)
				tween.tween_callback(walk_to.bind(0.0))

				**Note:** If you are awaiting a signal from a callback called in the same [Tween](class_tween.md), make sure the signal is emitted *after* the await starts. If it can't be reasonably guaranteed, you can await and emit in the same step:
				
var tween = create_tween()
				tween.tween_await(signal)
				tween.parallel().tween_callback(method_that_emits_signal)

### `tween_callback(callback: Callable)`

Creates and appends a [CallbackTweener](class_callbacktweener.md). This method can be used to call an arbitrary method in any object. Use `Callable.bind` to bind additional arguments for the call.
				**Example:** Object that keeps shooting every 1 second:
				

```gdscript
var tween = get_tree().create_tween().set_loops()
				tween.tween_callback(shoot).set_delay(1.0)
```

				
```csharp
Tween tween = GetTree().CreateTween().SetLoops();
				tween.TweenCallback(Callable.From(Shoot)).SetDelay(1.0f);
```

				**Example:** Turning a sprite red and then blue, with 2 second delay:
				

```gdscript
var tween = get_tree().create_tween()
				tween.tween_callback($Sprite.set_modulate.bind(Color.RED)).set_delay(2)
				tween.tween_callback($Sprite.set_modulate.bind(Color.BLUE)).set_delay(2)
```

				
```csharp
Tween tween = GetTree().CreateTween();
				Sprite2D sprite = GetNode<Sprite2D>("Sprite");
				tween.TweenCallback(Callable.From(() => sprite.Modulate = Colors.Red)).SetDelay(2.0f);
				tween.TweenCallback(Callable.From(() => sprite.Modulate = Colors.Blue)).SetDelay(2.0f);
```

### `tween_interval(time: float)`

Creates and appends an [IntervalTweener](class_intervaltweener.md). This method can be used to create delays in the tween animation, as an alternative to using the delay in other [Tweener](class_tweener.md)s, or when there's no animation (in which case the [Tween](class_tween.md) acts as a timer). `time` is the length of the interval, in seconds.
				**Example:** Creating an interval in code execution:
				

```gdscript
# ... some code
				await create_tween().tween_interval(2).finished
				# ... more code
```

				
```csharp
// ... some code
				await ToSignal(CreateTween().TweenInterval(2.0f), Tween.SignalName.Finished);
				// ... more code
```

				**Example:** Creating an object that moves back and forth and jumps every few seconds:
				

```gdscript
var tween = create_tween().set_loops()
				tween.tween_property($Sprite, "position:x", 200.0, 1.0).as_relative()
				tween.tween_callback(jump)
				tween.tween_interval(2)
				tween.tween_property($Sprite, "position:x", -200.0, 1.0).as_relative()
				tween.tween_callback(jump)
				tween.tween_interval(2)
```

				
```csharp
Tween tween = CreateTween().SetLoops();
				tween.TweenProperty(GetNode("Sprite"), "position:x", 200.0f, 1.0f).AsRelative();
				tween.TweenCallback(Callable.From(Jump));
				tween.TweenInterval(2.0f);
				tween.TweenProperty(GetNode("Sprite"), "position:x", -200.0f, 1.0f).AsRelative();
				tween.TweenCallback(Callable.From(Jump));
				tween.TweenInterval(2.0f);
```

### `tween_method(method: Callable, from: Variant, to: Variant, duration: float)`

Creates and appends a [MethodTweener](class_methodtweener.md). This method is similar to a combination of `tween_callback` and `tween_property`. It calls a method over time with a tweened value provided as an argument. The value is tweened between `from` and `to` over the time specified by `duration`, in seconds. Use `Callable.bind` to bind additional arguments for the call. You can use `MethodTweener.set_ease` and `MethodTweener.set_trans` to tweak the easing and transition of the value or `MethodTweener.set_delay` to delay the tweening.
				**Example:** Making a 3D object look from one point to another point:
				

```gdscript
var tween = create_tween()
				tween.tween_method(look_at.bind(Vector3.UP), Vector3(-1, 0, -1), Vector3(1, 0, -1), 1.0) # The look_at() method takes up vector as second argument.
```

				
```csharp
Tween tween = CreateTween();
				tween.TweenMethod(Callable.From((Vector3 target) => LookAt(target, Vector3.Up)), new Vector3(-1.0f, 0.0f, -1.0f), new Vector3(1.0f, 0.0f, -1.0f), 1.0f); // Use lambdas to bind additional arguments for the call.
```

				**Example:** Setting the text of a [Label](class_label.md), using an intermediate method and after a delay:
				

```gdscript
func _ready():
					var tween = create_tween()
					tween.tween_method(set_label_text, 0, 10, 1.0).set_delay(1.0)

				func set_label_text(value: int):
					$Label.text = "Counting " + str(value)
```

				
```csharp
public override void _Ready()
				{
					base._Ready();

					Tween tween = CreateTween();
					tween.TweenMethod(Callable.From<int>(SetLabelText), 0.0f, 10.0f, 1.0f).SetDelay(1.0f);
				}

				private void SetLabelText(int value)
				{
					GetNode<Label>("Label").Text = $"Counting {value}";
				}
```

### `tween_property(object: Object, property: NodePath, final_val: Variant, duration: float)`

Creates and appends a [PropertyTweener](class_propertytweener.md). This method tweens a `property` of an `object` between an initial value and `final_val` in a span of time equal to `duration`, in seconds. The initial value by default is the property's value at the time the tweening of the [PropertyTweener](class_propertytweener.md) starts.
				

```gdscript
var tween = create_tween()
				tween.tween_property($Sprite, "position", Vector2(100, 200), 1.0)
				tween.tween_property($Sprite, "position", Vector2(200, 300), 1.0)
```

				
```csharp
Tween tween = CreateTween();
				tween.TweenProperty(GetNode("Sprite"), "position", new Vector2(100.0f, 200.0f), 1.0f);
				tween.TweenProperty(GetNode("Sprite"), "position", new Vector2(200.0f, 300.0f), 1.0f);
```

				will move the sprite to position (100, 200) and then to (200, 300). If you use `PropertyTweener.from` or `PropertyTweener.from_current`, the starting position will be overwritten by the given value instead. See other methods in [PropertyTweener](class_propertytweener.md) to see how the tweening can be tweaked further.
				**Note:** You can find the correct property name by hovering over the property in the Inspector. You can also provide the components of a property directly by using `"property:component"` (eg. `position:x`), where it would only apply to that particular component.
				**Example:** Moving an object twice from the same position, with different transition types:
				

```gdscript
var tween = create_tween()
				tween.tween_property($Sprite, "position", Vector2.RIGHT * 300, 1.0).as_relative().set_trans(Tween.TRANS_SINE)
				tween.tween_property($Sprite, "position", Vector2.RIGHT * 300, 1.0).as_relative().from_current().set_trans(Tween.TRANS_EXPO)
```

				
```csharp
Tween tween = CreateTween();
				tween.TweenProperty(GetNode("Sprite"), "position", Vector2.Right * 300.0f, 1.0f).AsRelative().SetTrans(Tween.TransitionType.Sine);
				tween.TweenProperty(GetNode("Sprite"), "position", Vector2.Right * 300.0f, 1.0f).AsRelative().FromCurrent().SetTrans(Tween.TransitionType.Expo);
```

### `tween_subtween(subtween: Tween)`

Creates and appends a [SubtweenTweener](class_subtweentweener.md). This method can be used to nest `subtween` within this [Tween](class_tween.md), allowing for the creation of more complex and composable sequences.
				
# Subtween will rotate the object.
				var subtween = create_tween()
				subtween.tween_property(self, "rotation_degrees", 45.0, 1.0)
				subtween.tween_property(self, "rotation_degrees", 0.0, 1.0)

				# Parent tween will execute the subtween as one of its steps.
				var tween = create_tween()
				tween.tween_property(self, "position:x", 500, 3.0)
				tween.tween_subtween(subtween)
				tween.tween_property(self, "position:x", 300, 2.0)

				**Note:** The methods `pause`, `stop`, and `set_loops` can cause the parent [Tween](class_tween.md) to get stuck on the subtween step; see the documentation for those methods for more information.
				**Note:** The pause and process modes set by `set_pause_mode` and `set_process_mode` on `subtween` will be overridden by the parent [Tween](class_tween.md)'s settings.

# AnimationNodeTimeSeek

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AnimationNode](class_animationnode.md)

**A time-seeking animation node used in [AnimationTree](class_animationtree.md).**

## Description

This animation node can be used to cause a seek command to happen to any sub-children of the animation graph. Use to play an [Animation](class_animation.md) from the start or a certain playback position inside the [AnimationNodeBlendTree](class_animationnodeblendtree.md).
		After setting the time and changing the animation playback, the time seek node automatically goes into sleep mode on the next process frame by setting its `seek_request` value to `-1.0`.
		

```gdscript
# Play child animation from the start.
		animation_tree.set("parameters/TimeSeek/seek_request", 0.0)
		# Alternative syntax (same result as above).
		animation_tree["parameters/TimeSeek/seek_request"] = 0.0

		# Play child animation from 12 second timestamp.
		animation_tree.set("parameters/TimeSeek/seek_request", 12.0)
		# Alternative syntax (same result as above).
		animation_tree["parameters/TimeSeek/seek_request"] = 12.0
```

		
```csharp
// Play child animation from the start.
		animationTree.Set("parameters/TimeSeek/seek_request", 0.0);

		// Play child animation from 12 second timestamp.
		animationTree.Set("parameters/TimeSeek/seek_request", 12.0);
```

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `explicit_elapse` | `true` |

## Property Descriptions

### `explicit_elapse` (`bool`)

If `true`, some processes are executed to handle keys between seeks, such as calculating root motion and finding the nearest discrete key.

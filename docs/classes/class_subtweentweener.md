# SubtweenTweener

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Tweener](class_tweener.md)

**Runs a [Tween](class_tween.md) nested within another [Tween](class_tween.md).**

## Description

[SubtweenTweener](class_subtweentweener.md) is used to execute a [Tween](class_tween.md) as one step in a sequence defined by another [Tween](class_tween.md). See `Tween.tween_subtween` for more usage information.
		**Note:** `Tween.tween_subtween` is the only correct way to create [SubtweenTweener](class_subtweentweener.md). Any [SubtweenTweener](class_subtweentweener.md) created manually will not function correctly.

## Methods

| Return | Signature |
| :--- | :--- |
| [SubtweenTweener](class_subtweentweener.md) | `set_delay(delay: float)` |

## Method Descriptions

### `set_delay(delay: float)`

Sets the time in seconds after which the [SubtweenTweener](class_subtweentweener.md) will start running the subtween. By default there's no delay.

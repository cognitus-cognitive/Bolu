# CallbackTweener

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Tweener](class_tweener.md)

**Calls the specified method after optional delay.**

## Description

[CallbackTweener](class_callbacktweener.md) is used to call a method in a tweening sequence. See `Tween.tween_callback` for more usage information.
		The tweener will finish automatically if the callback's target object is freed.
		**Note:** `Tween.tween_callback` is the only correct way to create [CallbackTweener](class_callbacktweener.md). Any [CallbackTweener](class_callbacktweener.md) created manually will not function correctly.

## Methods

| Return | Signature |
| :--- | :--- |
| [CallbackTweener](class_callbacktweener.md) | `set_delay(delay: float)` |

## Method Descriptions

### `set_delay(delay: float)`

Makes the callback call delayed by given time in seconds.
				**Example:** Call `Node.queue_free` after 2 seconds:
				
var tween = get_tree().create_tween()
				tween.tween_callback(queue_free).set_delay(2)

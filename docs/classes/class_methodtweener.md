# MethodTweener

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Tweener](class_tweener.md)

**Interpolates an abstract value and supplies it to a method called over time.**

## Description

[MethodTweener](class_methodtweener.md) is similar to a combination of [CallbackTweener](class_callbacktweener.md) and [PropertyTweener](class_propertytweener.md). It calls a method providing an interpolated value as a parameter. See `Tween.tween_method` for more usage information.
		The tweener will finish automatically if the callback's target object is freed.
		**Note:** `Tween.tween_method` is the only correct way to create [MethodTweener](class_methodtweener.md). Any [MethodTweener](class_methodtweener.md) created manually will not function correctly.

## Methods

| Return | Signature |
| :--- | :--- |
| [MethodTweener](class_methodtweener.md) | `set_delay(delay: float)` |
| [MethodTweener](class_methodtweener.md) | `set_ease(ease: int)` |
| [MethodTweener](class_methodtweener.md) | `set_trans(trans: int)` |

## Method Descriptions

### `set_delay(delay: float)`

Sets the time in seconds after which the [MethodTweener](class_methodtweener.md) will start interpolating. By default there's no delay.

### `set_ease(ease: int)`

Sets the type of used easing from `Tween.EaseType`. If not set, the default easing is used from the [Tween](class_tween.md) that contains this Tweener.

### `set_trans(trans: int)`

Sets the type of used transition from `Tween.TransitionType`. If not set, the default transition is used from the [Tween](class_tween.md) that contains this Tweener.

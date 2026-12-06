# AwaitTweener

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Tweener](class_tweener.md)

**Awaits a specified signal.**

## Description

[AwaitTweener](class_awaittweener.md) is used to await a specified signal, allowing asynchronous steps in [Tween](class_tween.md) animation. See `Tween.tween_await` for more usage information.
		The `Tweener.finished` signal is emitted when either the awaited signal is received, when timeout is reached, or when the target object is freed.

## Methods

| Return | Signature |
| :--- | :--- |
| [AwaitTweener](class_awaittweener.md) | `set_timeout(timeout: float)` |

## Method Descriptions

### `set_timeout(timeout: float)`

Sets the maximum time an [AwaitTweener](class_awaittweener.md) can wait for the signal. Can be used as a safeguard for signals that may never be emitted. If not specified, the tweener will wait indefinitely.

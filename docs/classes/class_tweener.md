# Tweener

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Abstract class for all Tweeners used by [Tween](class_tween.md).**

## Description

Tweeners are objects that perform a specific animating task, e.g. interpolating a property or calling a method at a given time. A [Tweener](class_tweener.md) can't be created manually, you need to use a dedicated method from [Tween](class_tween.md).

## Signals

- **`finished()`** — Emitted when the [Tweener](class_tweener.md) has just finished its job or became invalid (e.g. due to a freed object).

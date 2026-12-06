# Mutex

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**A binary [Semaphore](class_semaphore.md) for synchronization of multiple [Thread](class_thread.md)s.**

## Description

A synchronization mutex (mutual exclusion). This is used to synchronize multiple [Thread](class_thread.md)s, and is equivalent to a binary [Semaphore](class_semaphore.md). It guarantees that only one thread can access a critical section at a time.
		This is a reentrant mutex, meaning that it can be locked multiple times by one thread, provided it also unlocks it as many times.
		**Warning:** To ensure proper cleanup without crashes or deadlocks, the following conditions must be met:
		- When a [Mutex](class_mutex.md)'s reference count reaches zero and it is therefore destroyed, no threads (including the one on which the destruction will happen) must have it locked.
		- When a [Thread](class_thread.md)'s reference count reaches zero and it is therefore destroyed, it must not have any mutex locked.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `lock()` |
| [bool](class_bool.md) | `try_lock()` |
| `void` | `unlock()` |

## Method Descriptions

### `lock()`

Locks this [Mutex](class_mutex.md), blocks until it is unlocked by the current owner.
				**Note:** This function returns without blocking if the thread already has ownership of the mutex.

### `try_lock()`

Tries locking this [Mutex](class_mutex.md), but does not block. Returns `true` on success, `false` otherwise.
				**Note:** This function returns `true` if the thread already has ownership of the mutex.

### `unlock()`

Unlocks this [Mutex](class_mutex.md), leaving it to other threads.
				**Note:** If a thread called `lock` or `try_lock` multiple times while already having ownership of the mutex, it must also call `unlock` the same number of times in order to unlock it correctly.
				**Warning:** Calling `unlock` more times than `lock` on a given thread, thus ending up trying to unlock a non-locked mutex, is wrong and may causes crashes or deadlocks.

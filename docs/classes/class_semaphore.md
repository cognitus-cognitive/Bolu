# Semaphore

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**A synchronization mechanism used to control access to a shared resource by [Thread](class_thread.md)s.**

## Description

A synchronization semaphore that can be used to synchronize multiple [Thread](class_thread.md)s. Initialized to zero on creation. For a binary version, see [Mutex](class_mutex.md).
		**Warning:** Semaphores must be used carefully to avoid deadlocks.
		**Warning:** To guarantee that the operating system is able to perform proper cleanup (no crashes, no deadlocks), these conditions must be met:
		- When a [Semaphore](class_semaphore.md)'s reference count reaches zero and it is therefore destroyed, no threads must be waiting on it.
		- When a [Thread](class_thread.md)'s reference count reaches zero and it is therefore destroyed, it must not be waiting on any semaphore.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `post(count: int = 1)` |
| [bool](class_bool.md) | `try_wait()` |
| `void` | `wait()` |

## Method Descriptions

### `post(count: int = 1)`

Lowers the [Semaphore](class_semaphore.md), allowing one thread in, or more if `count` is specified.

### `try_wait()`

Like `wait`, but won't block, so if the value is zero, fails immediately and returns `false`. If non-zero, it returns `true` to report success.

### `wait()`

Waits for the [Semaphore](class_semaphore.md), if its value is zero, blocks until non-zero.

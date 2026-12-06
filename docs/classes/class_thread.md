# Thread

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**A unit of execution in a process.**

## Description

A unit of execution in a process. Can run methods on [Object](class_object.md)s simultaneously. The use of synchronization via [Mutex](class_mutex.md) or [Semaphore](class_semaphore.md) is advised if working with shared objects.
		**Warning:** To ensure proper cleanup without crashes or deadlocks, when a [Thread](class_thread.md)'s reference count reaches zero and it is therefore destroyed, the following conditions must be met:
		- It must not have any [Mutex](class_mutex.md) objects locked.
		- It must not be waiting on any [Semaphore](class_semaphore.md) objects.
		- `wait_to_finish` should have been called on it.

## Methods

| Return | Signature |
| :--- | :--- |
| [String](class_string.md) | `get_id() const` |
| [bool](class_bool.md) | `is_alive() const` |
| [bool](class_bool.md) | `is_main_thread() static` |
| [bool](class_bool.md) | `is_started() const` |
| `void` | `set_thread_safety_checks_enabled(enabled: bool) static` |
| [int](class_int.md) | `start(callable: Callable, priority: int = 1)` |
| [Variant](class_variant.md) | `wait_to_finish()` |

## Enumerations & Constants

- [Priority] `PRIORITY_LOW = 0` — A thread running with lower priority than normally.
- [Priority] `PRIORITY_NORMAL = 1` — A thread with a standard priority.
- [Priority] `PRIORITY_HIGH = 2` — A thread running with higher priority than normally.

## Method Descriptions

### `get_id() const`

Returns the current [Thread](class_thread.md)'s ID, uniquely identifying it among all threads. If the [Thread](class_thread.md) has not started running or if `wait_to_finish` has been called, this returns an empty string.

### `is_alive() const`

Returns `true` if this [Thread](class_thread.md) is currently running the provided function. This is useful for determining if `wait_to_finish` can be called without blocking the calling thread.
				To check if a [Thread](class_thread.md) is joinable, use `is_started`.

### `is_main_thread() static`

Returns `true` if the thread this method was called from is the main thread.
				**Note:** This is a static method and isn't associated with a specific [Thread](class_thread.md) object.

### `is_started() const`

Returns `true` if this [Thread](class_thread.md) has been started. Once started, this will return `true` until it is joined using `wait_to_finish`. For checking if a [Thread](class_thread.md) is still executing its task, use `is_alive`.

### `set_thread_safety_checks_enabled(enabled: bool) static`

Sets whether the thread safety checks the engine normally performs in methods of certain classes (e.g., [Node](class_node.md)) should happen **on the current thread**.
				The default, for every thread, is that they are enabled (as if called with `enabled` being `true`).
				Those checks are conservative. That means that they will only succeed in considering a call thread-safe (and therefore allow it to happen) if the engine can guarantee such safety.
				Because of that, there may be cases where the user may want to disable them (`enabled` being `false`) to make certain operations allowed again. By doing so, it becomes the user's responsibility to ensure thread safety (e.g., by using [Mutex](class_mutex.md)) for those objects that are otherwise protected by the engine.
				**Note:** This is an advanced usage of the engine. You are advised to use it only if you know what you are doing and there is no safer way.
				**Note:** This is useful for scripts running on either arbitrary [Thread](class_thread.md) objects or tasks submitted to the [WorkerThreadPool](class_workerthreadpool.md). It doesn't apply to code running during [Node](class_node.md) group processing, where the checks will be always performed.
				**Note:** Even in the case of having disabled the checks in a [WorkerThreadPool](class_workerthreadpool.md) task, there's no need to re-enable them at the end. The engine will do so.

### `start(callable: Callable, priority: int = 1)`

Starts a new [Thread](class_thread.md) that calls `callable`.
				If the method takes some arguments, you can pass them using `Callable.bind`.
				The `priority` of the [Thread](class_thread.md) can be changed by passing a value from the `Priority` enum.
				Returns `OK` on success, or `ERR_CANT_CREATE` on failure.

### `wait_to_finish()`

Joins the [Thread](class_thread.md) and waits for it to finish. Returns the output of the [Callable](class_callable.md) passed to `start`.
				Should either be used when you want to retrieve the value returned from the method called by the [Thread](class_thread.md) or before freeing the instance that contains the [Thread](class_thread.md).
				To determine if this can be called without blocking the calling thread, check if `is_alive` is `false`.

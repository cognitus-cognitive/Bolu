# WeakRef

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Holds an [Object](class_object.md). If the object is [RefCounted](class_refcounted.md), it doesn't update the reference count.**

## Description

A weakref can hold a [RefCounted](class_refcounted.md) without contributing to the reference counter. A weakref can be created from an [Object](class_object.md) using `@GlobalScope.weakref`. If this object is not a reference, weakref still works, however, it does not have any effect on the object. Weakrefs are useful in cases where multiple classes have variables that refer to each other. Without weakrefs, using these classes could lead to memory leaks, since both references keep each other from being released. Making part of the variables a weakref can prevent this cyclic dependency, and allows the references to be released.

## Methods

| Return | Signature |
| :--- | :--- |
| [Variant](class_variant.md) | `get_ref() const` |

## Method Descriptions

### `get_ref() const`

Returns the [Object](class_object.md) this weakref is referring to. Returns `null` if that object no longer exists.

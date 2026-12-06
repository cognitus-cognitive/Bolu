# JavaObject

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Represents an object from the Java Native Interface.**

## Description

Represents an object from the Java Native Interface. It can be returned from Java methods called on [JavaClass](class_javaclass.md) or other [JavaObject](class_javaobject.md)s. See [JavaClassWrapper](class_javaclasswrapper.md) for an example.
		**Note:** This class only works on Android. On any other platform, this class does nothing.
		**Note:** This class is not to be confused with [JavaScriptObject](class_javascriptobject.md).

## Methods

| Return | Signature |
| :--- | :--- |
| [JavaClass](class_javaclass.md) | `get_java_class() const` |
| [bool](class_bool.md) | `has_java_method(method: StringName) const` |

## Method Descriptions

### `get_java_class() const`

Returns the [JavaClass](class_javaclass.md) that this object is an instance of.

### `has_java_method(method: StringName) const`

Returns `true` if the given `method` name exists in the object's Java methods.

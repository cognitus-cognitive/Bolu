# JavaClass

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Represents a class from the Java Native Interface.**

## Description

Represents a class from the Java Native Interface. It is returned from `JavaClassWrapper.wrap`.
		**Note:** This class only works on Android. On any other platform, this class does nothing.
		**Note:** This class is not to be confused with [JavaScriptObject](class_javascriptobject.md).

## Methods

| Return | Signature |
| :--- | :--- |
| [String](class_string.md) | `get_java_class_name() const` |
| `Dictionary[]` | `get_java_method_list() const` |
| [JavaClass](class_javaclass.md) | `get_java_parent_class() const` |
| [bool](class_bool.md) | `has_java_method(method: StringName) const` |

## Method Descriptions

### `get_java_class_name() const`

Returns the Java class name.

### `get_java_method_list() const`

Returns the object's Java methods and their signatures as an [Array](class_array.md) of dictionaries, in the same format as `Object.get_method_list`.

### `get_java_parent_class() const`

Returns a [JavaClass](class_javaclass.md) representing the Java parent class of this class.

### `has_java_method(method: StringName) const`

Returns `true` if the given `method` name exists in the object's Java methods.

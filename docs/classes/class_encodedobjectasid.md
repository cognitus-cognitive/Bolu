# EncodedObjectAsID

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Holds a reference to an [Object](class_object.md)'s instance ID.**

## Description

Utility class which holds a reference to the internal identifier of an [Object](class_object.md) instance, as given by `Object.get_instance_id`. This ID can then be used to retrieve the object instance with `@GlobalScope.instance_from_id`.
		This class is used internally by the editor inspector and script debugger, but can also be used in plugins to pass and display objects as their IDs.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `object_id` | `0` |

## Property Descriptions

### `object_id` (`int`)

The [Object](class_object.md) identifier stored in this [EncodedObjectAsID](class_encodedobjectasid.md) instance. The object instance can be retrieved with `@GlobalScope.instance_from_id`.

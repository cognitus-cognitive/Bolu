# OpenXRStructureBase

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Object for storing OpenXR structure data.**

## Description

Object for storing OpenXR structure data that is passed when calling into OpenXR APIs.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [OpenXRStructureBase](class_openxrstructurebase.md) | `next` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `_get_header(next: int) virtual` |
| [int](class_int.md) | `get_structure_type()` |

## Property Descriptions

### `next` (`OpenXRStructureBase`)

Setting another structure object here chains these structures together to extend the API functionality. Consult the OpenXR documentation for which structures can be used with a given API call.

## Method Descriptions

### `get_structure_type()`

Returns the structure type (OpenXR `XrStructureType`) used for this structure.

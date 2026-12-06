# RDAttachmentFormat

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Attachment format (used by [RenderingDevice](class_renderingdevice.md)).**

## Description

This object is used by [RenderingDevice](class_renderingdevice.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `format` | `36` |
| [int](class_int.md) | `samples` | `0` |
| [int](class_int.md) | `usage_flags` | `0` |

## Property Descriptions

### `format` (`int`)

The attachment's data format.

### `samples` (`int`)

The number of samples used when sampling the attachment.

### `usage_flags` (`int`)

The attachment's usage flags, which determine what can be done with it.

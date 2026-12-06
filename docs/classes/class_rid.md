# RID

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**A handle for a [Resource](class_resource.md)'s unique identifier.**

## Description

The RID [Variant](class_variant.md) type is used to access a low-level resource by its unique ID. RIDs are opaque, which means they do not grant access to the resource by themselves. They are used by the low-level server classes, such as [DisplayServer](class_displayserver.md), [RenderingServer](class_renderingserver.md), [TextServer](class_textserver.md), etc.
		A low-level resource may correspond to a high-level [Resource](class_resource.md), such as [Texture](class_texture.md) or [Mesh](class_mesh.md).
		**Note:** RIDs are only useful during the current session. It won't correspond to a similar resource if sent over a network, or loaded from a file at a later time.
		**Note:** In a boolean context, an RID will evaluate to `false` if it has the invalid ID `0`. Otherwise, an RID will always evaluate to `true`. This is equivalent to calling `is_valid`.

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `get_id() const` |
| [bool](class_bool.md) | `is_valid() const` |

## Method Descriptions

### `get_id() const`

Returns the ID of the referenced low-level resource.

### `is_valid() const`

Returns `true` if the [RID](class_rid.md) is not `0`.

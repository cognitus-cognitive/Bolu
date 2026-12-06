# SkinReference

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**A reference-counted holder object for a skeleton RID used in the [RenderingServer](class_renderingserver.md).**

## Description

An internal object containing a mapping from a [Skin](class_skin.md) used within the context of a particular [MeshInstance3D](class_meshinstance3d.md) to refer to the skeleton's [RID](class_rid.md) in the RenderingServer.
		See also `MeshInstance3D.get_skin_reference` and `RenderingServer.instance_attach_skeleton`.
		Note that despite the similar naming, the skeleton RID used in the [RenderingServer](class_renderingserver.md) does not have a direct one-to-one correspondence to a [Skeleton3D](class_skeleton3d.md) node.
		In particular, a [Skeleton3D](class_skeleton3d.md) node with no [MeshInstance3D](class_meshinstance3d.md) children may be unknown to the [RenderingServer](class_renderingserver.md).
		On the other hand, a [Skeleton3D](class_skeleton3d.md) with multiple [MeshInstance3D](class_meshinstance3d.md) nodes which each have different `MeshInstance3D.skin` objects may have multiple SkinReference instances (and hence, multiple skeleton [RID](class_rid.md)s).

## Methods

| Return | Signature |
| :--- | :--- |
| [RID](class_rid.md) | `get_skeleton() const` |
| [Skin](class_skin.md) | `get_skin() const` |

## Method Descriptions

### `get_skeleton() const`

Returns the [RID](class_rid.md) owned by this SkinReference, as returned by `RenderingServer.skeleton_create`.

### `get_skin() const`

Returns the [Skin](class_skin.md) connected to this SkinReference. In the case of [MeshInstance3D](class_meshinstance3d.md) with no `MeshInstance3D.skin` assigned, this will reference an internal default [Skin](class_skin.md) owned by that [MeshInstance3D](class_meshinstance3d.md).
				Note that a single [Skin](class_skin.md) may have more than one [SkinReference](class_skinreference.md) in the case that it is shared by meshes across multiple [Skeleton3D](class_skeleton3d.md) nodes.

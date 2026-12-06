# RenderSceneDataExtension

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RenderSceneData](class_renderscenedata.md)

**This class allows for a RenderSceneData implementation to be made in GDExtension.**

## Description

This class allows for a RenderSceneData implementation to be made in GDExtension.

## Methods

| Return | Signature |
| :--- | :--- |
| [Projection](class_projection.md) | `_get_cam_projection() virtual const` |
| [Transform3D](class_transform3d.md) | `_get_cam_transform() virtual const` |
| [RID](class_rid.md) | `_get_uniform_buffer() virtual const` |
| [int](class_int.md) | `_get_view_count() virtual const` |
| [Vector3](class_vector3.md) | `_get_view_eye_offset(view: int) virtual const` |
| [Projection](class_projection.md) | `_get_view_projection(view: int) virtual const` |

## Method Descriptions

### `_get_cam_projection() virtual const`

Implement this in GDExtension to return the camera [Projection](class_projection.md).

### `_get_cam_transform() virtual const`

Implement this in GDExtension to return the camera [Transform3D](class_transform3d.md).

### `_get_uniform_buffer() virtual const`

Implement this in GDExtension to return the [RID](class_rid.md) of the uniform buffer containing the scene data as a UBO.

### `_get_view_count() virtual const`

Implement this in GDExtension to return the view count.

### `_get_view_eye_offset(view: int) virtual const`

Implement this in GDExtension to return the eye offset for the given `view`.

### `_get_view_projection(view: int) virtual const`

Implement this in GDExtension to return the view [Projection](class_projection.md) for the given `view`.

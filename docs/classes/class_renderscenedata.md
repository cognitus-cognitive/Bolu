# RenderSceneData

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**Abstract render data object, holds scene data related to rendering a single frame of a viewport.**

## Description

Abstract scene data object, exists for the duration of rendering a single viewport. See also [RenderSceneDataRD](class_renderscenedatard.md), [RenderData](class_renderdata.md), and [RenderDataRD](class_renderdatard.md).
		**Note:** This is an internal rendering server object. Do not instantiate this class from a script.

## Methods

| Return | Signature |
| :--- | :--- |
| [Projection](class_projection.md) | `get_cam_projection() const` |
| [Transform3D](class_transform3d.md) | `get_cam_transform() const` |
| [RID](class_rid.md) | `get_uniform_buffer() const` |
| [int](class_int.md) | `get_view_count() const` |
| [Vector3](class_vector3.md) | `get_view_eye_offset(view: int) const` |
| [Projection](class_projection.md) | `get_view_projection(view: int) const` |

## Method Descriptions

### `get_cam_projection() const`

Returns the camera projection used to render this frame.
				**Note:** If more than one view is rendered, this will return a combined projection.

### `get_cam_transform() const`

Returns the camera transform used to render this frame.
				**Note:** If more than one view is rendered, this will return a centered transform.

### `get_uniform_buffer() const`

Return the [RID](class_rid.md) of the uniform buffer containing the scene data as a UBO.

### `get_view_count() const`

Returns the number of views being rendered.

### `get_view_eye_offset(view: int) const`

Returns the eye offset per view used to render this frame. This is the offset between our camera transform and the eye transform.

### `get_view_projection(view: int) const`

Returns the view projection per view used to render this frame.
				**Note:** If a single view is rendered, this returns the camera projection. If more than one view is rendered, this will return a projection for the given view including the eye offset.

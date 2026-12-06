# RenderData

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**Abstract render data object, holds frame data related to rendering a single frame of a viewport.**

## Description

Abstract render data object, exists for the duration of rendering a single viewport. See also [RenderDataRD](class_renderdatard.md), [RenderSceneData](class_renderscenedata.md), and [RenderSceneDataRD](class_renderscenedatard.md).
		**Note:** This is an internal rendering server object. Do not instantiate this class from a script.

## Methods

| Return | Signature |
| :--- | :--- |
| [RID](class_rid.md) | `get_camera_attributes() const` |
| [RID](class_rid.md) | `get_environment() const` |
| [RenderSceneBuffers](class_renderscenebuffers.md) | `get_render_scene_buffers() const` |
| [RenderSceneData](class_renderscenedata.md) | `get_render_scene_data() const` |

## Method Descriptions

### `get_camera_attributes() const`

Returns the [RID](class_rid.md) of the camera attributes object in the [RenderingServer](class_renderingserver.md) being used to render this viewport.

### `get_environment() const`

Returns the [RID](class_rid.md) of the environment object in the [RenderingServer](class_renderingserver.md) being used to render this viewport.

### `get_render_scene_buffers() const`

Returns the [RenderSceneBuffers](class_renderscenebuffers.md) object managing the scene buffers for rendering this viewport.

### `get_render_scene_data() const`

Returns the [RenderSceneData](class_renderscenedata.md) object managing this frames scene data.

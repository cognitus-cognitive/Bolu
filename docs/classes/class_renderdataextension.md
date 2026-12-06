# RenderDataExtension

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RenderData](class_renderdata.md)

**This class allows for a RenderData implementation to be made in GDExtension.**

## Description

This class allows for a RenderData implementation to be made in GDExtension.

## Methods

| Return | Signature |
| :--- | :--- |
| [RID](class_rid.md) | `_get_camera_attributes() virtual const` |
| [RID](class_rid.md) | `_get_environment() virtual const` |
| [RenderSceneBuffers](class_renderscenebuffers.md) | `_get_render_scene_buffers() virtual const` |
| [RenderSceneData](class_renderscenedata.md) | `_get_render_scene_data() virtual const` |

## Method Descriptions

### `_get_camera_attributes() virtual const`

Implement this in GDExtension to return the [RID](class_rid.md) for the implementation's camera attributes object.

### `_get_environment() virtual const`

Implement this in GDExtension to return the [RID](class_rid.md) of the implementation's environment object.

### `_get_render_scene_buffers() virtual const`

Implement this in GDExtension to return the implementation's [RenderSceneBuffers](class_renderscenebuffers.md) object.

### `_get_render_scene_data() virtual const`

Implement this in GDExtension to return the implementation's [RenderSceneDataExtension](class_renderscenedataextension.md) object.

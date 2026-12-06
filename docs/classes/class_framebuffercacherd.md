# FramebufferCacheRD

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**Framebuffer cache manager for Rendering Device based renderers.**

## Description

Framebuffer cache manager for [RenderingDevice](class_renderingdevice.md)-based renderers. Provides a way to create a framebuffer and reuse it in subsequent calls for as long as the used textures exists. Framebuffers will automatically be cleaned up when dependent objects are freed.

## Methods

| Return | Signature |
| :--- | :--- |
| [RID](class_rid.md) | `get_cache_multipass(textures: RID[], passes: RDFramebufferPass[], views: int) static` |

## Method Descriptions

### `get_cache_multipass(textures: RID[], passes: RDFramebufferPass[], views: int) static`

Creates, or obtains a cached, framebuffer. `textures` lists textures accessed. `passes` defines the subpasses and texture allocation, if left empty a single pass is created and textures are allocated depending on their usage flags. `views` defines the number of views used when rendering.

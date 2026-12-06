# UniformSetCacheRD

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**Uniform set cache manager for Rendering Device based renderers.**

## Description

Uniform set cache manager for [RenderingDevice](class_renderingdevice.md)-based renderers. Provides a way to create a uniform set and reuse it in subsequent calls for as long as the uniform set exists. Uniform set will automatically be cleaned up when dependent objects are freed.

## Methods

| Return | Signature |
| :--- | :--- |
| [RID](class_rid.md) | `get_cache(shader: RID, set: int, uniforms: RDUniform[]) static` |

## Method Descriptions

### `get_cache(shader: RID, set: int, uniforms: RDUniform[]) static`

Creates/returns a cached uniform set based on the provided uniforms for a given shader.

# RenderSceneBuffers

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Abstract scene buffers object, created for each viewport for which 3D rendering is done.**

## Description

Abstract scene buffers object, created for each viewport for which 3D rendering is done. It manages any additional buffers used during rendering and will discard buffers when the viewport is resized. See also [RenderSceneBuffersRD](class_renderscenebuffersrd.md).
		**Note:** This is an internal rendering server object. Do not instantiate this class from a script.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `configure(config: RenderSceneBuffersConfiguration)` |

## Method Descriptions

### `configure(config: RenderSceneBuffersConfiguration)`

This method is called by the rendering server when the associated viewport's configuration is changed. It will discard the old buffers and recreate the internal buffers used.

# VisualShaderNodeTexture2DArray

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNodeSample3D](class_visualshadernodesample3d.md)

**A 2D texture uniform array to be used within the visual shader graph.**

## Description

Translated to `uniform sampler2DArray` in the shader language.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [TextureLayered](class_texturelayered.md) | `texture_array` | `—` |

## Property Descriptions

### `texture_array` (`TextureLayered`)

A source texture array. Used if `VisualShaderNodeSample3D.source` is set to `VisualShaderNodeSample3D.SOURCE_TEXTURE`.

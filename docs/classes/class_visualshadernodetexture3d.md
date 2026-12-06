# VisualShaderNodeTexture3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNodeSample3D](class_visualshadernodesample3d.md)

**Performs a 3D texture lookup within the visual shader graph.**

## Description

Performs a lookup operation on the provided texture, with support for multiple texture sources to choose from.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Texture3D](class_texture3d.md) | `texture` | `—` |

## Property Descriptions

### `texture` (`Texture3D`)

A source texture. Used if `VisualShaderNodeSample3D.source` is set to `VisualShaderNodeSample3D.SOURCE_TEXTURE`.

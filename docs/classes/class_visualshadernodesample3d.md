# VisualShaderNodeSample3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNode](class_visualshadernode.md)

**A base node for nodes which samples 3D textures in the visual shader graph.**

## Description

A virtual class, use the descendants instead.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `source` | `0` |

## Enumerations & Constants

- [Source] `SOURCE_TEXTURE = 0` — Creates internal uniform and provides a way to assign it within node.
- [Source] `SOURCE_PORT = 1` — Use the uniform texture from sampler port.
- [Source] `SOURCE_MAX = 2` — Represents the size of the `Source` enum.

## Property Descriptions

### `source` (`int`)

An input source type.

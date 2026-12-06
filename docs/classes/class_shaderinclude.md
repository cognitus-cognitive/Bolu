# ShaderInclude

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A snippet of shader code to be included in a [Shader](class_shader.md) with `#include`.**

## Description

A shader include file, saved with the `.gdshaderinc` extension. This class allows you to define a custom shader snippet that can be included in a [Shader](class_shader.md) by using the preprocessor directive `#include`, followed by the file path (e.g. `#include "res://shader_lib.gdshaderinc"`). The snippet doesn't have to be a valid shader on its own.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `code` | `""` |

## Property Descriptions

### `code` (`String`)

Returns the code of the shader include file. The returned text is what the user has written, not the full generated code used internally.

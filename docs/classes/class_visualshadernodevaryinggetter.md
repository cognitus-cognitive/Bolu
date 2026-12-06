# VisualShaderNodeVaryingGetter

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNodeVarying](class_visualshadernodevarying.md)

**A visual shader node that gets a value of a varying.**

## Description

Outputs a value of a varying defined in the shader. You need to first create a varying that can be used in the given function, e.g. varying getter in Fragment shader requires a varying with mode set to `VisualShader.VARYING_MODE_VERTEX_TO_FRAG_LIGHT`.

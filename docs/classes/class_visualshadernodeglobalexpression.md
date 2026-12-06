# VisualShaderNodeGlobalExpression

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNodeExpression](class_visualshadernodeexpression.md)

**A custom global visual shader graph expression written in Bolu Shading Language.**

## Description

Custom Bolu Shader Language expression, which is placed on top of the generated shader. You can place various function definitions inside to call later in [VisualShaderNodeExpression](class_visualshadernodeexpression.md)s (which are injected in the main shader functions). You can also declare varyings, uniforms and global constants.

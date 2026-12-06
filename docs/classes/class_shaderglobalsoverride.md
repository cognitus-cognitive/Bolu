# ShaderGlobalsOverride

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node](class_node.md)

**A node used to override global shader parameters' values in a scene.**

## Description

Similar to how a [WorldEnvironment](class_worldenvironment.md) node can be used to override the environment while a specific scene is loaded, [ShaderGlobalsOverride](class_shaderglobalsoverride.md) can be used to override global shader parameters temporarily. Once the node is removed, the project-wide values for the global shader parameters are restored. See the [RenderingServer](class_renderingserver.md) `global_shader_parameter_*` methods for more information.
		**Note:** Only one [ShaderGlobalsOverride](class_shaderglobalsoverride.md) can be used per scene. If there is more than one [ShaderGlobalsOverride](class_shaderglobalsoverride.md) node in the scene tree, only the first node (in tree order) will be taken into account.
		**Note:** All [ShaderGlobalsOverride](class_shaderglobalsoverride.md) nodes are made part of a `"shader_overrides_group"` group when they are added to the scene tree. The currently active [ShaderGlobalsOverride](class_shaderglobalsoverride.md) node also has a `"shader_overrides_group_active"` group added to it. You can use this to check which [ShaderGlobalsOverride](class_shaderglobalsoverride.md) node is currently active.

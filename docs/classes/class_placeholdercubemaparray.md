# PlaceholderCubemapArray

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [PlaceholderTextureLayered](class_placeholdertexturelayered.md)

**A [CubemapArray](class_cubemaparray.md) without image data.**

## Description

This class replaces a [CubemapArray](class_cubemaparray.md) or a [CubemapArray](class_cubemaparray.md)-derived class in 2 conditions:
		- In dedicated server mode, where the image data shouldn't affect game logic. This allows reducing the exported PCK's size significantly.
		- When the [CubemapArray](class_cubemaparray.md)-derived class is missing, for example when using a different engine version.
		**Note:** This class is not intended for rendering or for use in shaders. Operations like calculating UV are not guaranteed to work.

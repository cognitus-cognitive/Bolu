# PlaceholderTextureLayered

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [TextureLayered](class_texturelayered.md)

**Placeholder class for a 2-dimensional texture array.**

## Description

This class is used when loading a project that uses a [TextureLayered](class_texturelayered.md) subclass in 2 conditions:
		- When running the project exported in dedicated server mode, only the texture's dimensions are kept (as they may be relied upon for gameplay purposes or positioning of other elements). This allows reducing the exported PCK's size significantly.
		- When this subclass is missing due to using a different engine version or build (e.g. modules disabled).
		**Note:** This is not intended to be used as an actual texture for rendering. It is not guaranteed to work like one in shaders or materials (for example when calculating UV).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `layers` | `1` |
| [Vector2i](class_vector2i.md) | `size` | `Vector2i(1, 1)` |

## Property Descriptions

### `layers` (`int`)

The number of layers in the texture array.

### `size` (`Vector2i`)

The size of each texture layer (in pixels).

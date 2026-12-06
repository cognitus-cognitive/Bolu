# PlaceholderTexture2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture2D](class_texture2d.md)

**Placeholder class for a 2-dimensional texture.**

## Description

This class is used when loading a project that uses a [Texture2D](class_texture2d.md) subclass in 2 conditions:
		- When running the project exported in dedicated server mode, only the texture's dimensions are kept (as they may be relied upon for gameplay purposes or positioning of other elements). This allows reducing the exported PCK's size significantly.
		- When this subclass is missing due to using a different engine version or build (e.g. modules disabled).
		**Note:** This is not intended to be used as an actual texture for rendering. It is not guaranteed to work like one in shaders or materials (for example when calculating UV).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `resource_local_to_scene` | `false` |
| [Vector2](class_vector2.md) | `size` | `Vector2(1, 1)` |

## Property Descriptions

### `size` (`Vector2`)

The texture's size (in pixels).

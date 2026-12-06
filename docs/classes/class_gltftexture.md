# GLTFTexture

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**GLTFTexture represents a texture in a glTF file.**

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `sampler` | `-1` |
| [int](class_int.md) | `src_image` | `-1` |

## Property Descriptions

### `sampler` (`int`)

ID of the texture sampler to use when sampling the image. If -1, then the default texture sampler is used (linear filtering, and repeat wrapping in both axes).

### `src_image` (`int`)

The index of the image associated with this texture, see `GLTFState.get_images`. If -1, then this texture does not have an image assigned.

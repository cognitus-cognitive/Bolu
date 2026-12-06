# ViewportTexture

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Texture2D](class_texture2d.md)

**Provides the content of a [Viewport](class_viewport.md) as a dynamic texture.**

## Description

A [ViewportTexture](class_viewporttexture.md) provides the content of a [Viewport](class_viewport.md) as a dynamic [Texture2D](class_texture2d.md). This can be used to combine the rendering of [Control](class_control.md), [Node2D](class_node2d.md) and [Node3D](class_node3d.md) nodes. For example, you can use this texture to display a 3D scene inside a [TextureRect](class_texturerect.md), or a 2D overlay in a [Sprite3D](class_sprite3d.md).
		To get a [ViewportTexture](class_viewporttexture.md) in code, use the `Viewport.get_texture` method on the target viewport.
		**Note:** A [ViewportTexture](class_viewporttexture.md) is always local to its scene (see `Resource.resource_local_to_scene`). If the scene root is not ready, it may return incorrect data (see `Node.ready`).
		**Note:** Instantiating scenes containing a high-resolution [ViewportTexture](class_viewporttexture.md) may cause noticeable stutter.
		**Note:** When using a [Viewport](class_viewport.md) with `Viewport.use_hdr_2d` set to `true`, the returned texture will be an HDR image that uses linear encoding. This may look darker than normal when displayed directly on screen. To convert to nonlinear sRGB encoding, you can do the following:
		
img.convert(Image.FORMAT_RGBA8)
		img.linear_to_srgb()

		**Note:** Some nodes such as [Decal](class_decal.md), [Light3D](class_light3d.md), and [PointLight2D](class_pointlight2d.md) do not support using [ViewportTexture](class_viewporttexture.md) directly. To use texture data from a [ViewportTexture](class_viewporttexture.md) in these nodes, you need to create an [ImageTexture](class_imagetexture.md) by calling `Texture2D.get_image` on the [ViewportTexture](class_viewporttexture.md) and passing the result to `ImageTexture.create_from_image`. This conversion is a slow operation, so it should not be performed every frame.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [NodePath](class_nodepath.md) | `viewport_path` | `NodePath("")` |

## Property Descriptions

### `viewport_path` (`NodePath`)

The path to the [Viewport](class_viewport.md) node to display. This is relative to the local scene root (see `Resource.get_local_scene`), **not** to the nodes that use this texture.
			**Note:** In the editor, this path is automatically updated when the target viewport or one of its ancestors is renamed or moved. At runtime, this path may not automatically update if the scene root cannot be found.

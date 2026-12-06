# EditorResourceConversionPlugin

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Plugin for adding custom converters from one resource format to another in the editor resource picker context menu; for example, converting a [StandardMaterial3D](class_standardmaterial3d.md) to a [ShaderMaterial](class_shadermaterial.md).**

## Description

[EditorResourceConversionPlugin](class_editorresourceconversionplugin.md) is invoked when the context menu is brought up for a resource in the editor inspector. Relevant conversion plugins will appear as menu options to convert the given resource to a target type.
		Below shows an example of a basic plugin that will convert an [ImageTexture](class_imagetexture.md) to a [PortableCompressedTexture2D](class_portablecompressedtexture2d.md).
		

```gdscript
extends EditorResourceConversionPlugin

		func _handles(resource: Resource):
			return resource is ImageTexture

		func _converts_to():
			return "PortableCompressedTexture2D"

		func _convert(itex: Resource):
			var ptex = PortableCompressedTexture2D.new()
			ptex.create_from_image(itex.get_image(), PortableCompressedTexture2D.COMPRESSION_MODE_LOSSLESS)
			return ptex
```

		To use an [EditorResourceConversionPlugin](class_editorresourceconversionplugin.md), register it using the `EditorPlugin.add_resource_conversion_plugin` method first.

## Methods

| Return | Signature |
| :--- | :--- |
| [Resource](class_resource.md) | `_convert(resource: Resource) virtual const` |
| [String](class_string.md) | `_converts_to() virtual const` |
| [bool](class_bool.md) | `_handles(resource: Resource) virtual const` |

## Method Descriptions

### `_convert(resource: Resource) virtual const`

Takes an input [Resource](class_resource.md) and converts it to the type given in `_converts_to`. The returned [Resource](class_resource.md) is the result of the conversion, and the input [Resource](class_resource.md) remains unchanged.

### `_converts_to() virtual const`

Returns the class name of the target type of [Resource](class_resource.md) that this plugin converts source resources to.

### `_handles(resource: Resource) virtual const`

Called to determine whether a particular [Resource](class_resource.md) can be converted to the target resource type by this plugin.

# GLTFAnimation

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `loop` | `false` |
| [String](class_string.md) | `original_name` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Variant](class_variant.md) | `get_additional_data(extension_name: StringName)` |
| `void` | `set_additional_data(extension_name: StringName, additional_data: Variant)` |

## Property Descriptions

### `original_name` (`String`)

The original name of the animation.

## Method Descriptions

### `get_additional_data(extension_name: StringName)`

Gets additional arbitrary data in this [GLTFAnimation](class_gltfanimation.md) instance. This can be used to keep per-node state data in [GLTFDocumentExtension](class_gltfdocumentextension.md) classes, which is important because they are stateless.
				The argument should be the [GLTFDocumentExtension](class_gltfdocumentextension.md) name (does not have to match the extension name in the glTF file), and the return value can be anything you set. If nothing was set, the return value is `null`.

### `set_additional_data(extension_name: StringName, additional_data: Variant)`

Sets additional arbitrary data in this [GLTFAnimation](class_gltfanimation.md) instance. This can be used to keep per-node state data in [GLTFDocumentExtension](class_gltfdocumentextension.md) classes, which is important because they are stateless.
				The first argument should be the [GLTFDocumentExtension](class_gltfdocumentextension.md) name (does not have to match the extension name in the glTF file), and the second argument can be anything you want.

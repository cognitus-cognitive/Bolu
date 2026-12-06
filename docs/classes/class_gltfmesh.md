# GLTFMesh

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**GLTFMesh represents a glTF mesh.**

## Description

GLTFMesh handles 3D mesh data imported from glTF files. It includes properties for blend channels, blend weights, instance materials, and the mesh itself.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [PackedFloat32Array](class_packedfloat32array.md) | `blend_weights` | `PackedFloat32Array()` |
| `Material[]` | `instance_materials` | `[]` |
| [ImporterMesh](class_importermesh.md) | `mesh` | `—` |
| [String](class_string.md) | `original_name` | `""` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Variant](class_variant.md) | `get_additional_data(extension_name: StringName)` |
| `void` | `set_additional_data(extension_name: StringName, additional_data: Variant)` |

## Property Descriptions

### `blend_weights` (`PackedFloat32Array`)

An array of floats representing the blend weights of the mesh.

### `instance_materials` (`Material[]`)

An array of Material objects representing the materials used in the mesh.

### `mesh` (`ImporterMesh`)

The [ImporterMesh](class_importermesh.md) object representing the mesh itself.

### `original_name` (`String`)

The original name of the mesh.

## Method Descriptions

### `get_additional_data(extension_name: StringName)`

Gets additional arbitrary data in this [GLTFMesh](class_gltfmesh.md) instance. This can be used to keep per-node state data in [GLTFDocumentExtension](class_gltfdocumentextension.md) classes, which is important because they are stateless.
				The argument should be the [GLTFDocumentExtension](class_gltfdocumentextension.md) name (does not have to match the extension name in the glTF file), and the return value can be anything you set. If nothing was set, the return value is `null`.

### `set_additional_data(extension_name: StringName, additional_data: Variant)`

Sets additional arbitrary data in this [GLTFMesh](class_gltfmesh.md) instance. This can be used to keep per-node state data in [GLTFDocumentExtension](class_gltfdocumentextension.md) classes, which is important because they are stateless.
				The first argument should be the [GLTFDocumentExtension](class_gltfdocumentextension.md) name (does not have to match the extension name in the glTF file), and the second argument can be anything you want.

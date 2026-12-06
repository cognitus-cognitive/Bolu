# GLTFSkeleton

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [PackedInt32Array](class_packedint32array.md) | `joints` | `PackedInt32Array()` |
| [PackedInt32Array](class_packedint32array.md) | `roots` | `PackedInt32Array()` |

## Methods

| Return | Signature |
| :--- | :--- |
| [BoneAttachment3D](class_boneattachment3d.md) | `get_bone_attachment(idx: int)` |
| [int](class_int.md) | `get_bone_attachment_count()` |
| [Dictionary](class_dictionary.md) | `get_godot_bone_node()` |
| [Skeleton3D](class_skeleton3d.md) | `get_godot_skeleton()` |
| `String[]` | `get_unique_names()` |
| `void` | `set_godot_bone_node(godot_bone_node: Dictionary)` |
| `void` | `set_unique_names(unique_names: String[])` |

## Property Descriptions

## Method Descriptions

### `get_godot_bone_node()`

Returns a [Dictionary](class_dictionary.md) that maps skeleton bone indices to the indices of glTF nodes. This property is unused during import, and only set during export. In a glTF file, a bone is a node, so Bolu converts skeleton bones to glTF nodes.

### `set_godot_bone_node(godot_bone_node: Dictionary)`

Sets a [Dictionary](class_dictionary.md) that maps skeleton bone indices to the indices of glTF nodes. This property is unused during import, and only set during export. In a glTF file, a bone is a node, so Bolu converts skeleton bones to glTF nodes.

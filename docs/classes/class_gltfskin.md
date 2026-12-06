# GLTFSkin

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Skin](class_skin.md) | `godot_skin` | `—` |
| [PackedInt32Array](class_packedint32array.md) | `joints` | `PackedInt32Array()` |
| [PackedInt32Array](class_packedint32array.md) | `joints_original` | `PackedInt32Array()` |
| [PackedInt32Array](class_packedint32array.md) | `non_joints` | `PackedInt32Array()` |
| [PackedInt32Array](class_packedint32array.md) | `roots` | `PackedInt32Array()` |
| [int](class_int.md) | `skeleton` | `-1` |
| [int](class_int.md) | `skin_root` | `-1` |

## Methods

| Return | Signature |
| :--- | :--- |
| `Transform3D[]` | `get_inverse_binds()` |
| [Dictionary](class_dictionary.md) | `get_joint_i_to_bone_i()` |
| [Dictionary](class_dictionary.md) | `get_joint_i_to_name()` |
| `void` | `set_inverse_binds(inverse_binds: Transform3D[])` |
| `void` | `set_joint_i_to_bone_i(joint_i_to_bone_i: Dictionary)` |
| `void` | `set_joint_i_to_name(joint_i_to_name: Dictionary)` |

## Property Descriptions

## Method Descriptions

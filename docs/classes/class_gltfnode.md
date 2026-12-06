# GLTFNode

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**glTF node class.**

## Description

Represents a glTF node. glTF nodes may have names, transforms, children (other glTF nodes), and more specialized properties (represented by their own classes).
		glTF nodes generally exist inside of [GLTFState](class_gltfstate.md) which represents all data of a glTF file. Most of GLTFNode's properties are indices of other data in the glTF file. You can extend a glTF node with additional properties by using `get_additional_data` and `set_additional_data`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `camera` | `-1` |
| [PackedInt32Array](class_packedint32array.md) | `children` | `PackedInt32Array()` |
| [int](class_int.md) | `height` | `-1` |
| [int](class_int.md) | `light` | `-1` |
| [int](class_int.md) | `mesh` | `-1` |
| [String](class_string.md) | `original_name` | `""` |
| [int](class_int.md) | `parent` | `-1` |
| [Vector3](class_vector3.md) | `position` | `Vector3(0, 0, 0)` |
| [Quaternion](class_quaternion.md) | `rotation` | `Quaternion(0, 0, 0, 1)` |
| [Vector3](class_vector3.md) | `scale` | `Vector3(1, 1, 1)` |
| [int](class_int.md) | `skeleton` | `-1` |
| [int](class_int.md) | `skin` | `-1` |
| [bool](class_bool.md) | `visible` | `true` |
| [Transform3D](class_transform3d.md) | `xform` | `Transform3D(1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0)` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `append_child_index(child_index: int)` |
| [Variant](class_variant.md) | `get_additional_data(extension_name: StringName)` |
| [NodePath](class_nodepath.md) | `get_scene_node_path(gltf_state: GLTFState, handle_skeletons: bool = true)` |
| `void` | `set_additional_data(extension_name: StringName, additional_data: Variant)` |

## Property Descriptions

### `camera` (`int`)

If this glTF node is a camera, the index of the [GLTFCamera](class_gltfcamera.md) in the [GLTFState](class_gltfstate.md) that describes the camera's properties. If `-1`, this node is not a camera.

### `children` (`PackedInt32Array`)

The indices of the child nodes in the [GLTFState](class_gltfstate.md). If this glTF node has no children, this will be an empty array.

### `height` (`int`)

How deep into the node hierarchy this node is. A root node will have a height of 0, its children will have a height of 1, and so on. If -1, the height has not been calculated.

### `light` (`int`)

If this glTF node is a light, the index of the [GLTFLight](class_gltflight.md) in the [GLTFState](class_gltfstate.md) that describes the light's properties. If -1, this node is not a light.

### `mesh` (`int`)

If this glTF node is a mesh, the index of the [GLTFMesh](class_gltfmesh.md) in the [GLTFState](class_gltfstate.md) that describes the mesh's properties. If -1, this node is not a mesh.

### `original_name` (`String`)

The original name of the node.

### `parent` (`int`)

The index of the parent node in the [GLTFState](class_gltfstate.md). If -1, this node is a root node.

### `position` (`Vector3`)

The position of the glTF node relative to its parent.

### `rotation` (`Quaternion`)

The rotation of the glTF node relative to its parent.

### `scale` (`Vector3`)

The scale of the glTF node relative to its parent.

### `skeleton` (`int`)

If this glTF node has a skeleton, the index of the [GLTFSkeleton](class_gltfskeleton.md) in the [GLTFState](class_gltfstate.md) that describes the skeleton's properties. If -1, this node does not have a skeleton.

### `skin` (`int`)

If this glTF node has a skin, the index of the [GLTFSkin](class_gltfskin.md) in the [GLTFState](class_gltfstate.md) that describes the skin's properties. If -1, this node does not have a skin.

### `visible` (`bool`)

If `true`, the GLTF node is visible. If `false`, the GLTF node is not visible. This is converted to the `Node3D.visible` property in the Bolu scene, and is exported to `KHR_node_visibility` when `false`.

### `xform` (`Transform3D`)

The transform of the glTF node relative to its parent. This property is usually unused since the position, rotation, and scale properties are preferred.

## Method Descriptions

### `append_child_index(child_index: int)`

Appends the given child node index to the `children` array.

### `get_additional_data(extension_name: StringName)`

Gets additional arbitrary data in this [GLTFNode](class_gltfnode.md) instance. This can be used to keep per-node state data in [GLTFDocumentExtension](class_gltfdocumentextension.md) classes, which is important because they are stateless.
				The argument should be the [GLTFDocumentExtension](class_gltfdocumentextension.md) name (does not have to match the extension name in the glTF file), and the return value can be anything you set. If nothing was set, the return value is `null`.

### `get_scene_node_path(gltf_state: GLTFState, handle_skeletons: bool = true)`

Returns the [NodePath](class_nodepath.md) that this GLTF node will have in the Bolu scene tree after being imported. This is useful when importing glTF object model pointers with [GLTFObjectModelProperty](class_gltfobjectmodelproperty.md), for handling extensions such as `KHR_animation_pointer` or `KHR_interactivity`.
				If `handle_skeletons` is `true`, paths to skeleton bone glTF nodes will be resolved properly. For example, a path that would be `^"A/B/C/Bone1/Bone2/Bone3"` if `false` will become `^"A/B/C/Skeleton3D:Bone3"`.

### `set_additional_data(extension_name: StringName, additional_data: Variant)`

Sets additional arbitrary data in this [GLTFNode](class_gltfnode.md) instance. This can be used to keep per-node state data in [GLTFDocumentExtension](class_gltfdocumentextension.md) classes, which is important because they are stateless.
				The first argument should be the [GLTFDocumentExtension](class_gltfdocumentextension.md) name (does not have to match the extension name in the glTF file), and the second argument can be anything you want.

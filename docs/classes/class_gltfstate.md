# GLTFState

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Represents all data of a glTF file.**

## Description

Contains all nodes and resources of a glTF file. This is used by [GLTFDocument](class_gltfdocument.md) as data storage, which allows [GLTFDocument](class_gltfdocument.md) and all [GLTFDocumentExtension](class_gltfdocumentextension.md) classes to remain stateless.
		GLTFState can be populated by [GLTFDocument](class_gltfdocument.md) reading a file or by converting a Bolu scene. Then the data can either be used to create a Bolu scene or save to a glTF file. The code that converts to/from a Bolu scene can be intercepted at arbitrary points by [GLTFDocumentExtension](class_gltfdocumentextension.md) classes. This allows for custom data to be stored in the glTF file or for custom data to be converted to/from Bolu nodes.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `bake_fps` | `30.0` |
| [String](class_string.md) | `base_path` | `""` |
| `PackedByteArray[]` | `buffers` | `[]` |
| [String](class_string.md) | `copyright` | `""` |
| [bool](class_bool.md) | `create_animations` | `true` |
| [String](class_string.md) | `filename` | `""` |
| [PackedByteArray](class_packedbytearray.md) | `glb_data` | `PackedByteArray()` |
| [int](class_int.md) | `handle_binary_image_mode` | `1` |
| [bool](class_bool.md) | `import_as_skeleton_bones` | `false` |
| [Dictionary](class_dictionary.md) | `json` | `{}` |
| [int](class_int.md) | `major_version` | `0` |
| [int](class_int.md) | `minor_version` | `0` |
| [PackedInt32Array](class_packedint32array.md) | `root_nodes` | `PackedInt32Array()` |
| [String](class_string.md) | `scene_name` | `""` |
| [bool](class_bool.md) | `use_named_skin_binds` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_used_extension(extension_name: String, required: bool)` |
| [int](class_int.md) | `append_data_to_buffers(data: PackedByteArray, deduplication: bool)` |
| [int](class_int.md) | `append_gltf_node(gltf_node: GLTFNode, godot_scene_node: Node, parent_node_index: int)` |
| `GLTFAccessor[]` | `get_accessors() const` |
| [Variant](class_variant.md) | `get_additional_data(extension_name: StringName) const` |
| [AnimationPlayer](class_animationplayer.md) | `get_animation_player(anim_player_index: int) const` |
| [int](class_int.md) | `get_animation_players_count(anim_player_index: int) const` |
| `GLTFAnimation[]` | `get_animations() const` |
| `GLTFBufferView[]` | `get_buffer_views() const` |
| `GLTFCamera[]` | `get_cameras() const` |
| [int](class_int.md) | `get_handle_binary_image() const` |
| `Texture2D[]` | `get_images() const` |
| `GLTFLight[]` | `get_lights() const` |
| `Material[]` | `get_materials() const` |
| `GLTFMesh[]` | `get_meshes() const` |
| [int](class_int.md) | `get_node_index(scene_node: Node) const` |
| `GLTFNode[]` | `get_nodes() const` |
| [Node](class_node.md) | `get_scene_node(gltf_node_index: int) const` |
| `GLTFSkeleton[]` | `get_skeletons() const` |
| `GLTFSkin[]` | `get_skins() const` |
| `GLTFTextureSampler[]` | `get_texture_samplers() const` |
| `GLTFTexture[]` | `get_textures() const` |
| `String[]` | `get_unique_animation_names() const` |
| `String[]` | `get_unique_names() const` |
| `void` | `set_accessors(accessors: GLTFAccessor[])` |
| `void` | `set_additional_data(extension_name: StringName, additional_data: Variant)` |
| `void` | `set_animations(animations: GLTFAnimation[])` |
| `void` | `set_buffer_views(buffer_views: GLTFBufferView[])` |
| `void` | `set_cameras(cameras: GLTFCamera[])` |
| `void` | `set_handle_binary_image(method: int)` |
| `void` | `set_images(images: Texture2D[])` |
| `void` | `set_lights(lights: GLTFLight[])` |
| `void` | `set_materials(materials: Material[])` |
| `void` | `set_meshes(meshes: GLTFMesh[])` |
| `void` | `set_nodes(nodes: GLTFNode[])` |
| `void` | `set_skeletons(skeletons: GLTFSkeleton[])` |
| `void` | `set_skins(skins: GLTFSkin[])` |
| `void` | `set_texture_samplers(texture_samplers: GLTFTextureSampler[])` |
| `void` | `set_textures(textures: GLTFTexture[])` |
| `void` | `set_unique_animation_names(unique_animation_names: String[])` |
| `void` | `set_unique_names(unique_names: String[])` |

## Enumerations & Constants

- [HandleBinaryImageMode] `HANDLE_BINARY_IMAGE_MODE_DISCARD_TEXTURES = 0` — When importing a glTF file with embedded binary images, discards all images and uses untextured materials in their place. Images stored as separate files in the `res://` folder are not affected by this; those will be used as Bolu imported them.
- [HandleBinaryImageMode] `HANDLE_BINARY_IMAGE_MODE_EXTRACT_TEXTURES = 1` — When importing a glTF file with embedded binary images, extracts them and saves them to their own files. This allows the image to be imported by Bolu's image importer, which can then have their import options customized by the user, including optionally compressing the image to VRAM texture formats.
			This will save the images's bytes exactly as-is, without recompression. For image formats supplied by glTF extensions, the file will have a filename ending with the file extension supplied by `GLTFDocumentExtension._get_image_file_extension` of the extension class.
			**Note:** This option is editor-only. At runtime, this acts the same as `HANDLE_BINARY_IMAGE_MODE_EMBED_AS_UNCOMPRESSED`.
- [HandleBinaryImageMode] `HANDLE_BINARY_IMAGE_MODE_EMBED_AS_BASISU = 2` — When importing a glTF file with embedded binary images, embeds textures VRAM compressed with Basis Universal into the generated scene. Images stored as separate files in the `res://` folder are not affected by this; those will be used as Bolu imported them.
- [HandleBinaryImageMode] `HANDLE_BINARY_IMAGE_MODE_EMBED_AS_UNCOMPRESSED = 3` — When importing a glTF file with embedded binary images, embeds textures compressed losslessly into the generated scene. Images stored as separate files in the `res://` folder are not affected by this; those will be used as Bolu imported them.
- `HANDLE_BINARY_DISCARD_TEXTURES = 0` — Discards all embedded textures and uses untextured materials.
- `HANDLE_BINARY_EXTRACT_TEXTURES = 1` — Extracts embedded textures to be reimported and compressed. Editor only. Acts as uncompressed at runtime.
- `HANDLE_BINARY_EMBED_AS_BASISU = 2` — Embeds textures VRAM compressed with Basis Universal into the generated scene.
- `HANDLE_BINARY_EMBED_AS_UNCOMPRESSED = 3` — Embeds textures compressed losslessly into the generated scene, matching old behavior.

## Property Descriptions

### `bake_fps` (`float`)

The baking fps of the animation for either import or export.

### `base_path` (`String`)

The folder path associated with this glTF data. This is used to find other files the glTF file references, like images or binary buffers. This will be set during import when appending from a file, and will be set during export when writing to a file.

### `copyright` (`String`)

The copyright string in the asset header of the glTF file. This is set during import if present and export if non-empty. See the glTF asset header documentation for more information.

### `filename` (`String`)

The file name associated with this glTF data. If it ends with `.gltf`, this is text-based glTF, otherwise this is binary GLB. This will be set during import when appending from a file, and will be set during export when writing to a file. If writing to a buffer, this will be an empty string.

### `glb_data` (`PackedByteArray`)

The binary buffer attached to a .glb file.

### `handle_binary_image_mode` (`int`)

When importing a glTF file with unimported raw binary images embedded inside of binary blob buffers, in data URIs, or separate files not imported by Bolu, this controls how the images are handled. Images can be discarded, saved as separate files, or embedded in the scene lossily or losslessly. See `HandleBinaryImageMode` for options.
			This property does nothing for image files in the `res://` folder imported by Bolu, as those are handled by Bolu's image importer directly, and then the Bolu scene generated from the glTF file will use the images as Bolu imported them.

### `import_as_skeleton_bones` (`bool`)

If `true`, forces all GLTFNodes in the document to be bones of a single [Skeleton3D](class_skeleton3d.md) Bolu node.

### `json` (`Dictionary`)

The original raw JSON document corresponding to this GLTFState.

### `root_nodes` (`PackedInt32Array`)

The root nodes of the glTF file. Typically, a glTF file will only have one scene, and therefore one root node. However, a glTF file may have multiple scenes and therefore multiple root nodes, which will be generated as siblings of each other and as children of the root node of the generated Bolu scene.

### `scene_name` (`String`)

The name of the scene. When importing, if not specified, this will be the file name. When exporting, if specified, the scene name will be saved to the glTF file.

## Method Descriptions

### `add_used_extension(extension_name: String, required: bool)`

Appends an extension to the list of extensions used by this glTF file during serialization. If `required` is `true`, the extension will also be added to the list of required extensions. Do not run this in `GLTFDocumentExtension._export_post`, as that stage is too late to add extensions. The final list is sorted alphabetically.

### `append_data_to_buffers(data: PackedByteArray, deduplication: bool)`

Appends the given byte array `data` to the buffers and creates a [GLTFBufferView](class_gltfbufferview.md) for it. The index of the destination [GLTFBufferView](class_gltfbufferview.md) is returned. If `deduplication` is `true`, the buffers are first searched for duplicate data, otherwise new bytes are always appended.

### `append_gltf_node(gltf_node: GLTFNode, godot_scene_node: Node, parent_node_index: int)`

Appends the given [GLTFNode](class_gltfnode.md) to the state, and returns its new index. This can be used to export one Bolu node as multiple glTF nodes, or inject new glTF nodes at import time. On import, this must be called before `GLTFDocumentExtension._generate_scene_node` finishes for the parent node. On export, this must be called before `GLTFDocumentExtension._export_node` runs for the parent node.
				The `godot_scene_node` parameter is the Bolu scene node that corresponds to this glTF node. This is highly recommended to be set to a valid node, but may be `null` if there is no corresponding Bolu scene node. One Bolu scene node may be used for multiple glTF nodes, so if exporting multiple glTF nodes for one Bolu scene node, use the same Bolu scene node for each.
				The `parent_node_index` parameter is the index of the parent [GLTFNode](class_gltfnode.md) in the state. If `-1`, the node will be a root node, otherwise the new node will be added to the parent's list of children. The index will also be written to the `GLTFNode.parent` property of the new node.

### `get_additional_data(extension_name: StringName) const`

Gets additional arbitrary data in this [GLTFState](class_gltfstate.md) instance. This can be used to keep per-file state data in [GLTFDocumentExtension](class_gltfdocumentextension.md) classes, which is important because they are stateless.
				The argument should be the [GLTFDocumentExtension](class_gltfdocumentextension.md) name (does not have to match the extension name in the glTF file), and the return value can be anything you set. If nothing was set, the return value is `null`.

### `get_animation_player(anim_player_index: int) const`

Returns the [AnimationPlayer](class_animationplayer.md) node with the given index. These nodes are only used during the export process when converting Bolu [AnimationPlayer](class_animationplayer.md) nodes to glTF animations.

### `get_animation_players_count(anim_player_index: int) const`

Returns the number of [AnimationPlayer](class_animationplayer.md) nodes in this [GLTFState](class_gltfstate.md). These nodes are only used during the export process when converting Bolu [AnimationPlayer](class_animationplayer.md) nodes to glTF animations.

### `get_animations() const`

Returns an array of all [GLTFAnimation](class_gltfanimation.md)s in the glTF file. When importing, these will be generated as animations in an [AnimationPlayer](class_animationplayer.md) node. When exporting, these will be generated from Bolu [AnimationPlayer](class_animationplayer.md) nodes.

### `get_cameras() const`

Returns an array of all [GLTFCamera](class_gltfcamera.md)s in the glTF file. These are the cameras that the `GLTFNode.camera` index refers to.

### `get_handle_binary_image() const`

Deprecated untyped alias for `handle_binary_image_mode`. When importing a glTF file with unimported raw binary images embedded inside of binary blob buffers, in data URIs, or separate files not imported by Bolu, this controls how the images are handled.

### `get_images() const`

Gets the images of the glTF file as an array of [Texture2D](class_texture2d.md)s. These are the images that the `GLTFTexture.src_image` index refers to.

### `get_lights() const`

Returns an array of all [GLTFLight](class_gltflight.md)s in the glTF file. These are the lights that the `GLTFNode.light` index refers to.

### `get_meshes() const`

Returns an array of all [GLTFMesh](class_gltfmesh.md)es in the glTF file. These are the meshes that the `GLTFNode.mesh` index refers to.

### `get_node_index(scene_node: Node) const`

Returns the index of the [GLTFNode](class_gltfnode.md) corresponding to this Bolu scene node. This is the inverse of `get_scene_node`. Useful during the export process.
				**Note:** Not every Bolu scene node will have a corresponding [GLTFNode](class_gltfnode.md), and not every [GLTFNode](class_gltfnode.md) will have a scene node generated. If there is no [GLTFNode](class_gltfnode.md) index for this scene node, `-1` is returned.

### `get_nodes() const`

Returns an array of all [GLTFNode](class_gltfnode.md)s in the glTF file. These are the nodes that `GLTFNode.children` and `root_nodes` refer to. This includes nodes that may not be generated in the Bolu scene, or nodes that may generate multiple Bolu scene nodes.

### `get_scene_node(gltf_node_index: int) const`

Returns the Bolu scene node that corresponds to the same index as the [GLTFNode](class_gltfnode.md) it was generated from. This is the inverse of `get_node_index`. Useful during the import process.
				**Note:** Not every [GLTFNode](class_gltfnode.md) will have a scene node generated, and not every generated scene node will have a corresponding [GLTFNode](class_gltfnode.md). If there is no scene node for this [GLTFNode](class_gltfnode.md) index, `null` is returned.

### `get_skeletons() const`

Returns an array of all [GLTFSkeleton](class_gltfskeleton.md)s in the glTF file. These are the skeletons that the `GLTFNode.skeleton` index refers to.

### `get_skins() const`

Returns an array of all [GLTFSkin](class_gltfskin.md)s in the glTF file. These are the skins that the `GLTFNode.skin` index refers to.

### `get_texture_samplers() const`

Retrieves the array of texture samplers that are used by the textures contained in the glTF.

### `get_unique_animation_names() const`

Returns an array of unique animation names. This is only used during the import process.

### `get_unique_names() const`

Returns an array of unique node names. This is used in both the import process and export process.

### `set_additional_data(extension_name: StringName, additional_data: Variant)`

Sets additional arbitrary data in this [GLTFState](class_gltfstate.md) instance. This can be used to keep per-file state data in [GLTFDocumentExtension](class_gltfdocumentextension.md) classes, which is important because they are stateless.
				The first argument should be the [GLTFDocumentExtension](class_gltfdocumentextension.md) name (does not have to match the extension name in the glTF file), and the second argument can be anything you want.

### `set_animations(animations: GLTFAnimation[])`

Sets the [GLTFAnimation](class_gltfanimation.md)s in the state. When importing, these will be generated as animations in an [AnimationPlayer](class_animationplayer.md) node. When exporting, these will be generated from Bolu [AnimationPlayer](class_animationplayer.md) nodes.

### `set_cameras(cameras: GLTFCamera[])`

Sets the [GLTFCamera](class_gltfcamera.md)s in the state. These are the cameras that the `GLTFNode.camera` index refers to.

### `set_handle_binary_image(method: int)`

Deprecated untyped alias for `handle_binary_image_mode`. When importing a glTF file with unimported raw binary images embedded inside of binary blob buffers, in data URIs, or separate files not imported by Bolu, this controls how the images are handled.

### `set_images(images: Texture2D[])`

Sets the images in the state stored as an array of [Texture2D](class_texture2d.md)s. This can be used during export. These are the images that the `GLTFTexture.src_image` index refers to.

### `set_lights(lights: GLTFLight[])`

Sets the [GLTFLight](class_gltflight.md)s in the state. These are the lights that the `GLTFNode.light` index refers to.

### `set_meshes(meshes: GLTFMesh[])`

Sets the [GLTFMesh](class_gltfmesh.md)es in the state. These are the meshes that the `GLTFNode.mesh` index refers to.

### `set_nodes(nodes: GLTFNode[])`

Sets the [GLTFNode](class_gltfnode.md)s in the state. These are the nodes that `GLTFNode.children` and `root_nodes` refer to. Some of the nodes set here may not be generated in the Bolu scene, or may generate multiple Bolu scene nodes.

### `set_skeletons(skeletons: GLTFSkeleton[])`

Sets the [GLTFSkeleton](class_gltfskeleton.md)s in the state. These are the skeletons that the `GLTFNode.skeleton` index refers to.

### `set_skins(skins: GLTFSkin[])`

Sets the [GLTFSkin](class_gltfskin.md)s in the state. These are the skins that the `GLTFNode.skin` index refers to.

### `set_texture_samplers(texture_samplers: GLTFTextureSampler[])`

Sets the array of texture samplers that are used by the textures contained in the glTF.

### `set_unique_animation_names(unique_animation_names: String[])`

Sets the unique animation names in the state. This is only used during the import process.

### `set_unique_names(unique_names: String[])`

Sets the unique node names in the state. This is used in both the import process and export process.

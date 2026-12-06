# GLTFDocument

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Class for importing and exporting glTF files in and out of Bolu.**

## Description

GLTFDocument supports reading data from a glTF file, buffer, or Bolu scene. This data can then be written to the filesystem, buffer, or used to create a Bolu scene.
		All of the data in a glTF scene is stored in the [GLTFState](class_gltfstate.md) class. GLTFDocument processes state objects, but does not contain any scene data itself. GLTFDocument has member variables to store export configuration settings such as the image format, but is otherwise stateless. Multiple scenes can be processed with the same settings using the same GLTFDocument object and different [GLTFState](class_gltfstate.md) objects.
		GLTFDocument can be extended with arbitrary functionality by extending the [GLTFDocumentExtension](class_gltfdocumentextension.md) class and registering it with GLTFDocument via `register_gltf_document_extension`. This allows for custom data to be imported and exported.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [String](class_string.md) | `fallback_image_format` | `"None"` |
| [float](class_float.md) | `fallback_image_quality` | `0.25` |
| [String](class_string.md) | `image_format` | `"PNG"` |
| [float](class_float.md) | `lossy_quality` | `0.75` |
| [int](class_int.md) | `root_node_mode` | `0` |
| [int](class_int.md) | `texture_map_mode` | `1` |
| [int](class_int.md) | `visibility_mode` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [int](class_int.md) | `append_from_buffer(bytes: PackedByteArray, base_path: String, state: GLTFState, flags: int = 0)` |
| [int](class_int.md) | `append_from_file(path: String, state: GLTFState, flags: int = 0, base_path: String = "")` |
| [int](class_int.md) | `append_from_scene(node: Node, state: GLTFState, flags: int = 0)` |
| [GLTFObjectModelProperty](class_gltfobjectmodelproperty.md) | `export_object_model_property(state: GLTFState, node_path: NodePath, godot_node: Node, gltf_node_index: int) static` |
| [PackedByteArray](class_packedbytearray.md) | `generate_buffer(state: GLTFState)` |
| [Node](class_node.md) | `generate_scene(state: GLTFState, bake_fps: float = 30, trimming: bool = false, remove_immutable_tracks: bool = true)` |
| [PackedStringArray](class_packedstringarray.md) | `get_supported_gltf_extensions() static` |
| [GLTFObjectModelProperty](class_gltfobjectmodelproperty.md) | `import_object_model_property(state: GLTFState, json_pointer: String) static` |
| `void` | `register_gltf_document_extension(extension: GLTFDocumentExtension, first_priority: bool = false) static` |
| `void` | `unregister_gltf_document_extension(extension: GLTFDocumentExtension) static` |
| [int](class_int.md) | `write_to_filesystem(state: GLTFState, path: String)` |

## Enumerations & Constants

- [RootNodeMode] `ROOT_NODE_MODE_SINGLE_ROOT = 0` — Treat the Bolu scene's root node as the root node of the glTF file, and mark it as the single root node via the `GODOT_single_root` glTF extension. This will be parsed the same as `ROOT_NODE_MODE_KEEP_ROOT` if the implementation does not support `GODOT_single_root`.
- [RootNodeMode] `ROOT_NODE_MODE_KEEP_ROOT = 1` — Treat the Bolu scene's root node as the root node of the glTF file, but do not mark it as anything special. An extra root node will be generated when importing into Bolu. This uses only vanilla glTF features. This is equivalent to the behavior in Bolu 4.1 and earlier.
- [RootNodeMode] `ROOT_NODE_MODE_MULTI_ROOT = 2` — Treat the Bolu scene's root node as the name of the glTF scene, and add all of its children as root nodes of the glTF file. This uses only vanilla glTF features. This avoids an extra root node, but only the name of the Bolu scene's root node will be preserved, as it will not be saved as a node.
- [TextureMapMode] `TEXTURE_MAP_MODE_DO_NOT_REMAP = 0` — Import the texture maps in the glTF file as they are, without trying to fit them into specific texture slots suitable for Bolu's built-in materials. This may be desirable if using the glTF file with custom shaders, but may not display correctly with Bolu's built-in materials. This is equivalent to the behavior in Bolu 4.6 and earlier.
- [TextureMapMode] `TEXTURE_MAP_MODE_REMAP_TO_STANDARD_MATERIAL = 1` — Import the texture maps in the glTF file remapped to the most suitable texture slots based on Bolu's [StandardMaterial3D](class_standardmaterial3d.md) class. This is the default behavior.
- [VisibilityMode] `VISIBILITY_MODE_INCLUDE_REQUIRED = 0` — If the scene contains any non-visible nodes, include them, mark them as non-visible with `KHR_node_visibility`, and require that importers respect their non-visibility. Downside: If the importer does not support `KHR_node_visibility`, the file cannot be imported.
- [VisibilityMode] `VISIBILITY_MODE_INCLUDE_OPTIONAL = 1` — If the scene contains any non-visible nodes, include them, mark them as non-visible with `KHR_node_visibility`, and do not impose any requirements on importers. Downside: If the importer does not support `KHR_node_visibility`, invisible objects will be visible.
- [VisibilityMode] `VISIBILITY_MODE_EXCLUDE = 2` — If the scene contains any non-visible nodes, do not include them in the export. This is the same as the behavior in Bolu 4.4 and earlier. Downside: Invisible nodes will not exist in the exported file.
- [ImportFlags] `IMPORT_FLAG_GENERATE_TANGENT_ARRAYS = 8` — If `true`, generate vertex tangents using `Mikktspace`(http://www.mikktspace.com/) if the input meshes don't have tangent data. When possible, it's recommended to let the 3D modeling software generate tangents on export instead of relying on this option. Tangents are required for correct display of normal and height maps, along with any material/shader features that require tangents.
			If you don't need material features that require tangents, disabling this can reduce output file size and speed up importing if the source 3D file doesn't contain tangents.
- [ImportFlags] `IMPORT_FLAG_USE_NAMED_SKIN_BINDS = 16` — If checked, use named [Skin](class_skin.md)s for animation. The [MeshInstance3D](class_meshinstance3d.md) node contains 3 properties of relevance here: a skeleton [NodePath](class_nodepath.md) pointing to the [Skeleton3D](class_skeleton3d.md) node (usually `..`), a mesh, and a skin:
			- The [Skeleton3D](class_skeleton3d.md) node contains a list of bones with names, their pose and rest, a name, and a parent bone.
			- The mesh is all of the raw vertex data needed to display a mesh. In terms of the mesh, it knows how vertices are weight-painted and uses some internal numbering often imported from 3D modeling software.
			- The skin contains the information necessary to bind this mesh onto this Skeleton3D. For each of the internal bone IDs chosen by the 3D modeling software, it contains two things. Firstly, a matrix known as the Bind Pose Matrix, Inverse Bind Matrix, or IBM for short. Secondly, the [Skin](class_skin.md) contains each bone's name (if this flag is enabled), or the bone's index within the [Skeleton3D](class_skeleton3d.md) list (if this flag is disabled).
			Together, this information is enough to tell Bolu how to use the bone poses in the [Skeleton3D](class_skeleton3d.md) node to render the mesh from each [MeshInstance3D](class_meshinstance3d.md). Note that each [MeshInstance3D](class_meshinstance3d.md) may share binds, as is common in models exported from Blender, or each [MeshInstance3D](class_meshinstance3d.md) may use a separate [Skin](class_skin.md) object, as is common in models exported from other tools such as Maya.
- [ImportFlags] `IMPORT_FLAG_DISCARD_MESHES_AND_MATERIALS = 32` — Ignore meshes and materials on import. When importing a scene as an [AnimationLibrary](class_animationlibrary.md), this flag is always enabled.
- [ImportFlags] `IMPORT_FLAG_FORCE_DISABLE_MESH_COMPRESSION = 64` — If `true`, mesh compression will not be used. Consider enabling if you notice blocky artifacts in your mesh normals or UVs, or if you have meshes that are larger than a few thousand meters in each direction.

## Property Descriptions

### `fallback_image_format` (`String`)

The user-friendly name of the fallback image format. This is used when exporting the glTF file, including writing to a file and writing to a byte array.
			This property may only be one of "None", "PNG", or "JPEG", and is only used when the `image_format` is not one of "None", "PNG", or "JPEG". If having multiple extension image formats is desired, that can be done using a [GLTFDocumentExtension](class_gltfdocumentextension.md) class - this property only covers the use case of providing a base glTF fallback image when using a custom image format.

### `fallback_image_quality` (`float`)

The quality of the fallback image, if any. For PNG files, this downscales the image on both dimensions by this factor. For JPEG files, this is the lossy quality of the image. A low value is recommended, since including multiple high quality images in a glTF file defeats the file size gains of using a more efficient image format.

### `image_format` (`String`)

The user-friendly name of the export image format. This is used when exporting the glTF file, including writing to a file and writing to a byte array.
			By default, Bolu allows the following options: "None", "PNG", "JPEG", "Lossless WebP", and "Lossy WebP". Support for more image formats can be added in [GLTFDocumentExtension](class_gltfdocumentextension.md) classes. A single extension class can provide multiple options for the specific format to use, or even an option that uses multiple formats at once.

### `lossy_quality` (`float`)

If `image_format` is a lossy image format, this determines the lossy quality of the image. On a range of `0.0` to `1.0`, where `0.0` is the lowest quality and `1.0` is the highest quality. A lossy quality of `1.0` is not the same as lossless.

### `root_node_mode` (`int`)

How to process the root node during export. The default and recommended value is `ROOT_NODE_MODE_SINGLE_ROOT`.
			**Note:** Regardless of how the glTF file is exported, when importing, the root node type and name can be overridden in the scene import settings tab.

### `texture_map_mode` (`int`)

How to handle texture maps during import. The default and recommended value is `TEXTURE_MAP_MODE_REMAP_TO_STANDARD_MATERIAL`, which automatically remaps from glTF's flexible texture map system to the more specific texture map slots in Bolu's [StandardMaterial3D](class_standardmaterial3d.md) class. Alternatively, `TEXTURE_MAP_MODE_DO_NOT_REMAP` can be used to preserve the original texture maps from the glTF file, which may be desirable if using the glTF file with custom shaders, but may not display correctly with Bolu's built-in materials.

### `visibility_mode` (`int`)

How to deal with node visibility during export. This setting does nothing if all nodes are visible. The default and recommended value is `VISIBILITY_MODE_INCLUDE_REQUIRED`, which uses the `KHR_node_visibility` extension.

## Method Descriptions

### `append_from_buffer(bytes: PackedByteArray, base_path: String, state: GLTFState, flags: int = 0)`

Takes a [PackedByteArray](class_packedbytearray.md) defining a glTF and imports the data to the given [GLTFState](class_gltfstate.md) object through the `state` parameter.
				**Note:** The `base_path` tells `append_from_buffer` where to find dependencies and can be empty.

### `append_from_file(path: String, state: GLTFState, flags: int = 0, base_path: String = "")`

Takes a path to a glTF file and imports the data at that file path to the given [GLTFState](class_gltfstate.md) object through the `state` parameter.
				**Note:** The `base_path` tells `append_from_file` where to find dependencies and can be empty.

### `append_from_scene(node: Node, state: GLTFState, flags: int = 0)`

Takes a Bolu Engine scene node and exports it and its descendants to the given [GLTFState](class_gltfstate.md) object through the `state` parameter.

### `export_object_model_property(state: GLTFState, node_path: NodePath, godot_node: Node, gltf_node_index: int) static`

Determines a mapping between the given Bolu `node_path` and the corresponding glTF Object Model JSON pointer(s) in the generated glTF file. The details of this mapping are returned in a [GLTFObjectModelProperty](class_gltfobjectmodelproperty.md) object. Additional mappings can be supplied via the `GLTFDocumentExtension._import_object_model_property` callback method.

### `generate_buffer(state: GLTFState)`

Takes a [GLTFState](class_gltfstate.md) object through the `state` parameter and returns a glTF [PackedByteArray](class_packedbytearray.md).

### `generate_scene(state: GLTFState, bake_fps: float = 30, trimming: bool = false, remove_immutable_tracks: bool = true)`

Takes a [GLTFState](class_gltfstate.md) object through the `state` parameter and returns a Bolu Engine scene node.
				The `bake_fps` parameter overrides the bake_fps in `state`.

### `get_supported_gltf_extensions() static`

Returns a list of all support glTF extensions, including extensions supported directly by the engine, and extensions supported by user plugins registering [GLTFDocumentExtension](class_gltfdocumentextension.md) classes.
				**Note:** If this method is run before a GLTFDocumentExtension is registered, its extensions won't be included in the list. Be sure to only run this method after all extensions are registered. If you run this when the engine starts, consider waiting a frame before calling this method to ensure all extensions are registered.

### `import_object_model_property(state: GLTFState, json_pointer: String) static`

Determines a mapping between the given glTF Object Model `json_pointer` and the corresponding Bolu node path(s) in the generated Bolu scene. The details of this mapping are returned in a [GLTFObjectModelProperty](class_gltfobjectmodelproperty.md) object. Additional mappings can be supplied via the `GLTFDocumentExtension._export_object_model_property` callback method.

### `register_gltf_document_extension(extension: GLTFDocumentExtension, first_priority: bool = false) static`

Registers the given [GLTFDocumentExtension](class_gltfdocumentextension.md) instance with GLTFDocument. If `first_priority` is `true`, this extension will be run first. Otherwise, it will be run last.
				**Note:** Like GLTFDocument itself, all GLTFDocumentExtension classes must be stateless in order to function properly. If you need to store data, use the `set_additional_data` and `get_additional_data` methods in [GLTFState](class_gltfstate.md) or [GLTFNode](class_gltfnode.md).

### `unregister_gltf_document_extension(extension: GLTFDocumentExtension) static`

Unregisters the given [GLTFDocumentExtension](class_gltfdocumentextension.md) instance.

### `write_to_filesystem(state: GLTFState, path: String)`

Takes a [GLTFState](class_gltfstate.md) object through the `state` parameter and writes a glTF file to the filesystem.
				**Note:** The extension of the glTF file determines if it is a .glb binary file or a .gltf text file.

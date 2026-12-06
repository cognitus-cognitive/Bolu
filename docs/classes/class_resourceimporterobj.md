# ResourceImporterOBJ

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [ResourceImporter](class_resourceimporter.md)

**Imports an OBJ 3D model as an independent [Mesh](class_mesh.md) or scene.**

## Description

Unlike [ResourceImporterScene](class_resourceimporterscene.md), [ResourceImporterOBJ](class_resourceimporterobj.md) will import a single [Mesh](class_mesh.md) resource by default instead of importing a [PackedScene](class_packedscene.md). This makes it easier to use the [Mesh](class_mesh.md) resource in nodes that expect direct [Mesh](class_mesh.md) resources, such as [GridMap](class_gridmap.md), [GPUParticles3D](class_gpuparticles3d.md) or [CPUParticles3D](class_cpuparticles3d.md). Note that it is still possible to save mesh resources from 3D scenes using the **Advanced Import Settings** dialog, regardless of the source format.
		See also [ResourceImporterScene](class_resourceimporterscene.md), which is used for more advanced 3D formats such as glTF.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `force_disable_mesh_compression` | `false` |
| [bool](class_bool.md) | `generate_lightmap_uv2` | `false` |
| [float](class_float.md) | `generate_lightmap_uv2_texel_size` | `0.2` |
| [bool](class_bool.md) | `generate_lods` | `true` |
| [bool](class_bool.md) | `generate_shadow_mesh` | `true` |
| [bool](class_bool.md) | `generate_tangents` | `true` |
| [Vector3](class_vector3.md) | `offset_mesh` | `Vector3(0, 0, 0)` |
| [Vector3](class_vector3.md) | `scale_mesh` | `Vector3(1, 1, 1)` |

## Property Descriptions

### `force_disable_mesh_compression` (`bool`)

If `true`, mesh compression will not be used. Consider enabling if you notice blocky artifacts in your mesh normals or UVs, or if you have meshes that are larger than a few thousand meters in each direction.

### `generate_lightmap_uv2` (`bool`)

If `true`, generates UV2 on import for [LightmapGI](class_lightmapgi.md) baking.

### `generate_lightmap_uv2_texel_size` (`float`)

Controls the size of each texel on the baked lightmap. A smaller value results in more precise lightmaps, at the cost of larger lightmap sizes and longer bake times.
			**Note:** Only effective if `generate_lightmap_uv2` is `true`.

### `generate_lods` (`bool`)

If `true`, generates lower detail variants of the mesh which will be displayed in the distance to improve rendering performance. Not all meshes benefit from LOD, especially if they are never rendered from far away. Disabling this can reduce output file size and speed up importing. See [Mesh level of detail (LOD)](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/3d/mesh_lod.html#doc-mesh-lod) for more information.

### `generate_shadow_mesh` (`bool`)

If `true`, enables the generation of shadow meshes on import. This optimizes shadow rendering without reducing quality by welding vertices together when possible. This in turn reduces the memory bandwidth required to render shadows. Shadow mesh generation currently doesn't support using a lower detail level than the source mesh (but shadow rendering will make use of LODs when relevant).

### `generate_tangents` (`bool`)

If `true`, generate vertex tangents using `Mikktspace`(http://www.mikktspace.com/) if the source mesh doesn't have tangent data. When possible, it's recommended to let the 3D modeling software generate tangents on export instead of relying on this option. Tangents are required for correct display of normal and height maps, along with any material/shader features that require tangents.
			If you don't need material features that require tangents, disabling this can reduce output file size and speed up importing if the source 3D file doesn't contain tangents.

### `offset_mesh` (`Vector3`)

Offsets the mesh's data by the specified value. This can be used to work around misaligned meshes without having to modify the source file.

### `scale_mesh` (`Vector3`)

Scales the mesh's data by the specified value. This can be used to work around misscaled meshes without having to modify the source file.

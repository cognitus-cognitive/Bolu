# VisualInstance3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**Parent of all visual 3D nodes.**

## Description

The [VisualInstance3D](class_visualinstance3d.md) is used to connect a resource to a visual representation. All visual 3D nodes inherit from the [VisualInstance3D](class_visualinstance3d.md). In general, you should not access the [VisualInstance3D](class_visualinstance3d.md) properties directly as they are accessed and managed by the nodes that inherit from [VisualInstance3D](class_visualinstance3d.md). [VisualInstance3D](class_visualinstance3d.md) is the node representation of the [RenderingServer](class_renderingserver.md) instance.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `layers` | `1` |
| [float](class_float.md) | `sorting_offset` | `0.0` |
| [bool](class_bool.md) | `sorting_use_aabb_center` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| [AABB](class_aabb.md) | `_get_aabb() virtual const` |
| [AABB](class_aabb.md) | `get_aabb() const` |
| [RID](class_rid.md) | `get_base() const` |
| [RID](class_rid.md) | `get_instance() const` |
| [bool](class_bool.md) | `get_layer_mask_value(layer_number: int) const` |
| `void` | `set_base(base: RID)` |
| `void` | `set_layer_mask_value(layer_number: int, value: bool)` |

## Property Descriptions

### `layers` (`int`)

The render layer(s) this [VisualInstance3D](class_visualinstance3d.md) is drawn on.
			This object will only be visible for [Camera3D](class_camera3d.md)s whose cull mask includes any of the render layers this [VisualInstance3D](class_visualinstance3d.md) is set to.
			For [Light3D](class_light3d.md)s, this can be used to control which [VisualInstance3D](class_visualinstance3d.md)s are affected by a specific light. For [GPUParticles3D](class_gpuparticles3d.md), this can be used to control which particles are effected by a specific attractor. For [Decal](class_decal.md)s, this can be used to control which [VisualInstance3D](class_visualinstance3d.md)s are affected by a specific decal.
			To adjust `layers` more easily using a script, use `get_layer_mask_value` and `set_layer_mask_value`.
			**Note:** [VoxelGI](class_voxelgi.md), SDFGI and [LightmapGI](class_lightmapgi.md) will always take all layers into account to determine what contributes to global illumination. If this is an issue, set `GeometryInstance3D.gi_mode` to `GeometryInstance3D.GI_MODE_DISABLED` for meshes and `Light3D.light_bake_mode` to `Light3D.BAKE_DISABLED` for lights to exclude them from global illumination.

### `sorting_offset` (`float`)

The amount by which the depth of this [VisualInstance3D](class_visualinstance3d.md) will be adjusted when sorting by depth. Uses the same units as the engine (which are typically meters). Adjusting it to a higher value will make the [VisualInstance3D](class_visualinstance3d.md) reliably draw on top of other [VisualInstance3D](class_visualinstance3d.md)s that are otherwise positioned at the same spot. To ensure it always draws on top of other objects around it (not positioned at the same spot), set the value to be greater than the distance between this [VisualInstance3D](class_visualinstance3d.md) and the other nearby [VisualInstance3D](class_visualinstance3d.md)s.

### `sorting_use_aabb_center` (`bool`)

If `true`, the object is sorted based on the [AABB](class_aabb.md) center. The object will be sorted based on the global position otherwise.
			The [AABB](class_aabb.md) center based sorting is generally more accurate for 3D models. The position based sorting instead allows to better control the drawing order when working with [GPUParticles3D](class_gpuparticles3d.md) and [CPUParticles3D](class_cpuparticles3d.md).

## Method Descriptions

### `get_aabb() const`

Returns the [AABB](class_aabb.md) (also known as the bounding box) for this [VisualInstance3D](class_visualinstance3d.md).

### `get_base() const`

Returns the RID of the resource associated with this [VisualInstance3D](class_visualinstance3d.md). For example, if the Node is a [MeshInstance3D](class_meshinstance3d.md), this will return the RID of the associated [Mesh](class_mesh.md).

### `get_instance() const`

Returns the RID of this instance. This RID is the same as the RID returned by `RenderingServer.instance_create`. This RID is needed if you want to call [RenderingServer](class_renderingserver.md) functions directly on this [VisualInstance3D](class_visualinstance3d.md).

### `get_layer_mask_value(layer_number: int) const`

Returns whether or not the specified layer of the `layers` is enabled, given a `layer_number` between 1 and 20.

### `set_base(base: RID)`

Sets the resource that is instantiated by this [VisualInstance3D](class_visualinstance3d.md), which changes how the engine handles the [VisualInstance3D](class_visualinstance3d.md) under the hood. Equivalent to `RenderingServer.instance_set_base`.

### `set_layer_mask_value(layer_number: int, value: bool)`

Based on `value`, enables or disables the specified layer in the `layers`, given a `layer_number` between 1 and 20.

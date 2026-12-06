# RenderingDevice

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Object](class_object.md)

**Abstraction for working with modern low-level graphics APIs.**

## Description

[RenderingDevice](class_renderingdevice.md) is an abstraction for working with modern low-level graphics APIs such as Vulkan. Compared to [RenderingServer](class_renderingserver.md) (which works with Bolu's own rendering subsystems), [RenderingDevice](class_renderingdevice.md) is much lower-level and allows working more directly with the underlying graphics APIs. [RenderingDevice](class_renderingdevice.md) is used in Bolu to provide support for several modern low-level graphics APIs while reducing the amount of code duplication required. [RenderingDevice](class_renderingdevice.md) can also be used in your own projects to perform things that are not exposed by [RenderingServer](class_renderingserver.md) or high-level nodes, such as using compute shaders.
		On startup, Bolu creates a global [RenderingDevice](class_renderingdevice.md) which can be retrieved using `RenderingServer.get_rendering_device`. This global [RenderingDevice](class_renderingdevice.md) performs drawing to the screen.
		**Local RenderingDevices:** Using `RenderingServer.create_local_rendering_device`, you can create "secondary" rendering devices to perform drawing and GPU compute operations on separate threads.
		**Note:** [RenderingDevice](class_renderingdevice.md) assumes intermediate knowledge of modern graphics APIs such as Vulkan, Direct3D 12, Metal or WebGPU. These graphics APIs are lower-level than OpenGL or Direct3D 11, requiring you to perform what was previously done by the graphics driver itself. If you have difficulty understanding the concepts used in this class, follow the [Vulkan Tutorial](https://vulkan-tutorial.com/) or [Vulkan Guide](https://vkguide.dev/). It's recommended to have existing modern OpenGL or Direct3D 11 knowledge before attempting to learn a low-level graphics API.
		**Note:** [RenderingDevice](class_renderingdevice.md) is not available when running in headless mode or when using the Compatibility rendering method.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `barrier(from: int = 32767, to: int = 32767)` |
| [int](class_int.md) | `blas_build(blas: RID)` |
| [RID](class_rid.md) | `blas_create(geometries: RDAccelerationStructureGeometry[], flags: int)` |
| [int](class_int.md) | `buffer_clear(buffer: RID, offset: int, size_bytes: int)` |
| [int](class_int.md) | `buffer_copy(src_buffer: RID, dst_buffer: RID, src_offset: int, dst_offset: int, size: int)` |
| [PackedByteArray](class_packedbytearray.md) | `buffer_get_data(buffer: RID, offset_bytes: int = 0, size_bytes: int = 0)` |
| [int](class_int.md) | `buffer_get_data_async(buffer: RID, callback: Callable, offset_bytes: int = 0, size_bytes: int = 0)` |
| [int](class_int.md) | `buffer_get_device_address(buffer: RID)` |
| [int](class_int.md) | `buffer_update(buffer: RID, offset: int, size_bytes: int, data: PackedByteArray)` |
| `void` | `capture_timestamp(name: String)` |
| `void` | `compute_list_add_barrier(compute_list: int)` |
| [int](class_int.md) | `compute_list_begin()` |
| `void` | `compute_list_bind_compute_pipeline(compute_list: int, compute_pipeline: RID)` |
| `void` | `compute_list_bind_uniform_set(compute_list: int, uniform_set: RID, set_index: int)` |
| `void` | `compute_list_dispatch(compute_list: int, x_groups: int, y_groups: int, z_groups: int)` |
| `void` | `compute_list_dispatch_indirect(compute_list: int, buffer: RID, offset: int)` |
| `void` | `compute_list_end()` |
| `void` | `compute_list_set_push_constant(compute_list: int, buffer: PackedByteArray, size_bytes: int)` |
| [RID](class_rid.md) | `compute_pipeline_create(shader: RID, specialization_constants: RDPipelineSpecializationConstant[] = [])` |
| [bool](class_bool.md) | `compute_pipeline_is_valid(compute_pipeline: RID)` |
| [RenderingDevice](class_renderingdevice.md) | `create_local_device()` |
| `void` | `draw_command_begin_label(name: String, color: Color)` |
| `void` | `draw_command_end_label()` |
| `void` | `draw_command_insert_label(name: String, color: Color)` |
| [int](class_int.md) | `draw_list_begin(framebuffer: RID, draw_flags: int = 0, clear_color_values: PackedColorArray = PackedColorArray(), clear_depth_value: float = 1.0, clear_stencil_value: int = 0, region: Rect2 = Rect2(0, 0, 0, 0), breadcrumb: int = 0)` |
| [int](class_int.md) | `draw_list_begin_for_screen(screen: int = 0, clear_color: Color = Color(0, 0, 0, 1))` |
| [PackedInt64Array](class_packedint64array.md) | `draw_list_begin_split(framebuffer: RID, splits: int, initial_color_action: int, final_color_action: int, initial_depth_action: int, final_depth_action: int, clear_color_values: PackedColorArray = PackedColorArray(), clear_depth: float = 1.0, clear_stencil: int = 0, region: Rect2 = Rect2(0, 0, 0, 0), storage_textures: RID[] = [])` |
| `void` | `draw_list_bind_index_array(draw_list: int, index_array: RID)` |
| `void` | `draw_list_bind_render_pipeline(draw_list: int, render_pipeline: RID)` |
| `void` | `draw_list_bind_uniform_set(draw_list: int, uniform_set: RID, set_index: int)` |
| `void` | `draw_list_bind_vertex_array(draw_list: int, vertex_array: RID)` |
| `void` | `draw_list_bind_vertex_buffers_format(draw_list: int, vertex_format: int, vertex_count: int, vertex_buffers: RID[], offsets: PackedInt64Array = PackedInt64Array())` |
| `void` | `draw_list_disable_scissor(draw_list: int)` |
| `void` | `draw_list_draw(draw_list: int, use_indices: bool, instances: int, procedural_vertex_count: int = 0)` |
| `void` | `draw_list_draw_indirect(draw_list: int, use_indices: bool, buffer: RID, offset: int = 0, draw_count: int = 1, stride: int = 0)` |
| `void` | `draw_list_enable_scissor(draw_list: int, rect: Rect2 = Rect2(0, 0, 0, 0))` |
| `void` | `draw_list_end()` |
| `void` | `draw_list_set_blend_constants(draw_list: int, color: Color)` |
| `void` | `draw_list_set_push_constant(draw_list: int, buffer: PackedByteArray, size_bytes: int)` |
| [int](class_int.md) | `draw_list_switch_to_next_pass()` |
| [PackedInt64Array](class_packedint64array.md) | `draw_list_switch_to_next_pass_split(splits: int)` |
| [RID](class_rid.md) | `framebuffer_create(textures: RID[], validate_with_format: int = -1, view_count: int = 1)` |
| [RID](class_rid.md) | `framebuffer_create_empty(size: Vector2i, samples: int = 0, validate_with_format: int = -1)` |
| [RID](class_rid.md) | `framebuffer_create_multipass(textures: RID[], passes: RDFramebufferPass[], validate_with_format: int = -1, view_count: int = 1)` |
| [int](class_int.md) | `framebuffer_format_create(attachments: RDAttachmentFormat[], view_count: int = 1)` |
| [int](class_int.md) | `framebuffer_format_create_empty(samples: int = 0)` |
| [int](class_int.md) | `framebuffer_format_create_multipass(attachments: RDAttachmentFormat[], passes: RDFramebufferPass[], view_count: int = 1)` |
| [int](class_int.md) | `framebuffer_format_get_texture_samples(format: int, render_pass: int = 0)` |
| [int](class_int.md) | `framebuffer_get_format(framebuffer: RID)` |
| [bool](class_bool.md) | `framebuffer_is_valid(framebuffer: RID) const` |
| `void` | `free_rid(rid: RID)` |
| `void` | `full_barrier()` |
| [int](class_int.md) | `get_captured_timestamp_cpu_time(index: int) const` |
| [int](class_int.md) | `get_captured_timestamp_gpu_time(index: int) const` |
| [String](class_string.md) | `get_captured_timestamp_name(index: int) const` |
| [int](class_int.md) | `get_captured_timestamps_count() const` |
| [int](class_int.md) | `get_captured_timestamps_frame() const` |
| [int](class_int.md) | `get_device_allocation_count() const` |
| [int](class_int.md) | `get_device_allocs_by_object_type(type: int) const` |
| [int](class_int.md) | `get_device_memory_by_object_type(type: int) const` |
| [String](class_string.md) | `get_device_name() const` |
| [String](class_string.md) | `get_device_pipeline_cache_uuid() const` |
| [int](class_int.md) | `get_device_total_memory() const` |
| [String](class_string.md) | `get_device_vendor_name() const` |
| [int](class_int.md) | `get_driver_allocation_count() const` |
| [int](class_int.md) | `get_driver_allocs_by_object_type(type: int) const` |
| [String](class_string.md) | `get_driver_and_device_memory_report() const` |
| [int](class_int.md) | `get_driver_memory_by_object_type(type: int) const` |
| [int](class_int.md) | `get_driver_resource(resource: int, rid: RID, index: int)` |
| [int](class_int.md) | `get_driver_total_memory() const` |
| [int](class_int.md) | `get_frame_delay() const` |
| [int](class_int.md) | `get_memory_usage(type: int) const` |
| [String](class_string.md) | `get_perf_report() const` |
| [String](class_string.md) | `get_tracked_object_name(type_index: int) const` |
| [int](class_int.md) | `get_tracked_object_type_count() const` |
| [bool](class_bool.md) | `has_feature(feature: int) const` |
| [RID](class_rid.md) | `hit_sbt_create(raytracing_pipeline: RID, initial_hit_group_capacity: int)` |
| [int](class_int.md) | `hit_sbt_range_alloc(hit_sbt: RID, hit_group_count: int)` |
| [int](class_int.md) | `hit_sbt_range_free(hit_sbt: RID, range: int)` |
| [int](class_int.md) | `hit_sbt_range_update(hit_sbt: RID, range: int, offset: int, hit_group_indices: PackedInt32Array)` |
| [int](class_int.md) | `hit_sbt_set_pipeline(hit_sbt: RID, raytracing_pipeline: RID)` |
| [RID](class_rid.md) | `index_array_create(index_buffer: RID, index_offset: int, index_count: int)` |
| [RID](class_rid.md) | `index_buffer_create(size_indices: int, format: int, data: PackedByteArray = PackedByteArray(), use_restart_indices: bool = false, creation_bits: int = 0)` |
| [int](class_int.md) | `limit_get(limit: int) const` |
| [int](class_int.md) | `raytracing_list_begin()` |
| `void` | `raytracing_list_bind_raytracing_pipeline(raytracing_list: int, raytracing_pipeline: RID)` |
| `void` | `raytracing_list_bind_uniform_set(raytracing_list: int, uniform_set: RID, set_index: int)` |
| `void` | `raytracing_list_end()` |
| `void` | `raytracing_list_set_push_constant(raytracing_list: int, buffer: PackedByteArray, size_bytes: int)` |
| `void` | `raytracing_list_trace_rays(raytracing_list: int, raygen_shader_index: int, hit_sbt: RID, width: int, height: int, depth: int)` |
| [RID](class_rid.md) | `raytracing_pipeline_create(raygen_shaders: RDPipelineShader[], miss_shaders: RDPipelineShader[], hit_groups: RDHitGroup[], max_trace_recursion_depth: int)` |
| [bool](class_bool.md) | `raytracing_pipeline_is_valid(raytracing_pipeline: RID)` |
| [RID](class_rid.md) | `render_pipeline_create(shader: RID, framebuffer_format: int, vertex_format: int, primitive: int, rasterization_state: RDPipelineRasterizationState, multisample_state: RDPipelineMultisampleState, stencil_state: RDPipelineDepthStencilState, color_blend_state: RDPipelineColorBlendState, dynamic_state_flags: int = 0, for_render_pass: int = 0, specialization_constants: RDPipelineSpecializationConstant[] = [])` |
| [bool](class_bool.md) | `render_pipeline_is_valid(render_pipeline: RID)` |
| [RID](class_rid.md) | `sampler_create(state: RDSamplerState)` |
| [bool](class_bool.md) | `sampler_is_format_supported_for_filter(format: int, sampler_filter: int) const` |
| [int](class_int.md) | `screen_get_framebuffer_format(screen: int = 0) const` |
| [int](class_int.md) | `screen_get_height(screen: int = 0) const` |
| [int](class_int.md) | `screen_get_width(screen: int = 0) const` |
| `void` | `set_resource_name(id: RID, name: String)` |
| [PackedByteArray](class_packedbytearray.md) | `shader_compile_binary_from_spirv(spirv_data: RDShaderSPIRV, name: String = "")` |
| [RDShaderSPIRV](class_rdshaderspirv.md) | `shader_compile_spirv_from_source(shader_source: RDShaderSource, allow_cache: bool = true)` |
| [RID](class_rid.md) | `shader_create_from_bytecode(binary_data: PackedByteArray, placeholder_rid: RID = RID())` |
| [RID](class_rid.md) | `shader_create_from_spirv(spirv_data: RDShaderSPIRV, name: String = "")` |
| [RID](class_rid.md) | `shader_create_placeholder()` |
| [int](class_int.md) | `shader_get_vertex_input_attribute_mask(shader: RID)` |
| [RID](class_rid.md) | `storage_buffer_create(size_bytes: int, data: PackedByteArray = PackedByteArray(), usage: int = 0, creation_bits: int = 0)` |
| `void` | `submit()` |
| `void` | `sync()` |
| [RID](class_rid.md) | `texture_buffer_create(size_bytes: int, format: int, data: PackedByteArray = PackedByteArray())` |
| [int](class_int.md) | `texture_clear(texture: RID, color: Color, base_mipmap: int, mipmap_count: int, base_layer: int, layer_count: int)` |
| [int](class_int.md) | `texture_copy(from_texture: RID, to_texture: RID, from_pos: Vector3, to_pos: Vector3, size: Vector3, src_mipmap: int, dst_mipmap: int, src_layer: int, dst_layer: int)` |
| [RID](class_rid.md) | `texture_create(format: RDTextureFormat, view: RDTextureView, data: PackedByteArray[] = [])` |
| [RID](class_rid.md) | `texture_create_from_extension(type: int, format: int, samples: int, usage_flags: int, image: int, width: int, height: int, depth: int, layers: int, mipmaps: int = 1)` |
| [RID](class_rid.md) | `texture_create_shared(view: RDTextureView, with_texture: RID)` |
| [RID](class_rid.md) | `texture_create_shared_from_slice(view: RDTextureView, with_texture: RID, layer: int, mipmap: int, mipmaps: int = 1, slice_type: int = 0)` |
| [PackedByteArray](class_packedbytearray.md) | `texture_get_data(texture: RID, layer: int)` |
| [int](class_int.md) | `texture_get_data_async(texture: RID, layer: int, callback: Callable)` |
| [RDTextureFormat](class_rdtextureformat.md) | `texture_get_format(texture: RID)` |
| [int](class_int.md) | `texture_get_native_handle(texture: RID)` |
| [bool](class_bool.md) | `texture_is_discardable(texture: RID)` |
| [bool](class_bool.md) | `texture_is_format_supported_for_usage(format: int, usage_flags: int) const` |
| [bool](class_bool.md) | `texture_is_shared(texture: RID)` |
| [bool](class_bool.md) | `texture_is_valid(texture: RID)` |
| [int](class_int.md) | `texture_resolve_multisample(from_texture: RID, to_texture: RID)` |
| `void` | `texture_set_discardable(texture: RID, discardable: bool)` |
| [int](class_int.md) | `texture_update(texture: RID, layer: int, data: PackedByteArray)` |
| [int](class_int.md) | `tlas_build(tlas: RID, instances: RDAccelerationStructureInstance[])` |
| [RID](class_rid.md) | `tlas_create(max_instance_count: int, flags: int)` |
| [RID](class_rid.md) | `uniform_buffer_create(size_bytes: int, data: PackedByteArray = PackedByteArray(), creation_bits: int = 0)` |
| [RID](class_rid.md) | `uniform_set_create(uniforms: RDUniform[], shader: RID, shader_set: int)` |
| [bool](class_bool.md) | `uniform_set_is_valid(uniform_set: RID)` |
| [RID](class_rid.md) | `vertex_array_create(vertex_count: int, vertex_format: int, src_buffers: RID[], offsets: PackedInt64Array = PackedInt64Array())` |
| [RID](class_rid.md) | `vertex_buffer_create(size_bytes: int, data: PackedByteArray = PackedByteArray(), creation_bits: int = 0)` |
| [int](class_int.md) | `vertex_format_create(vertex_descriptions: RDVertexAttribute[])` |

## Enumerations & Constants

- [DeviceType] `DEVICE_TYPE_OTHER = 0` — Rendering device type does not match any of the other enum values or is unknown.
- [DeviceType] `DEVICE_TYPE_INTEGRATED_GPU = 1` — Rendering device is an integrated GPU, which is typically *(but not always)* slower than dedicated GPUs (`DEVICE_TYPE_DISCRETE_GPU`). On Android and iOS, the rendering device type is always considered to be `DEVICE_TYPE_INTEGRATED_GPU`.
- [DeviceType] `DEVICE_TYPE_DISCRETE_GPU = 2` — Rendering device is a dedicated GPU, which is typically *(but not always)* faster than integrated GPUs (`DEVICE_TYPE_INTEGRATED_GPU`).
- [DeviceType] `DEVICE_TYPE_VIRTUAL_GPU = 3` — Rendering device is an emulated GPU in a virtual environment. This is typically much slower than the host GPU, which means the expected performance level on a dedicated GPU will be roughly equivalent to `DEVICE_TYPE_INTEGRATED_GPU`. Virtual machine GPU passthrough (such as VFIO) will not report the device type as `DEVICE_TYPE_VIRTUAL_GPU`. Instead, the host GPU's device type will be reported as if the GPU was not emulated.
- [DeviceType] `DEVICE_TYPE_CPU = 4` — Rendering device is provided by software emulation (such as Lavapipe or `SwiftShader`(https://github.com/google/swiftshader)). This is the slowest kind of rendering device available; it's typically much slower than `DEVICE_TYPE_INTEGRATED_GPU`.
- [DeviceType] `DEVICE_TYPE_MAX = 5` — Represents the size of the `DeviceType` enum.
- [DriverResource] `DRIVER_RESOURCE_LOGICAL_DEVICE = 0` — Specific device object based on a physical device (`rid` parameter is ignored).
			- Vulkan: Vulkan device driver resource (`VkDevice`).
			- D3D12: D3D12 device driver resource (`ID3D12Device`).
			- Metal: Metal device driver resource (`MTLDevice`).
- [DriverResource] `DRIVER_RESOURCE_PHYSICAL_DEVICE = 1` — Physical device the specific logical device is based on (`rid` parameter is ignored).
			- Vulkan: `VkPhysicalDevice`.
			- D3D12: `IDXGIAdapter`.
- [DriverResource] `DRIVER_RESOURCE_TOPMOST_OBJECT = 2` — Top-most graphics API entry object (`rid` parameter is ignored).
			- Vulkan: `VkInstance`.
- [DriverResource] `DRIVER_RESOURCE_COMMAND_QUEUE = 3` — The main graphics-compute command queue (`rid` parameter is ignored).
			- Vulkan: `VkQueue`.
			- D3D12: `ID3D12CommandQueue`.
			- Metal: `MTLCommandQueue`.
- [DriverResource] `DRIVER_RESOURCE_QUEUE_FAMILY = 4` — The specific family the main queue belongs to (`rid` parameter is ignored).
			- Vulkan: The queue family index, a `uint32_t`.
- [DriverResource] `DRIVER_RESOURCE_TEXTURE = 5` — - Vulkan: `VkImage`.
			- D3D12: `ID3D12Resource`.
- [DriverResource] `DRIVER_RESOURCE_TEXTURE_VIEW = 6` — The view of an owned or shared texture.
			- Vulkan: `VkImageView`.
			- D3D12: `ID3D12Resource`.
- [DriverResource] `DRIVER_RESOURCE_TEXTURE_DATA_FORMAT = 7` — The native id of the data format of the texture.
			- Vulkan: `VkFormat`.
			- D3D12: `DXGI_FORMAT`.
- [DriverResource] `DRIVER_RESOURCE_SAMPLER = 8` — - Vulkan: `VkSampler`.
- [DriverResource] `DRIVER_RESOURCE_UNIFORM_SET = 9` — - Vulkan: `VkDescriptorSet`.
- [DriverResource] `DRIVER_RESOURCE_BUFFER = 10` — Buffer of any kind of (storage, vertex, etc.).
			- Vulkan: `VkBuffer`.
			- D3D12: `ID3D12Resource`.
- [DriverResource] `DRIVER_RESOURCE_COMPUTE_PIPELINE = 11` — - Vulkan: `VkPipeline`.
			- Metal: `MTLComputePipelineState`.
- [DriverResource] `DRIVER_RESOURCE_RENDER_PIPELINE = 12` — - Vulkan: `VkPipeline`.
			- Metal: `MTLRenderPipelineState`.
- [DriverResource] `DRIVER_RESOURCE_VULKAN_DEVICE = 0`
- [DriverResource] `DRIVER_RESOURCE_VULKAN_PHYSICAL_DEVICE = 1`
- [DriverResource] `DRIVER_RESOURCE_VULKAN_INSTANCE = 2`
- [DriverResource] `DRIVER_RESOURCE_VULKAN_QUEUE = 3`
- [DriverResource] `DRIVER_RESOURCE_VULKAN_QUEUE_FAMILY_INDEX = 4`
- [DriverResource] `DRIVER_RESOURCE_VULKAN_IMAGE = 5`
- [DriverResource] `DRIVER_RESOURCE_VULKAN_IMAGE_VIEW = 6`
- [DriverResource] `DRIVER_RESOURCE_VULKAN_IMAGE_NATIVE_TEXTURE_FORMAT = 7`
- [DriverResource] `DRIVER_RESOURCE_VULKAN_SAMPLER = 8`
- [DriverResource] `DRIVER_RESOURCE_VULKAN_DESCRIPTOR_SET = 9`
- [DriverResource] `DRIVER_RESOURCE_VULKAN_BUFFER = 10`
- [DriverResource] `DRIVER_RESOURCE_VULKAN_COMPUTE_PIPELINE = 11`
- [DriverResource] `DRIVER_RESOURCE_VULKAN_RENDER_PIPELINE = 12`
- [DataFormat] `DATA_FORMAT_R4G4_UNORM_PACK8 = 0` — 4-bit-per-channel red/green channel data format, packed into 8 bits. Values are in the `[0.0, 1.0]` range.
			**Note:** More information on all data formats can be found on the [Identification of formats](https://registry.khronos.org/vulkan/specs/1.1/html/vkspec.html#_identification_of_formats) section of the Vulkan specification, as well as the `VkFormat`(https://registry.khronos.org/vulkan/specs/1.3-extensions/man/html/VkFormat.html) enum.
- [DataFormat] `DATA_FORMAT_R4G4B4A4_UNORM_PACK16 = 1` — 4-bit-per-channel red/green/blue/alpha channel data format, packed into 16 bits. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_B4G4R4A4_UNORM_PACK16 = 2` — 4-bit-per-channel blue/green/red/alpha channel data format, packed into 16 bits. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R5G6B5_UNORM_PACK16 = 3` — Red/green/blue channel data format with 5 bits of red, 6 bits of green and 5 bits of blue, packed into 16 bits. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_B5G6R5_UNORM_PACK16 = 4` — Blue/green/red channel data format with 5 bits of blue, 6 bits of green and 5 bits of red, packed into 16 bits. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R5G5B5A1_UNORM_PACK16 = 5` — Red/green/blue/alpha channel data format with 5 bits of red, 6 bits of green, 5 bits of blue and 1 bit of alpha, packed into 16 bits. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_B5G5R5A1_UNORM_PACK16 = 6` — Blue/green/red/alpha channel data format with 5 bits of blue, 6 bits of green, 5 bits of red and 1 bit of alpha, packed into 16 bits. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_A1R5G5B5_UNORM_PACK16 = 7` — Alpha/red/green/blue channel data format with 1 bit of alpha, 5 bits of red, 6 bits of green and 5 bits of blue, packed into 16 bits. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R8_UNORM = 8` — 8-bit-per-channel unsigned floating-point red channel data format with normalized value. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R8_SNORM = 9` — 8-bit-per-channel signed floating-point red channel data format with normalized value. Values are in the `[-1.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R8_USCALED = 10` — 8-bit-per-channel unsigned floating-point red channel data format with scaled value (value is converted from integer to float). Values are in the `[0.0, 255.0]` range.
- [DataFormat] `DATA_FORMAT_R8_SSCALED = 11` — 8-bit-per-channel signed floating-point red channel data format with scaled value (value is converted from integer to float). Values are in the `[-127.0, 127.0]` range.
- [DataFormat] `DATA_FORMAT_R8_UINT = 12` — 8-bit-per-channel unsigned integer red channel data format. Values are in the `[0, 255]` range.
- [DataFormat] `DATA_FORMAT_R8_SINT = 13` — 8-bit-per-channel signed integer red channel data format. Values are in the `[-127, 127]` range.
- [DataFormat] `DATA_FORMAT_R8_SRGB = 14` — 8-bit-per-channel unsigned floating-point red channel data format with normalized value and nonlinear sRGB encoding. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R8G8_UNORM = 15` — 8-bit-per-channel unsigned floating-point red/green channel data format with normalized value. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R8G8_SNORM = 16` — 8-bit-per-channel signed floating-point red/green channel data format with normalized value. Values are in the `[-1.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R8G8_USCALED = 17` — 8-bit-per-channel unsigned floating-point red/green channel data format with scaled value (value is converted from integer to float). Values are in the `[0.0, 255.0]` range.
- [DataFormat] `DATA_FORMAT_R8G8_SSCALED = 18` — 8-bit-per-channel signed floating-point red/green channel data format with scaled value (value is converted from integer to float). Values are in the `[-127.0, 127.0]` range.
- [DataFormat] `DATA_FORMAT_R8G8_UINT = 19` — 8-bit-per-channel unsigned integer red/green channel data format. Values are in the `[0, 255]` range.
- [DataFormat] `DATA_FORMAT_R8G8_SINT = 20` — 8-bit-per-channel signed integer red/green channel data format. Values are in the `[-127, 127]` range.
- [DataFormat] `DATA_FORMAT_R8G8_SRGB = 21` — 8-bit-per-channel unsigned floating-point red/green channel data format with normalized value and nonlinear sRGB encoding. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R8G8B8_UNORM = 22` — 8-bit-per-channel unsigned floating-point red/green/blue channel data format with normalized value. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R8G8B8_SNORM = 23` — 8-bit-per-channel signed floating-point red/green/blue channel data format with normalized value. Values are in the `[-1.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R8G8B8_USCALED = 24` — 8-bit-per-channel unsigned floating-point red/green/blue channel data format with scaled value (value is converted from integer to float). Values are in the `[0.0, 255.0]` range.
- [DataFormat] `DATA_FORMAT_R8G8B8_SSCALED = 25` — 8-bit-per-channel signed floating-point red/green/blue channel data format with scaled value (value is converted from integer to float). Values are in the `[-127.0, 127.0]` range.
- [DataFormat] `DATA_FORMAT_R8G8B8_UINT = 26` — 8-bit-per-channel unsigned integer red/green/blue channel data format. Values are in the `[0, 255]` range.
- [DataFormat] `DATA_FORMAT_R8G8B8_SINT = 27` — 8-bit-per-channel signed integer red/green/blue channel data format. Values are in the `[-127, 127]` range.
- [DataFormat] `DATA_FORMAT_R8G8B8_SRGB = 28` — 8-bit-per-channel unsigned floating-point red/green/blue channel data format with normalized value and nonlinear sRGB encoding. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_B8G8R8_UNORM = 29` — 8-bit-per-channel unsigned floating-point blue/green/red channel data format with normalized value. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_B8G8R8_SNORM = 30` — 8-bit-per-channel signed floating-point blue/green/red channel data format with normalized value. Values are in the `[-1.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_B8G8R8_USCALED = 31` — 8-bit-per-channel unsigned floating-point blue/green/red channel data format with scaled value (value is converted from integer to float). Values are in the `[0.0, 255.0]` range.
- [DataFormat] `DATA_FORMAT_B8G8R8_SSCALED = 32` — 8-bit-per-channel signed floating-point blue/green/red channel data format with scaled value (value is converted from integer to float). Values are in the `[-127.0, 127.0]` range.
- [DataFormat] `DATA_FORMAT_B8G8R8_UINT = 33` — 8-bit-per-channel unsigned integer blue/green/red channel data format. Values are in the `[0, 255]` range.
- [DataFormat] `DATA_FORMAT_B8G8R8_SINT = 34` — 8-bit-per-channel signed integer blue/green/red channel data format. Values are in the `[-127, 127]` range.
- [DataFormat] `DATA_FORMAT_B8G8R8_SRGB = 35` — 8-bit-per-channel unsigned floating-point blue/green/red data format with normalized value and nonlinear sRGB encoding. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R8G8B8A8_UNORM = 36` — 8-bit-per-channel unsigned floating-point red/green/blue/alpha channel data format with normalized value. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R8G8B8A8_SNORM = 37` — 8-bit-per-channel signed floating-point red/green/blue/alpha channel data format with normalized value. Values are in the `[-1.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R8G8B8A8_USCALED = 38` — 8-bit-per-channel unsigned floating-point red/green/blue/alpha channel data format with scaled value (value is converted from integer to float). Values are in the `[0.0, 255.0]` range.
- [DataFormat] `DATA_FORMAT_R8G8B8A8_SSCALED = 39` — 8-bit-per-channel signed floating-point red/green/blue/alpha channel data format with scaled value (value is converted from integer to float). Values are in the `[-127.0, 127.0]` range.
- [DataFormat] `DATA_FORMAT_R8G8B8A8_UINT = 40` — 8-bit-per-channel unsigned integer red/green/blue/alpha channel data format. Values are in the `[0, 255]` range.
- [DataFormat] `DATA_FORMAT_R8G8B8A8_SINT = 41` — 8-bit-per-channel signed integer red/green/blue/alpha channel data format. Values are in the `[-127, 127]` range.
- [DataFormat] `DATA_FORMAT_R8G8B8A8_SRGB = 42` — 8-bit-per-channel unsigned floating-point red/green/blue/alpha channel data format with normalized value and nonlinear sRGB encoding. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_B8G8R8A8_UNORM = 43` — 8-bit-per-channel unsigned floating-point blue/green/red/alpha channel data format with normalized value. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_B8G8R8A8_SNORM = 44` — 8-bit-per-channel signed floating-point blue/green/red/alpha channel data format with normalized value. Values are in the `[-1.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_B8G8R8A8_USCALED = 45` — 8-bit-per-channel unsigned floating-point blue/green/red/alpha channel data format with scaled value (value is converted from integer to float). Values are in the `[0.0, 255.0]` range.
- [DataFormat] `DATA_FORMAT_B8G8R8A8_SSCALED = 46` — 8-bit-per-channel signed floating-point blue/green/red/alpha channel data format with scaled value (value is converted from integer to float). Values are in the `[-127.0, 127.0]` range.
- [DataFormat] `DATA_FORMAT_B8G8R8A8_UINT = 47` — 8-bit-per-channel unsigned integer blue/green/red/alpha channel data format. Values are in the `[0, 255]` range.
- [DataFormat] `DATA_FORMAT_B8G8R8A8_SINT = 48` — 8-bit-per-channel signed integer blue/green/red/alpha channel data format. Values are in the `[-127, 127]` range.
- [DataFormat] `DATA_FORMAT_B8G8R8A8_SRGB = 49` — 8-bit-per-channel unsigned floating-point blue/green/red/alpha channel data format with normalized value and nonlinear sRGB encoding. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_A8B8G8R8_UNORM_PACK32 = 50` — 8-bit-per-channel unsigned floating-point alpha/red/green/blue channel data format with normalized value, packed in 32 bits. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_A8B8G8R8_SNORM_PACK32 = 51` — 8-bit-per-channel signed floating-point alpha/red/green/blue channel data format with normalized value, packed in 32 bits. Values are in the `[-1.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_A8B8G8R8_USCALED_PACK32 = 52` — 8-bit-per-channel unsigned floating-point alpha/red/green/blue channel data format with scaled value (value is converted from integer to float), packed in 32 bits. Values are in the `[0.0, 255.0]` range.
- [DataFormat] `DATA_FORMAT_A8B8G8R8_SSCALED_PACK32 = 53` — 8-bit-per-channel signed floating-point alpha/red/green/blue channel data format with scaled value (value is converted from integer to float), packed in 32 bits. Values are in the `[-127.0, 127.0]` range.
- [DataFormat] `DATA_FORMAT_A8B8G8R8_UINT_PACK32 = 54` — 8-bit-per-channel unsigned integer alpha/red/green/blue channel data format, packed in 32 bits. Values are in the `[0, 255]` range.
- [DataFormat] `DATA_FORMAT_A8B8G8R8_SINT_PACK32 = 55` — 8-bit-per-channel signed integer alpha/red/green/blue channel data format, packed in 32 bits. Values are in the `[-127, 127]` range.
- [DataFormat] `DATA_FORMAT_A8B8G8R8_SRGB_PACK32 = 56` — 8-bit-per-channel unsigned floating-point alpha/red/green/blue channel data format with normalized value and nonlinear sRGB encoding, packed in 32 bits. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_A2R10G10B10_UNORM_PACK32 = 57` — Unsigned floating-point alpha/red/green/blue channel data format with normalized value, packed in 32 bits. Format contains 2 bits of alpha, 10 bits of red, 10 bits of green and 10 bits of blue. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_A2R10G10B10_SNORM_PACK32 = 58` — Signed floating-point alpha/red/green/blue channel data format with normalized value, packed in 32 bits. Format contains 2 bits of alpha, 10 bits of red, 10 bits of green and 10 bits of blue. Values are in the `[-1.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_A2R10G10B10_USCALED_PACK32 = 59` — Unsigned floating-point alpha/red/green/blue channel data format with normalized value, packed in 32 bits. Format contains 2 bits of alpha, 10 bits of red, 10 bits of green and 10 bits of blue. Values are in the `[0.0, 1023.0]` range for red/green/blue and `[0.0, 3.0]` for alpha.
- [DataFormat] `DATA_FORMAT_A2R10G10B10_SSCALED_PACK32 = 60` — Signed floating-point alpha/red/green/blue channel data format with normalized value, packed in 32 bits. Format contains 2 bits of alpha, 10 bits of red, 10 bits of green and 10 bits of blue. Values are in the `[-511.0, 511.0]` range for red/green/blue and `[-1.0, 1.0]` for alpha.
- [DataFormat] `DATA_FORMAT_A2R10G10B10_UINT_PACK32 = 61` — Unsigned integer alpha/red/green/blue channel data format with normalized value, packed in 32 bits. Format contains 2 bits of alpha, 10 bits of red, 10 bits of green and 10 bits of blue. Values are in the `[0, 1023]` range for red/green/blue and `[0, 3]` for alpha.
- [DataFormat] `DATA_FORMAT_A2R10G10B10_SINT_PACK32 = 62` — Signed integer alpha/red/green/blue channel data format with normalized value, packed in 32 bits. Format contains 2 bits of alpha, 10 bits of red, 10 bits of green and 10 bits of blue. Values are in the `[-511, 511]` range for red/green/blue and `[-1, 1]` for alpha.
- [DataFormat] `DATA_FORMAT_A2B10G10R10_UNORM_PACK32 = 63` — Unsigned floating-point alpha/blue/green/red channel data format with normalized value, packed in 32 bits. Format contains 2 bits of alpha, 10 bits of blue, 10 bits of green and 10 bits of red. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_A2B10G10R10_SNORM_PACK32 = 64` — Signed floating-point alpha/blue/green/red channel data format with normalized value, packed in 32 bits. Format contains 2 bits of alpha, 10 bits of blue, 10 bits of green and 10 bits of red. Values are in the `[-1.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_A2B10G10R10_USCALED_PACK32 = 65` — Unsigned floating-point alpha/blue/green/red channel data format with normalized value, packed in 32 bits. Format contains 2 bits of alpha, 10 bits of blue, 10 bits of green and 10 bits of red. Values are in the `[0.0, 1023.0]` range for blue/green/red and `[0.0, 3.0]` for alpha.
- [DataFormat] `DATA_FORMAT_A2B10G10R10_SSCALED_PACK32 = 66` — Signed floating-point alpha/blue/green/red channel data format with normalized value, packed in 32 bits. Format contains 2 bits of alpha, 10 bits of blue, 10 bits of green and 10 bits of red. Values are in the `[-511.0, 511.0]` range for blue/green/red and `[-1.0, 1.0]` for alpha.
- [DataFormat] `DATA_FORMAT_A2B10G10R10_UINT_PACK32 = 67` — Unsigned integer alpha/blue/green/red channel data format with normalized value, packed in 32 bits. Format contains 2 bits of alpha, 10 bits of blue, 10 bits of green and 10 bits of red. Values are in the `[0, 1023]` range for blue/green/red and `[0, 3]` for alpha.
- [DataFormat] `DATA_FORMAT_A2B10G10R10_SINT_PACK32 = 68` — Signed integer alpha/blue/green/red channel data format with normalized value, packed in 32 bits. Format contains 2 bits of alpha, 10 bits of blue, 10 bits of green and 10 bits of red. Values are in the `[-511, 511]` range for blue/green/red and `[-1, 1]` for alpha.
- [DataFormat] `DATA_FORMAT_R16_UNORM = 69` — 16-bit-per-channel unsigned floating-point red channel data format with normalized value. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R16_SNORM = 70` — 16-bit-per-channel signed floating-point red channel data format with normalized value. Values are in the `[-1.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R16_USCALED = 71` — 16-bit-per-channel unsigned floating-point red channel data format with scaled value (value is converted from integer to float). Values are in the `[0.0, 65535.0]` range.
- [DataFormat] `DATA_FORMAT_R16_SSCALED = 72` — 16-bit-per-channel signed floating-point red channel data format with scaled value (value is converted from integer to float). Values are in the `[-32767.0, 32767.0]` range.
- [DataFormat] `DATA_FORMAT_R16_UINT = 73` — 16-bit-per-channel unsigned integer red channel data format. Values are in the `[0.0, 65535]` range.
- [DataFormat] `DATA_FORMAT_R16_SINT = 74` — 16-bit-per-channel signed integer red channel data format. Values are in the `[-32767, 32767]` range.
- [DataFormat] `DATA_FORMAT_R16_SFLOAT = 75` — 16-bit-per-channel signed floating-point red channel data format with the value stored as-is.
- [DataFormat] `DATA_FORMAT_R16G16_UNORM = 76` — 16-bit-per-channel unsigned floating-point red/green channel data format with normalized value. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R16G16_SNORM = 77` — 16-bit-per-channel signed floating-point red/green channel data format with normalized value. Values are in the `[-1.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R16G16_USCALED = 78` — 16-bit-per-channel unsigned floating-point red/green channel data format with scaled value (value is converted from integer to float). Values are in the `[0.0, 65535.0]` range.
- [DataFormat] `DATA_FORMAT_R16G16_SSCALED = 79` — 16-bit-per-channel signed floating-point red/green channel data format with scaled value (value is converted from integer to float). Values are in the `[-32767.0, 32767.0]` range.
- [DataFormat] `DATA_FORMAT_R16G16_UINT = 80` — 16-bit-per-channel unsigned integer red/green channel data format. Values are in the `[0.0, 65535]` range.
- [DataFormat] `DATA_FORMAT_R16G16_SINT = 81` — 16-bit-per-channel signed integer red/green channel data format. Values are in the `[-32767, 32767]` range.
- [DataFormat] `DATA_FORMAT_R16G16_SFLOAT = 82` — 16-bit-per-channel signed floating-point red/green channel data format with the value stored as-is.
- [DataFormat] `DATA_FORMAT_R16G16B16_UNORM = 83` — 16-bit-per-channel unsigned floating-point red/green/blue channel data format with normalized value. Values are in the `[0.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R16G16B16_SNORM = 84` — 16-bit-per-channel signed floating-point red/green/blue channel data format with normalized value. Values are in the `[-1.0, 1.0]` range.
- [DataFormat] `DATA_FORMAT_R16G16B16_USCALED = 85` — 16-bit-per-channel unsigned floating-point red/green/blue channel data format with scaled value (value is converted from integer to float). Values are in the `[0.0, 65535.0]` range.
- [DataFormat] `DATA_FORMAT_R16G16B16_SSCALED = 86` — 16-bit-per-channel signed floating-point red/green/blue channel data format with scaled value (value is converted from integer to float). Values are in the `[-32767.0, 32767.0]` range.
- [DataFormat] `DATA_FORMAT_R16G16B16_UINT = 87` — 16-bit-per-channel unsigned integer red/green/blue channel data format. Values are in the `[0.0, 65535]` range.

## Method Descriptions

### `barrier(from: int = 32767, to: int = 32767)`

This method does nothing.

### `blas_build(blas: RID)`

Builds the `blas`.

### `blas_create(geometries: RDAccelerationStructureGeometry[], flags: int)`

Creates a new Bottom-Level Acceleration Structure (BLAS). It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.

### `buffer_clear(buffer: RID, offset: int, size_bytes: int)`

Clears the contents of the `buffer`, clearing `size_bytes` bytes, starting at `offset`.
				Prints an error if:
				- the size isn't a multiple of four
				- the region specified by `offset` + `size_bytes` exceeds the buffer
				- a draw list is currently active (created by `draw_list_begin`)
				- a compute list is currently active (created by `compute_list_begin`)

### `buffer_copy(src_buffer: RID, dst_buffer: RID, src_offset: int, dst_offset: int, size: int)`

Copies `size` bytes from the `src_buffer` at `src_offset` into `dst_buffer` at `dst_offset`.
				Prints an error if:
				- `size` exceeds the size of either `src_buffer` or `dst_buffer` at their corresponding offsets
				- a draw list is currently active (created by `draw_list_begin`)
				- a compute list is currently active (created by `compute_list_begin`)

### `buffer_get_data(buffer: RID, offset_bytes: int = 0, size_bytes: int = 0)`

Returns a copy of the data of the specified `buffer`, optionally `offset_bytes` and `size_bytes` can be set to copy only a portion of the buffer.
				**Note:** This method will block the GPU from working until the data is retrieved. Refer to `buffer_get_data_async` for an alternative that returns the data in more performant way.

### `buffer_get_data_async(buffer: RID, callback: Callable, offset_bytes: int = 0, size_bytes: int = 0)`

Asynchronous version of `buffer_get_data`. RenderingDevice will call `callback` in a certain amount of frames with the data the buffer had at the time of the request.
				**Note:** At the moment, the delay corresponds to the amount of frames specified by `ProjectSettings.rendering/rendering_device/vsync/frame_queue_size`.
				**Note:** Downloading large buffers can have a prohibitive cost for real-time even when using the asynchronous method due to hardware bandwidth limitations. When dealing with large resources, you can adjust settings such as `ProjectSettings.rendering/rendering_device/staging_buffer/block_size_kb` to improve the transfer speed at the cost of extra memory.
				
func _buffer_get_data_callback(array):
					value = array.decode_u32(0)

				...

				rd.buffer_get_data_async(buffer, _buffer_get_data_callback)

### `buffer_get_device_address(buffer: RID)`

Returns the address of the given `buffer` which can be passed to shaders in any way to access underlying data. Buffer must have been created with this feature enabled.
				**Note:** You must check that the GPU supports this functionality by calling `has_feature` with `SUPPORTS_BUFFER_DEVICE_ADDRESS` as a parameter.

### `buffer_update(buffer: RID, offset: int, size_bytes: int, data: PackedByteArray)`

Updates a region of `size_bytes` bytes, starting at `offset`, in the buffer, with the specified `data`.
				Prints an error if:
				- the region specified by `offset` + `size_bytes` exceeds the buffer
				- a draw list is currently active (created by `draw_list_begin`)
				- a compute list is currently active (created by `compute_list_begin`)

### `capture_timestamp(name: String)`

Creates a timestamp marker with the specified `name`. This is used for performance reporting with the `get_captured_timestamp_cpu_time`, `get_captured_timestamp_gpu_time` and `get_captured_timestamp_name` methods.

### `compute_list_add_barrier(compute_list: int)`

Raises a Vulkan compute barrier in the specified `compute_list`.

### `compute_list_begin()`

Starts a list of compute commands created with the `compute_*` methods. The returned value should be passed to other `compute_list_*` functions.
				Multiple compute lists cannot be created at the same time; you must finish the previous compute list first using `compute_list_end`.
				A simple compute operation might look like this (code is not a complete example):
				
var rd = RenderingDevice.new()
				var compute_list = rd.compute_list_begin()

				rd.compute_list_bind_compute_pipeline(compute_list, compute_shader_dilate_pipeline)
				rd.compute_list_bind_uniform_set(compute_list, compute_base_uniform_set, 0)
				rd.compute_list_bind_uniform_set(compute_list, dilate_uniform_set, 1)

				for i in atlas_slices:
					rd.compute_list_set_push_constant(compute_list, push_constant, push_constant.size())
					rd.compute_list_dispatch(compute_list, group_size.x, group_size.y, group_size.z)
					# No barrier, let them run all together.

				rd.compute_list_end()

### `compute_list_bind_compute_pipeline(compute_list: int, compute_pipeline: RID)`

Tells the GPU what compute pipeline to use when processing the compute list. If the shader has changed since the last time this function was called, Bolu will unbind all descriptor sets and will re-bind them inside `compute_list_dispatch`.

### `compute_list_bind_uniform_set(compute_list: int, uniform_set: RID, set_index: int)`

Binds the `uniform_set` to this `compute_list`. Bolu ensures that all textures in the uniform set have the correct Vulkan access masks. If Bolu had to change access masks of textures, it will raise a Vulkan image memory barrier.

### `compute_list_dispatch(compute_list: int, x_groups: int, y_groups: int, z_groups: int)`

Submits the compute list for processing on the GPU. This is the compute equivalent to `draw_list_draw`.

### `compute_list_dispatch_indirect(compute_list: int, buffer: RID, offset: int)`

Submits the compute list for processing on the GPU with the given group counts stored in the `buffer` at `offset`. Buffer must have been created with `STORAGE_BUFFER_USAGE_DISPATCH_INDIRECT` flag.

### `compute_list_end()`

Finishes a list of compute commands created with the `compute_*` methods.

### `compute_list_set_push_constant(compute_list: int, buffer: PackedByteArray, size_bytes: int)`

Sets the push constant data to `buffer` for the specified `compute_list`. The shader determines how this binary data is used. The buffer's size in bytes must also be specified in `size_bytes` (this can be obtained by calling the `PackedByteArray.size` method on the passed `buffer`).

### `compute_pipeline_create(shader: RID, specialization_constants: RDPipelineSpecializationConstant[] = [])`

Creates a new compute pipeline. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.
				This will be freed automatically when the `shader` is freed.

### `compute_pipeline_is_valid(compute_pipeline: RID)`

Returns `true` if the compute pipeline specified by the `compute_pipeline` RID is valid, `false` otherwise.

### `create_local_device()`

Create a new local [RenderingDevice](class_renderingdevice.md). This is most useful for performing compute operations on the GPU independently from the rest of the engine.

### `draw_command_begin_label(name: String, color: Color)`

Create a command buffer debug label region that can be displayed in third-party tools such as `RenderDoc`(https://renderdoc.org/). All regions must be ended with a `draw_command_end_label` call. When viewed from the linear series of submissions to a single queue, calls to `draw_command_begin_label` and `draw_command_end_label` must be matched and balanced.
				The `VK_EXT_DEBUG_UTILS_EXTENSION_NAME` Vulkan extension must be available and enabled for command buffer debug label region to work. See also `draw_command_end_label`.

### `draw_command_end_label()`

Ends the command buffer debug label region started by a `draw_command_begin_label` call.

### `draw_command_insert_label(name: String, color: Color)`

This method does nothing.

### `draw_list_begin(framebuffer: RID, draw_flags: int = 0, clear_color_values: PackedColorArray = PackedColorArray(), clear_depth_value: float = 1.0, clear_stencil_value: int = 0, region: Rect2 = Rect2(0, 0, 0, 0), breadcrumb: int = 0)`

Starts a list of raster drawing commands created with the `draw_*` methods. The returned value should be passed to other `draw_list_*` functions.
				Multiple draw lists cannot be created at the same time; you must finish the previous draw list first using `draw_list_end`.
				A simple drawing operation might look like this (code is not a complete example):
				
var rd = RenderingDevice.new()
				var clear_colors = PackedColorArray([Color(0, 0, 0, 0), Color(0, 0, 0, 0), Color(0, 0, 0, 0)])
				var draw_list = rd.draw_list_begin(framebuffers`i`, RenderingDevice.CLEAR_COLOR_ALL, clear_colors, true, 1.0f, true, 0, Rect2(), RenderingDevice.OPAQUE_PASS)

				# Draw opaque.
				rd.draw_list_bind_render_pipeline(draw_list, raster_pipeline)
				rd.draw_list_bind_uniform_set(draw_list, raster_base_uniform, 0)
				rd.draw_list_set_push_constant(draw_list, raster_push_constant, raster_push_constant.size())
				rd.draw_list_draw(draw_list, false, 1, slice_triangle_count`i` * 3)
				# Draw wire.
				rd.draw_list_bind_render_pipeline(draw_list, raster_pipeline_wire)
				rd.draw_list_bind_uniform_set(draw_list, raster_base_uniform, 0)
				rd.draw_list_set_push_constant(draw_list, raster_push_constant, raster_push_constant.size())
				rd.draw_list_draw(draw_list, false, 1, slice_triangle_count`i` * 3)

				rd.draw_list_end()

				The `draw_flags` indicates if the texture attachments of the framebuffer should be cleared or ignored. Only one of the two flags can be used for each individual attachment. Ignoring an attachment means that any contents that existed before the draw list will be completely discarded, reducing the memory bandwidth used by the render pass but producing garbage results if the pixels aren't replaced. The default behavior allows the engine to figure out the right operation to use if the texture is discardable, which can result in increased performance. See [RDTextureFormat](class_rdtextureformat.md) or `texture_set_discardable`.
				The `breadcrumb` parameter can be an arbitrary 32-bit integer that is useful to diagnose GPU crashes. If Bolu is built in dev or debug mode; when the GPU crashes Bolu will dump all shaders that were being executed at the time of the crash and the breadcrumb is useful to diagnose what passes did those shaders belong to.
				It does not affect rendering behavior and can be set to 0. It is recommended to use `BreadcrumbMarker` enumerations for consistency but it's not required. It is also possible to use bitwise operations to add extra data. e.g.
				
rd.draw_list_begin(fb`i`, RenderingDevice.CLEAR_COLOR_ALL, clear_colors, true, 1.0f, true, 0, Rect2(), RenderingDevice.OPAQUE_PASS | 5)

### `draw_list_begin_for_screen(screen: int = 0, clear_color: Color = Color(0, 0, 0, 1))`

High-level variant of `draw_list_begin`, with the parameters automatically being adjusted for drawing onto the window specified by the `screen` ID.
				**Note:** Cannot be used with local RenderingDevices, as these don't have a screen. If called on a local RenderingDevice, `draw_list_begin_for_screen` returns `INVALID_ID`.

### `draw_list_begin_split(framebuffer: RID, splits: int, initial_color_action: int, final_color_action: int, initial_depth_action: int, final_depth_action: int, clear_color_values: PackedColorArray = PackedColorArray(), clear_depth: float = 1.0, clear_stencil: int = 0, region: Rect2 = Rect2(0, 0, 0, 0), storage_textures: RID[] = [])`

This method does nothing and always returns an empty [PackedInt64Array](class_packedint64array.md).

### `draw_list_bind_index_array(draw_list: int, index_array: RID)`

Binds `index_array` to the specified `draw_list`.

### `draw_list_bind_render_pipeline(draw_list: int, render_pipeline: RID)`

Binds `render_pipeline` to the specified `draw_list`.

### `draw_list_bind_uniform_set(draw_list: int, uniform_set: RID, set_index: int)`

Binds `uniform_set` to the specified `draw_list`. A `set_index` must also be specified, which is an identifier starting from `0` that must match the one expected by the draw list.

### `draw_list_bind_vertex_array(draw_list: int, vertex_array: RID)`

Binds `vertex_array` to the specified `draw_list`.

### `draw_list_bind_vertex_buffers_format(draw_list: int, vertex_format: int, vertex_count: int, vertex_buffers: RID[], offsets: PackedInt64Array = PackedInt64Array())`

Binds a set of `vertex_buffers` directly to the specified `draw_list` using `vertex_format` without creating a vertex array RID. Provide the number of vertices in `vertex_count`; optional per-buffer byte `offsets` may also be supplied.

### `draw_list_disable_scissor(draw_list: int)`

Removes and disables the scissor rectangle for the specified `draw_list`. See also `draw_list_enable_scissor`.

### `draw_list_draw(draw_list: int, use_indices: bool, instances: int, procedural_vertex_count: int = 0)`

Submits `draw_list` for rendering on the GPU. This is the raster equivalent to `compute_list_dispatch`.

### `draw_list_draw_indirect(draw_list: int, use_indices: bool, buffer: RID, offset: int = 0, draw_count: int = 1, stride: int = 0)`

Submits `draw_list` for rendering on the GPU with the given parameters stored in the `buffer` at `offset`. Parameters being integers: vertex count, instance count, first vertex, first instance. And when using indices: index count, instance count, first index, vertex offset, first instance. Buffer must have been created with `STORAGE_BUFFER_USAGE_DISPATCH_INDIRECT` flag.

### `draw_list_enable_scissor(draw_list: int, rect: Rect2 = Rect2(0, 0, 0, 0))`

Creates a scissor rectangle and enables it for the specified `draw_list`. Scissor rectangles are used for clipping by discarding fragments that fall outside a specified rectangular portion of the screen. See also `draw_list_disable_scissor`.
				**Note:** The specified `rect` is automatically intersected with the screen's dimensions, which means it cannot exceed the screen's dimensions.

### `draw_list_end()`

Finishes a list of raster drawing commands created with the `draw_*` methods.

### `draw_list_set_blend_constants(draw_list: int, color: Color)`

Sets blend constants for the specified `draw_list` to `color`. Blend constants are used only if the graphics pipeline is created with `DYNAMIC_STATE_BLEND_CONSTANTS` flag set.

### `draw_list_set_push_constant(draw_list: int, buffer: PackedByteArray, size_bytes: int)`

Sets the push constant data to `buffer` for the specified `draw_list`. The shader determines how this binary data is used. The buffer's size in bytes must also be specified in `size_bytes` (this can be obtained by calling the `PackedByteArray.size` method on the passed `buffer`).

### `draw_list_switch_to_next_pass()`

Switches to the next draw pass.

### `draw_list_switch_to_next_pass_split(splits: int)`

This method does nothing and always returns an empty [PackedInt64Array](class_packedint64array.md).

### `framebuffer_create(textures: RID[], validate_with_format: int = -1, view_count: int = 1)`

Creates a new framebuffer. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.
				This will be freed automatically when any of the `textures` is freed.

### `framebuffer_create_empty(size: Vector2i, samples: int = 0, validate_with_format: int = -1)`

Creates a new empty framebuffer. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.

### `framebuffer_create_multipass(textures: RID[], passes: RDFramebufferPass[], validate_with_format: int = -1, view_count: int = 1)`

Creates a new multipass framebuffer. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.
				This will be freed automatically when any of the `textures` is freed.

### `framebuffer_format_create(attachments: RDAttachmentFormat[], view_count: int = 1)`

Creates a new framebuffer format with the specified `attachments` and `view_count`. Returns the new framebuffer's unique framebuffer format ID.
				If `view_count` is greater than or equal to `2`, enables multiview which is used for VR rendering. This requires support for the Vulkan multiview extension.

### `framebuffer_format_create_empty(samples: int = 0)`

Creates a new empty framebuffer format with the specified number of `samples` and returns its ID.

### `framebuffer_format_create_multipass(attachments: RDAttachmentFormat[], passes: RDFramebufferPass[], view_count: int = 1)`

Creates a multipass framebuffer format with the specified `attachments`, `passes` and `view_count` and returns its ID. If `view_count` is greater than or equal to `2`, enables multiview which is used for VR rendering. This requires support for the Vulkan multiview extension.

### `framebuffer_format_get_texture_samples(format: int, render_pass: int = 0)`

Returns the number of texture samples used for the given framebuffer `format` ID (returned by `framebuffer_get_format`).

### `framebuffer_get_format(framebuffer: RID)`

Returns the format ID of the framebuffer specified by the `framebuffer` RID. This ID is guaranteed to be unique for the same formats and does not need to be freed.

### `framebuffer_is_valid(framebuffer: RID) const`

Returns `true` if the framebuffer specified by the `framebuffer` RID is valid, `false` otherwise.

### `free_rid(rid: RID)`

Tries to free an object in the RenderingDevice. To avoid memory leaks, this should be called after using an object as memory management does not occur automatically when using RenderingDevice directly.

### `full_barrier()`

This method does nothing.

### `get_captured_timestamp_cpu_time(index: int) const`

Returns the timestamp in CPU time for the rendering step specified by `index` (in microseconds since the engine started). See also `get_captured_timestamp_gpu_time` and `capture_timestamp`.

### `get_captured_timestamp_gpu_time(index: int) const`

Returns the timestamp in GPU time for the rendering step specified by `index` (in microseconds since the engine started). See also `get_captured_timestamp_cpu_time` and `capture_timestamp`.

### `get_captured_timestamp_name(index: int) const`

Returns the timestamp's name for the rendering step specified by `index`. See also `capture_timestamp`.

### `get_captured_timestamps_count() const`

Returns the total number of timestamps (rendering steps) available for profiling.

### `get_captured_timestamps_frame() const`

Returns the index of the last frame rendered that has rendering timestamps available for querying.

### `get_device_allocation_count() const`

Returns how many allocations the GPU has performed for internal driver structures.
				This is only used by Vulkan in debug builds and can return 0 when this information is not tracked or unknown.

### `get_device_allocs_by_object_type(type: int) const`

Same as `get_device_allocation_count` but filtered for a given object type.
				The type argument must be in range `[0; get_tracked_object_type_count - 1]`. If `get_tracked_object_type_count` is 0, then type argument is ignored and always returns 0.
				This is only used by Vulkan in debug builds and can return 0 when this information is not tracked or unknown.

### `get_device_memory_by_object_type(type: int) const`

Same as `get_device_total_memory` but filtered for a given object type.
				The type argument must be in range `[0; get_tracked_object_type_count - 1]`. If `get_tracked_object_type_count` is 0, then type argument is ignored and always returns 0.
				This is only used by Vulkan in debug builds and can return 0 when this information is not tracked or unknown.

### `get_device_name() const`

Returns the name of the video adapter (e.g. "GeForce GTX 1080/PCIe/SSE2"). Equivalent to `RenderingServer.get_video_adapter_name`. See also `get_device_vendor_name`.

### `get_device_pipeline_cache_uuid() const`

Returns the universally unique identifier for the pipeline cache. This is used to cache shader files on disk, which avoids shader recompilations on subsequent engine runs. This UUID varies depending on the graphics card model, but also the driver version. Therefore, updating graphics drivers will invalidate the shader cache.

### `get_device_total_memory() const`

Returns how much bytes the GPU is using.
				This is only used by Vulkan in debug builds and can return 0 when this information is not tracked or unknown.

### `get_device_vendor_name() const`

Returns the vendor of the video adapter (e.g. "NVIDIA Corporation"). Equivalent to `RenderingServer.get_video_adapter_vendor`. See also `get_device_name`.

### `get_driver_allocation_count() const`

Returns how many allocations the GPU driver has performed for internal driver structures.
				This is only used by Vulkan in debug builds and can return 0 when this information is not tracked or unknown.

### `get_driver_allocs_by_object_type(type: int) const`

Same as `get_driver_allocation_count` but filtered for a given object type.
				The type argument must be in range `[0; get_tracked_object_type_count - 1]`. If `get_tracked_object_type_count` is 0, then type argument is ignored and always returns 0.
				This is only used by Vulkan in debug builds and can return 0 when this information is not tracked or unknown.

### `get_driver_and_device_memory_report() const`

Returns string report in CSV format using the following methods:
				- `get_tracked_object_name`
				- `get_tracked_object_type_count`
				- `get_driver_total_memory`
				- `get_driver_allocation_count`
				- `get_driver_memory_by_object_type`
				- `get_driver_allocs_by_object_type`
				- `get_device_total_memory`
				- `get_device_allocation_count`
				- `get_device_memory_by_object_type`
				- `get_device_allocs_by_object_type`
				This is only used by Vulkan in debug builds. Bolu must also be started with the `--extra-gpu-memory-tracking` [command line argument](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/editor/command_line_tutorial.html).

### `get_driver_memory_by_object_type(type: int) const`

Same as `get_driver_total_memory` but filtered for a given object type.
				The type argument must be in range `[0; get_tracked_object_type_count - 1]`. If `get_tracked_object_type_count` is 0, then type argument is ignored and always returns 0.
				This is only used by Vulkan in debug builds and can return 0 when this information is not tracked or unknown.

### `get_driver_resource(resource: int, rid: RID, index: int)`

Returns the unique identifier of the driver `resource` for the specified `rid`. Some driver resource types ignore the specified `rid`. `index` is always ignored but must be specified anyway.

### `get_driver_total_memory() const`

Returns how much bytes the GPU driver is using for internal driver structures.
				This is only used by Vulkan in debug builds and can return 0 when this information is not tracked or unknown.

### `get_frame_delay() const`

Returns the frame count kept by the graphics API. Higher values result in higher input lag, but with more consistent throughput. For the main [RenderingDevice](class_renderingdevice.md), frames are cycled (usually 3 with triple-buffered V-Sync enabled). However, local [RenderingDevice](class_renderingdevice.md)s only have 1 frame.

### `get_memory_usage(type: int) const`

Returns the memory usage in bytes corresponding to the given `type`. When using Vulkan, these statistics are calculated by [Vulkan Memory Allocator](https://github.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator).

### `get_perf_report() const`

Returns a string with a performance report from the past frame. Updates every frame.

### `get_tracked_object_name(type_index: int) const`

Returns the name of the type of object for the given `type_index`. This value must be in range `[0; get_tracked_object_type_count - 1]`. If `get_tracked_object_type_count` is 0, then type argument is ignored and always returns the same string.
				The return value is important because it gives meaning to the types passed to `get_driver_memory_by_object_type`, `get_driver_allocs_by_object_type`, `get_device_memory_by_object_type`, and `get_device_allocs_by_object_type`. Examples of strings it can return (not exhaustive):
				- DEVICE_MEMORY
				- PIPELINE_CACHE
				- SWAPCHAIN_KHR
				- COMMAND_POOL
				Thus if e.g. `get_tracked_object_name(5)` returns "COMMAND_POOL", then `get_device_memory_by_object_type(5)` returns the bytes used by the GPU for command pools.
				This is only used by Vulkan in debug builds. Bolu must also be started with the `--extra-gpu-memory-tracking` [command line argument](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/editor/command_line_tutorial.html).

### `get_tracked_object_type_count() const`

Returns how many types of trackable objects there are.
				This is only used by Vulkan in debug builds. Bolu must also be started with the `--extra-gpu-memory-tracking` [command line argument](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/editor/command_line_tutorial.html).

### `has_feature(feature: int) const`

Returns `true` if the `feature` is supported by the GPU.

### `hit_sbt_create(raytracing_pipeline: RID, initial_hit_group_capacity: int)`

Creates a new hit shader binding table (SBT). It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.
				This will be freed automatically when the `raytracing_pipeline` is freed.
				The hit SBT resizes itself as needed. `initial_hit_group_capacity` is used to allocate the initial backing memory.

### `hit_sbt_range_alloc(hit_sbt: RID, hit_group_count: int)`

Allocates a contiguous range of SBT entries from `hit_sbt`.
				The returned value should be assigned to `RDAccelerationStructureInstance.hit_sbt_range`.
				During ray traversal, hit group index is computed as:
					(geometry index in `RDAccelerationStructureInstance.blas`)
					× (SBT stride used in `traceRayEXT`)
					+ (SBT offset used in `traceRayEXT`)
					+ (range offset)
				`hit_group_count` must be large enough to cover all SBT entries that may be indexed by this equation. This typically corresponds to:
					(geometry count in `RDAccelerationStructureInstance.blas`)
					× (SBT stride used in `traceRayEXT`)
				The allocated range is uninitialized and must be filled using `hit_sbt_range_update`.

### `hit_sbt_range_free(hit_sbt: RID, range: int)`

Frees a hit SBT range previously allocated with `hit_sbt_range_alloc`.
				The range must not be in use by any acceleration structure after being freed.

### `hit_sbt_range_update(hit_sbt: RID, range: int, offset: int, hit_group_indices: PackedInt32Array)`

Updates the contents of a hit SBT range.
				`hit_group_indices` specifies indices into the hit group array provided in `raytracing_pipeline_create`.
				The `offset` parameter specifies where within the allocated range the writing begins. This allows partial updates of a range. However, the complete range must be fully initialized before it is used in a raytracing dispatch.

### `hit_sbt_set_pipeline(hit_sbt: RID, raytracing_pipeline: RID)`

Sets a new `raytracing_pipeline` for `hit_sbt`.
				The new pipeline must be a superset of the previous one. Existing hit groups must keep the same order and new hit groups should be appended to the end. This preserves existing SBT entries.
				The previous pipeline must remain valid during the call.

### `index_array_create(index_buffer: RID, index_offset: int, index_count: int)`

Creates a new index array. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.
				This will be freed automatically when the `index_buffer` is freed.

### `index_buffer_create(size_indices: int, format: int, data: PackedByteArray = PackedByteArray(), use_restart_indices: bool = false, creation_bits: int = 0)`

Creates a new index buffer. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.

### `limit_get(limit: int) const`

Returns the value of the specified `limit`. This limit varies depending on the current graphics hardware (and sometimes the driver version). If the given limit is exceeded, rendering errors will occur.
				Limits for various graphics hardware can be found in the [Vulkan Hardware Database](https://vulkan.gpuinfo.org/).

### `raytracing_list_begin()`

Starts a list of raytracing commands. The returned value should be passed to other `raytracing_list_*` functions.
				Multiple raytracing lists cannot be created at the same time; you must finish the previous raytracing list first using `raytracing_list_end`.
				A simple raytracing operation might look like this (code is not a complete example):
				

```gdscript
var rd = RenderingDevice.new()
				assert(rd.has_feature(RenderingDevice.SUPPORTS_RAYTRACING_PIPELINE))

				# Create a BLAS for a mesh.
				var geometry = RDAccelerationStructureGeometry.new()
				geometry.flags = RenderingDevice.ACCELERATION_STRUCTURE_GEOMETRY_OPAQUE_BIT
				geometry.vertex_buffer = vertex_buffer
				geometry.vertex_stride = 12
				geometry.vertex_format = RenderingDevice.DATA_FORMAT_R32G32B32_SFLOAT
				geometry.vertex_count = 3
				geometry.index_buffer = index_buffer
				geometry.index_count = 3
				geometries.push_back(geometry)

				blas = rd.blas_create(`geometry`, 0)

				# Create TLAS.
				tlas = rd.tlas_create(1, 0)

				# Build acceleration structures.
				rd.blas_build(blas)

				var instance = RDAccelerationStructureInstance.new()
				instance.blas = blas

				instance.hit_sbt_range = rd.hit_sbt_range_alloc(hit_sbt, 1)
				rd.hit_sbt_range_update(hit_sbt, instance.hit_sbt_range, 0, `0`)

				rd.tlas_build(tlas, `instance`)

				var raylist = rd.raytracing_list_begin()

				# Bind pipeline and uniforms.
				rd.raytracing_list_bind_raytracing_pipeline(raylist, raytracing_pipeline)
				rd.raytracing_list_bind_uniform_set(raylist, uniform_set, 0)

				# Trace rays.
				var width = get_viewport().size.x
				var height = get_viewport().size.y
				rd.raytracing_list_trace_rays(raylist, 0, hit_sbt, width, height, 1)

				rd.raytracing_list_end()
```

### `raytracing_list_bind_raytracing_pipeline(raytracing_list: int, raytracing_pipeline: RID)`

Binds `raytracing_pipeline` to the specified `raytracing_list`.

### `raytracing_list_bind_uniform_set(raytracing_list: int, uniform_set: RID, set_index: int)`

Binds the `uniform_set` to this `raytracing_list`.

### `raytracing_list_end()`

Finishes a list of raytracing commands created with the `raytracing_*` methods.

### `raytracing_list_set_push_constant(raytracing_list: int, buffer: PackedByteArray, size_bytes: int)`

Sets the push constant data to `buffer` for the specified `raytracing_list`. The shader determines how this binary data is used. The buffer's size in bytes must also be specified in `size_bytes` (this can be obtained by calling the `PackedByteArray.size` method on the passed `buffer`).

### `raytracing_list_trace_rays(raytracing_list: int, raygen_shader_index: int, hit_sbt: RID, width: int, height: int, depth: int)`

Initializes a raytracing dispatch for `raytracing_list`, launching `width` × `height` × `depth` rays.
				`raygen_shader_index` selects the ray generation shader from the pipeline bound with `raytracing_list_bind_raytracing_pipeline`.
				`hit_sbt` must use the same pipeline bound to `raytracing_list`.

### `raytracing_pipeline_create(raygen_shaders: RDPipelineShader[], miss_shaders: RDPipelineShader[], hit_groups: RDHitGroup[], max_trace_recursion_depth: int)`

Creates a new raytracing pipeline. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.
				Each shader must provide the required stage. All stages must use compatible pipeline layouts. The pipeline selects the required stage from each shader.
				Input order defines stable indices used by the API:
				- `raygen_shaders` is indexed in `raytracing_list_trace_rays`.
				- `miss_shaders` is indexed in `traceRayEXT`.
				- `hit_groups` is indexed in `hit_sbt_range_update`.

### `raytracing_pipeline_is_valid(raytracing_pipeline: RID)`

Returns `true` if the raytracing pipeline specified by the `raytracing_pipeline` RID is valid, `false` otherwise.

### `render_pipeline_create(shader: RID, framebuffer_format: int, vertex_format: int, primitive: int, rasterization_state: RDPipelineRasterizationState, multisample_state: RDPipelineMultisampleState, stencil_state: RDPipelineDepthStencilState, color_blend_state: RDPipelineColorBlendState, dynamic_state_flags: int = 0, for_render_pass: int = 0, specialization_constants: RDPipelineSpecializationConstant[] = [])`

Creates a new render pipeline. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.
				This will be freed automatically when the `shader` is freed.

### `render_pipeline_is_valid(render_pipeline: RID)`

Returns `true` if the render pipeline specified by the `render_pipeline` RID is valid, `false` otherwise.

### `sampler_create(state: RDSamplerState)`

Creates a new sampler. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.

### `sampler_is_format_supported_for_filter(format: int, sampler_filter: int) const`

Returns `true` if implementation supports using a texture of `format` with the given `sampler_filter`.

### `screen_get_framebuffer_format(screen: int = 0) const`

Returns the framebuffer format of the given screen.
				**Note:** Only the main [RenderingDevice](class_renderingdevice.md) returned by `RenderingServer.get_rendering_device` has a format. If called on a local [RenderingDevice](class_renderingdevice.md), this method prints an error and returns `INVALID_ID`.

### `screen_get_height(screen: int = 0) const`

Returns the window height matching the graphics API context for the given window ID (in pixels). Despite the parameter being named `screen`, this returns the *window* size. See also `screen_get_width`.
				**Note:** Only the main [RenderingDevice](class_renderingdevice.md) returned by `RenderingServer.get_rendering_device` has a height. If called on a local [RenderingDevice](class_renderingdevice.md), this method prints an error and returns `INVALID_ID`.

### `screen_get_width(screen: int = 0) const`

Returns the window width matching the graphics API context for the given window ID (in pixels). Despite the parameter being named `screen`, this returns the *window* size. See also `screen_get_height`.
				**Note:** Only the main [RenderingDevice](class_renderingdevice.md) returned by `RenderingServer.get_rendering_device` has a width. If called on a local [RenderingDevice](class_renderingdevice.md), this method prints an error and returns `INVALID_ID`.

### `set_resource_name(id: RID, name: String)`

Sets the resource name for `id` to `name`. This is used for debugging with third-party tools such as `RenderDoc`(https://renderdoc.org/).
				The following types of resources can be named: texture, sampler, vertex buffer, index buffer, uniform buffer, texture buffer, storage buffer, uniform set buffer, shader, render pipeline and compute pipeline. Framebuffers cannot be named. Attempting to name an incompatible resource type will print an error.
				**Note:** Resource names are only set when the engine runs in verbose mode (`OS.is_stdout_verbose` = `true`), or when using an engine build compiled with the `dev_mode=yes` SCons option. The graphics driver must also support the `VK_EXT_DEBUG_UTILS_EXTENSION_NAME` Vulkan extension for named resources to work.

### `shader_compile_binary_from_spirv(spirv_data: RDShaderSPIRV, name: String = "")`

Compiles a binary shader from `spirv_data` and returns the compiled binary data as a [PackedByteArray](class_packedbytearray.md). This compiled shader is specific to the GPU model and driver version used; it will not work on different GPU models or even different driver versions. See also `shader_compile_spirv_from_source`.
				`name` is an optional human-readable name that can be given to the compiled shader for organizational purposes.

### `shader_compile_spirv_from_source(shader_source: RDShaderSource, allow_cache: bool = true)`

Compiles a SPIR-V from the shader source code in `shader_source` and returns the SPIR-V as an [RDShaderSPIRV](class_rdshaderspirv.md). This intermediate language shader is portable across different GPU models and driver versions, but cannot be run directly by GPUs until compiled into a binary shader using `shader_compile_binary_from_spirv`.
				If `allow_cache` is `true`, make use of the shader cache generated by Bolu. This avoids a potentially lengthy shader compilation step if the shader is already in cache. If `allow_cache` is `false`, Bolu's shader cache is ignored and the shader will always be recompiled.

### `shader_create_from_bytecode(binary_data: PackedByteArray, placeholder_rid: RID = RID())`

Creates a new shader instance from a binary compiled shader. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method. See also `shader_compile_binary_from_spirv` and `shader_create_from_spirv`.

### `shader_create_from_spirv(spirv_data: RDShaderSPIRV, name: String = "")`

Creates a new shader instance from SPIR-V intermediate code. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method. See also `shader_compile_spirv_from_source` and `shader_create_from_bytecode`.

### `shader_create_placeholder()`

Create a placeholder RID by allocating an RID without initializing it for use in `shader_create_from_bytecode`. This allows you to create an RID for a shader and pass it around, but defer compiling the shader to a later time.

### `shader_get_vertex_input_attribute_mask(shader: RID)`

Returns the internal vertex input mask. Internally, the vertex input mask is an unsigned integer consisting of the locations (specified in GLSL via. `layout(location = ...)`) of the input variables (specified in GLSL by the `in` keyword).

### `storage_buffer_create(size_bytes: int, data: PackedByteArray = PackedByteArray(), usage: int = 0, creation_bits: int = 0)`

Creates a [storage buffer](https://vkguide.dev/docs/chapter-4/storage_buffers/) with the specified `data` and `usage`. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.

### `submit()`

Pushes the frame setup and draw command buffers then marks the local device as currently processing (which allows calling `sync`).
				**Note:** Only available in local RenderingDevices.

### `sync()`

Forces a synchronization between the CPU and GPU, which may be required in certain cases. Only call this when needed, as CPU-GPU synchronization has a performance cost.
				**Note:** Only available in local RenderingDevices.
				**Note:** `sync` can only be called after a `submit`.

### `texture_buffer_create(size_bytes: int, format: int, data: PackedByteArray = PackedByteArray())`

Creates a new texture buffer. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.

### `texture_clear(texture: RID, color: Color, base_mipmap: int, mipmap_count: int, base_layer: int, layer_count: int)`

Clears the specified `texture` by replacing all of its pixels with the specified `color`. `base_mipmap` and `mipmap_count` determine which mipmaps of the texture are affected by this clear operation, while `base_layer` and `layer_count` determine which layers of a 3D texture (or texture array) are affected by this clear operation. For 2D textures (which only have one layer by design), `base_layer` must be `0` and `layer_count` must be `1`.
				**Note:** `texture` can't be cleared while a draw list that uses it as part of a framebuffer is being created. Ensure the draw list is finalized (and that the color/depth texture using it is not set to `FINAL_ACTION_CONTINUE`) to clear this texture.

### `texture_copy(from_texture: RID, to_texture: RID, from_pos: Vector3, to_pos: Vector3, size: Vector3, src_mipmap: int, dst_mipmap: int, src_layer: int, dst_layer: int)`

Copies the `from_texture` to `to_texture` with the specified `from_pos`, `to_pos` and `size` coordinates. For 2-dimensional textures, `from_pos` and `to_pos` must have a Z axis of `0`, and `size` must have a Z axis of `1`. Source and destination mipmaps/layers must also be specified, with these parameters being `0` for textures without mipmaps or single-layer textures. Returns `@GlobalScope.OK` if the texture copy was successful or `@GlobalScope.ERR_INVALID_PARAMETER` otherwise.
				**Note:** `from_texture` texture can't be copied while a draw list that uses it as part of a framebuffer is being created. Ensure the draw list is finalized (and that the color/depth texture using it is not set to `FINAL_ACTION_CONTINUE`) to copy this texture.
				**Note:** `from_texture` texture requires the `TEXTURE_USAGE_CAN_COPY_FROM_BIT` to be retrieved.
				**Note:** `to_texture` can't be copied while a draw list that uses it as part of a framebuffer is being created. Ensure the draw list is finalized (and that the color/depth texture using it is not set to `FINAL_ACTION_CONTINUE`) to copy this texture.
				**Note:** `to_texture` requires the `TEXTURE_USAGE_CAN_COPY_TO_BIT` to be retrieved.
				**Note:** `from_texture` and `to_texture` must be of the same type (color or depth).

### `texture_create(format: RDTextureFormat, view: RDTextureView, data: PackedByteArray[] = [])`

Creates a new texture. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.
				**Note:** `data` takes an [Array](class_array.md) of [PackedByteArray](class_packedbytearray.md)s. For `TEXTURE_TYPE_1D`, `TEXTURE_TYPE_2D`, and `TEXTURE_TYPE_3D` types, this array should only have one element, a [PackedByteArray](class_packedbytearray.md) containing all the data for the texture. For `_ARRAY` and `_CUBE` types, the length should be the same as the number of `RDTextureFormat.array_layers` in `format`.
				**Note:** Not to be confused with `RenderingServer.texture_2d_create`, which creates the Bolu-specific [Texture2D](class_texture2d.md) resource as opposed to the graphics API's own texture type.

### `texture_create_from_extension(type: int, format: int, samples: int, usage_flags: int, image: int, width: int, height: int, depth: int, layers: int, mipmaps: int = 1)`

Returns an RID for an existing `image` (`VkImage`) with the given `type`, `format`, `samples`, `usage_flags`, `width`, `height`, `depth`, `layers`, and `mipmaps`. This can be used to allow Bolu to render onto foreign images.

### `texture_create_shared(view: RDTextureView, with_texture: RID)`

Creates a shared texture using the specified `view` and the texture information from `with_texture`.
				This will be freed automatically when the `with_texture` is freed.

### `texture_create_shared_from_slice(view: RDTextureView, with_texture: RID, layer: int, mipmap: int, mipmaps: int = 1, slice_type: int = 0)`

Creates a shared texture using the specified `view` and the texture information from `with_texture`'s `layer` and `mipmap`. The number of included mipmaps from the original texture can be controlled using the `mipmaps` parameter. Only relevant for textures with multiple layers, such as 3D textures, texture arrays and cubemaps. For single-layer textures, use `texture_create_shared`.
				For 2D textures (which only have one layer), `layer` must be `0`.
				**Note:** Layer slicing is only supported for 2D texture arrays, not 3D textures or cubemaps.
				This will be freed automatically when the `with_texture` is freed.

### `texture_get_data(texture: RID, layer: int)`

Returns the `texture` data for the specified `layer` as raw binary data. For 2D textures (which only have one layer), `layer` must be `0`.
				**Note:** `texture` can't be retrieved while a draw list that uses it as part of a framebuffer is being created. Ensure the draw list is finalized (and that the color/depth texture using it is not set to `FINAL_ACTION_CONTINUE`) to retrieve this texture. Otherwise, an error is printed and an empty [PackedByteArray](class_packedbytearray.md) is returned.
				**Note:** `texture` requires the `TEXTURE_USAGE_CAN_COPY_FROM_BIT` to be retrieved. Otherwise, an error is printed and an empty [PackedByteArray](class_packedbytearray.md) is returned.
				**Note:** This method will block the GPU from working until the data is retrieved. Refer to `texture_get_data_async` for an alternative that returns the data in more performant way.

### `texture_get_data_async(texture: RID, layer: int, callback: Callable)`

Asynchronous version of `texture_get_data`. RenderingDevice will call `callback` in a certain amount of frames with the data the texture had at the time of the request.
				**Note:** At the moment, the delay corresponds to the amount of frames specified by `ProjectSettings.rendering/rendering_device/vsync/frame_queue_size`.
				**Note:** Downloading large textures can have a prohibitive cost for real-time even when using the asynchronous method due to hardware bandwidth limitations. When dealing with large resources, you can adjust settings such as `ProjectSettings.rendering/rendering_device/staging_buffer/texture_download_region_size_px` and `ProjectSettings.rendering/rendering_device/staging_buffer/block_size_kb` to improve the transfer speed at the cost of extra memory.
				
func _texture_get_data_callback(array):
					value = array.decode_u32(0)

				...

				rd.texture_get_data_async(texture, 0, _texture_get_data_callback)

### `texture_get_format(texture: RID)`

Returns the data format used to create this texture.

### `texture_get_native_handle(texture: RID)`

Returns the internal graphics handle for this texture object. For use when communicating with third-party APIs mostly with GDExtension.
				**Note:** This function returns a `uint64_t` which internally maps to a `GLuint` (OpenGL) or `VkImage` (Vulkan).

### `texture_is_discardable(texture: RID)`

Returns `true` if the `texture` is discardable, `false` otherwise. See [RDTextureFormat](class_rdtextureformat.md) or `texture_set_discardable`.

### `texture_is_format_supported_for_usage(format: int, usage_flags: int) const`

Returns `true` if the specified `format` is supported for the given `usage_flags`, `false` otherwise.

### `texture_is_shared(texture: RID)`

Returns `true` if the `texture` is shared, `false` otherwise. See [RDTextureView](class_rdtextureview.md).

### `texture_is_valid(texture: RID)`

Returns `true` if the `texture` is valid, `false` otherwise.

### `texture_resolve_multisample(from_texture: RID, to_texture: RID)`

Resolves the `from_texture` texture onto `to_texture` with multisample antialiasing enabled. This must be used when rendering a framebuffer for MSAA to work. Returns `@GlobalScope.OK` if successful, `@GlobalScope.ERR_INVALID_PARAMETER` otherwise.
				**Note:** `from_texture` and `to_texture` textures must have the same dimension, format and type (color or depth).
				**Note:** `from_texture` can't be copied while a draw list that uses it as part of a framebuffer is being created. Ensure the draw list is finalized (and that the color/depth texture using it is not set to `FINAL_ACTION_CONTINUE`) to resolve this texture.
				**Note:** `from_texture` requires the `TEXTURE_USAGE_CAN_COPY_FROM_BIT` to be retrieved.
				**Note:** `from_texture` must be multisampled and must also be 2D (or a slice of a 3D/cubemap texture).
				**Note:** `to_texture` can't be copied while a draw list that uses it as part of a framebuffer is being created. Ensure the draw list is finalized (and that the color/depth texture using it is not set to `FINAL_ACTION_CONTINUE`) to resolve this texture.
				**Note:** `to_texture` texture requires the `TEXTURE_USAGE_CAN_COPY_TO_BIT` to be retrieved.
				**Note:** `to_texture` texture must **not** be multisampled and must also be 2D (or a slice of a 3D/cubemap texture).

### `texture_set_discardable(texture: RID, discardable: bool)`

Updates the discardable property of `texture`.
				If a texture is discardable, its contents do not need to be preserved between frames. This flag is only relevant when the texture is used as target in a draw list.
				This information is used by [RenderingDevice](class_renderingdevice.md) to figure out if a texture's contents can be discarded, eliminating unnecessary writes to memory and boosting performance.

### `texture_update(texture: RID, layer: int, data: PackedByteArray)`

Updates texture data with new data, replacing the previous data in place. The updated texture data must have the same dimensions and format. For 2D textures (which only have one layer), `layer` must be `0`. Returns `@GlobalScope.OK` if the update was successful, `@GlobalScope.ERR_INVALID_PARAMETER` otherwise.
				**Note:** Updating textures is forbidden during creation of a draw or compute list.
				**Note:** The existing `texture` can't be updated while a draw list that uses it as part of a framebuffer is being created. Ensure the draw list is finalized (and that the color/depth texture using it is not set to `FINAL_ACTION_CONTINUE`) to update this texture.
				**Note:** The existing `texture` requires the `TEXTURE_USAGE_CAN_UPDATE_BIT` to be updatable.

### `tlas_build(tlas: RID, instances: RDAccelerationStructureInstance[])`

Builds the `tlas`. The contents of previous builds are discarded.
				Any BLAS provided through the `RDAccelerationStructureInstance.blas` member must already have been built using the `blas_build` method.
				The number of instances can be equal to or smaller than the maximum instance count provided in the `tlas_create` method.
				**Note:** Freeing or rebuilding any of the provided BLASes after this method invalidates the TLAS and requires it to be rebuilt.

### `tlas_create(max_instance_count: int, flags: int)`

Creates a new Top-Level Acceleration Structure (TLAS). It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.

### `uniform_buffer_create(size_bytes: int, data: PackedByteArray = PackedByteArray(), creation_bits: int = 0)`

Creates a new uniform buffer. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.

### `uniform_set_create(uniforms: RDUniform[], shader: RID, shader_set: int)`

Creates a new uniform set. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.
				This will be freed automatically when the `shader` or any of the RIDs in the `uniforms` is freed.

### `uniform_set_is_valid(uniform_set: RID)`

Checks if the `uniform_set` is valid, i.e. is owned.

### `vertex_array_create(vertex_count: int, vertex_format: int, src_buffers: RID[], offsets: PackedInt64Array = PackedInt64Array())`

Creates a vertex array based on the specified buffers. Optionally, `offsets` (in bytes) may be defined for each buffer.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.
				This will be freed automatically when any of the `src_buffers` is freed.

### `vertex_buffer_create(size_bytes: int, data: PackedByteArray = PackedByteArray(), creation_bits: int = 0)`

Creates a new vertex buffer. It can be accessed with the RID that is returned.
				Once finished with your RID, you will want to free the RID using the RenderingDevice's `free_rid` method.

### `vertex_format_create(vertex_descriptions: RDVertexAttribute[])`

Creates a new vertex format with the specified `vertex_descriptions`. Returns a unique vertex format ID corresponding to the newly created vertex format.

# XRInterfaceExtension

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [XRInterface](class_xrinterface.md)

**Base class for XR interface extensions (plugins).**

## Description

External XR interface plugins should inherit from this class.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `_end_frame() virtual` |
| [bool](class_bool.md) | `_get_anchor_detection_is_enabled() virtual const` |
| [int](class_int.md) | `_get_camera_feed_id() virtual const` |
| [Transform3D](class_transform3d.md) | `_get_camera_transform() virtual` |
| [int](class_int.md) | `_get_capabilities() virtual const` |
| [RID](class_rid.md) | `_get_color_texture() virtual` |
| [RID](class_rid.md) | `_get_depth_texture() virtual` |
| [StringName](class_stringname.md) | `_get_name() virtual const` |
| [PackedVector3Array](class_packedvector3array.md) | `_get_play_area() virtual const` |
| [int](class_int.md) | `_get_play_area_mode() virtual const` |
| [PackedFloat64Array](class_packedfloat64array.md) | `_get_projection_for_view(view: int, aspect: float, z_near: float, z_far: float) virtual` |
| [Vector2](class_vector2.md) | `_get_render_target_size() virtual` |
| [PackedStringArray](class_packedstringarray.md) | `_get_suggested_pose_names(tracker_name: StringName) virtual const` |
| [PackedStringArray](class_packedstringarray.md) | `_get_suggested_tracker_names() virtual const` |
| [Dictionary](class_dictionary.md) | `_get_system_info() virtual const` |
| [int](class_int.md) | `_get_tracking_status() virtual const` |
| [Transform3D](class_transform3d.md) | `_get_transform_for_view(view: int, cam_transform: Transform3D) virtual` |
| [RID](class_rid.md) | `_get_velocity_texture() virtual` |
| [int](class_int.md) | `_get_view_count() virtual` |
| [RID](class_rid.md) | `_get_vrs_texture() virtual` |
| [int](class_int.md) | `_get_vrs_texture_format() virtual` |
| [bool](class_bool.md) | `_initialize() virtual` |
| [bool](class_bool.md) | `_is_initialized() virtual const` |
| `void` | `_post_draw_viewport(render_target: RID, screen_rect: Rect2) virtual` |
| [bool](class_bool.md) | `_pre_draw_viewport(render_target: RID) virtual` |
| `void` | `_pre_render() virtual` |
| `void` | `_process() virtual` |
| `void` | `_set_anchor_detection_is_enabled(enabled: bool) virtual` |
| [bool](class_bool.md) | `_set_play_area_mode(mode: int) virtual const` |
| [bool](class_bool.md) | `_supports_play_area_mode(mode: int) virtual const` |
| `void` | `_trigger_haptic_pulse(action_name: String, tracker_name: StringName, frequency: float, amplitude: float, duration_sec: float, delay_sec: float) virtual` |
| `void` | `_uninitialize() virtual` |
| `void` | `add_blit(render_target: RID, src_rect: Rect2, dst_rect: Rect2i, use_layer: bool, layer: int, apply_lens_distortion: bool, eye_center: Vector2, k1: float, k2: float, upscale: float, aspect_ratio: float)` |
| [RID](class_rid.md) | `get_color_texture()` |
| [RID](class_rid.md) | `get_depth_texture()` |
| [RID](class_rid.md) | `get_render_target_texture(render_target: RID)` |
| [RID](class_rid.md) | `get_velocity_texture()` |

## Method Descriptions

### `_end_frame() virtual`

Called if interface is active and queues have been submitted.

### `_get_anchor_detection_is_enabled() virtual const`

Return `true` if anchor detection is enabled for this interface.

### `_get_camera_feed_id() virtual const`

Returns the camera feed ID for the [CameraFeed](class_camerafeed.md) registered with the [CameraServer](class_cameraserver.md) that should be presented as the background on an AR capable device (if applicable).

### `_get_camera_transform() virtual`

Returns the [Transform3D](class_transform3d.md) that positions the [XRCamera3D](class_xrcamera3d.md) in the world.

### `_get_capabilities() virtual const`

Returns the capabilities of this interface.

### `_get_color_texture() virtual`

Return color texture into which to render (if applicable).

### `_get_depth_texture() virtual`

Return depth texture into which to render (if applicable).

### `_get_name() virtual const`

Returns the name of this interface.

### `_get_play_area() virtual const`

Returns a [PackedVector3Array](class_packedvector3array.md) that represents the play areas boundaries (if applicable).

### `_get_play_area_mode() virtual const`

Returns the play area mode that sets up our play area.

### `_get_projection_for_view(view: int, aspect: float, z_near: float, z_far: float) virtual`

Returns the projection matrix for the given view as a [PackedFloat64Array](class_packedfloat64array.md).

### `_get_render_target_size() virtual`

Returns the size of our render target for this interface, this overrides the size of the [Viewport](class_viewport.md) marked as the xr viewport.

### `_get_suggested_pose_names(tracker_name: StringName) virtual const`

Returns a [PackedStringArray](class_packedstringarray.md) with pose names configured by this interface. Note that user configuration can override this list.

### `_get_suggested_tracker_names() virtual const`

Returns a [PackedStringArray](class_packedstringarray.md) with tracker names configured by this interface. Note that user configuration can override this list.

### `_get_system_info() virtual const`

Returns a [Dictionary](class_dictionary.md) with system information related to this interface.

### `_get_tracking_status() virtual const`

Returns the current status of our tracking.

### `_get_transform_for_view(view: int, cam_transform: Transform3D) virtual`

Returns a [Transform3D](class_transform3d.md) for a given view.

### `_get_velocity_texture() virtual`

Return velocity texture into which to render (if applicable).

### `_get_view_count() virtual`

Returns the number of views this interface requires, 1 for mono, 2 for stereoscopic.

### `_get_vrs_texture_format() virtual`

Returns the format of the texture returned by `_get_vrs_texture`.

### `_initialize() virtual`

Initializes the interface, returns `true` on success.

### `_is_initialized() virtual const`

Returns `true` if this interface has been initialized.

### `_post_draw_viewport(render_target: RID, screen_rect: Rect2) virtual`

Called after the XR [Viewport](class_viewport.md) draw logic has completed.

### `_pre_draw_viewport(render_target: RID) virtual`

Called if this is our primary [XRInterfaceExtension](class_xrinterfaceextension.md) before we start processing a [Viewport](class_viewport.md) for every active XR [Viewport](class_viewport.md), returns `true` if that viewport should be rendered. An XR interface may return `false` if the user has taken off their headset and we can pause rendering.

### `_pre_render() virtual`

Called if this [XRInterfaceExtension](class_xrinterfaceextension.md) is active before rendering starts. Most XR interfaces will sync tracking at this point in time.

### `_process() virtual`

Called if this [XRInterfaceExtension](class_xrinterfaceextension.md) is active before our physics and game process is called. Most XR interfaces will update its [XRPositionalTracker](class_xrpositionaltracker.md)s at this point in time.

### `_set_anchor_detection_is_enabled(enabled: bool) virtual`

Enables anchor detection on this interface if supported.

### `_set_play_area_mode(mode: int) virtual const`

Set the play area mode for this interface.

### `_supports_play_area_mode(mode: int) virtual const`

Returns `true` if this interface supports this play area mode.

### `_trigger_haptic_pulse(action_name: String, tracker_name: StringName, frequency: float, amplitude: float, duration_sec: float, delay_sec: float) virtual`

Triggers a haptic pulse to be emitted on the specified tracker.

### `_uninitialize() virtual`

Uninitialize the interface.

### `add_blit(render_target: RID, src_rect: Rect2, dst_rect: Rect2i, use_layer: bool, layer: int, apply_lens_distortion: bool, eye_center: Vector2, k1: float, k2: float, upscale: float, aspect_ratio: float)`

Blits our render results to screen optionally applying lens distortion. This can only be called while processing `_commit_views`.

### `get_render_target_texture(render_target: RID)`

Returns a valid [RID](class_rid.md) for a texture to which we should render the current frame if supported by the interface.

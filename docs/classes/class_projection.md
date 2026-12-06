# Projection

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**A 4×4 matrix for 3D projective transformations.**

## Description

A 4×4 matrix used for 3D projective transformations. It can represent transformations such as translation, rotation, scaling, shearing, and perspective division. It consists of four [Vector4](class_vector4.md) columns.
		For purely linear transformations (translation, rotation, and scale), it is recommended to use [Transform3D](class_transform3d.md), as it is more performant and requires less memory.
		Used internally as [Camera3D](class_camera3d.md)'s projection matrix.
		**Note:** In a boolean context, a projection will evaluate to `false` if it's equal to `IDENTITY`. Otherwise, a projection will always evaluate to `true`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector4](class_vector4.md) | `w` | `Vector4(0, 0, 0, 1)` |
| [Vector4](class_vector4.md) | `x` | `Vector4(1, 0, 0, 0)` |
| [Vector4](class_vector4.md) | `y` | `Vector4(0, 1, 0, 0)` |
| [Vector4](class_vector4.md) | `z` | `Vector4(0, 0, 1, 0)` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Projection](class_projection.md) | `create_depth_correction(flip_y: bool) static` |
| [Projection](class_projection.md) | `create_fit_aabb(aabb: AABB) static` |
| [Projection](class_projection.md) | `create_for_hmd(eye: int, aspect: float, intraocular_dist: float, display_width: float, display_to_lens: float, oversample: float, z_near: float, z_far: float) static` |
| [Projection](class_projection.md) | `create_frustum(left: float, right: float, bottom: float, top: float, z_near: float, z_far: float) static` |
| [Projection](class_projection.md) | `create_frustum_aspect(size: float, aspect: float, offset: Vector2, z_near: float, z_far: float, flip_fov: bool = false) static` |
| [Projection](class_projection.md) | `create_light_atlas_rect(rect: Rect2) static` |
| [Projection](class_projection.md) | `create_orthogonal(left: float, right: float, bottom: float, top: float, z_near: float, z_far: float) static` |
| [Projection](class_projection.md) | `create_orthogonal_aspect(size: float, aspect: float, z_near: float, z_far: float, flip_fov: bool = false) static` |
| [Projection](class_projection.md) | `create_perspective(fovy: float, aspect: float, z_near: float, z_far: float, flip_fov: bool = false) static` |
| [Projection](class_projection.md) | `create_perspective_hmd(fovy: float, aspect: float, z_near: float, z_far: float, flip_fov: bool, eye: int, intraocular_dist: float, convergence_dist: float) static` |
| [float](class_float.md) | `determinant() const` |
| [Projection](class_projection.md) | `flipped_y() const` |
| [float](class_float.md) | `get_aspect() const` |
| [Vector2](class_vector2.md) | `get_far_plane_half_extents() const` |
| [float](class_float.md) | `get_fov() const` |
| [float](class_float.md) | `get_fovy(fovx: float, aspect: float) static` |
| [float](class_float.md) | `get_lod_multiplier() const` |
| [int](class_int.md) | `get_pixels_per_meter(for_pixel_width: int) const` |
| [Plane](class_plane.md) | `get_projection_plane(plane: int) const` |
| [Vector2](class_vector2.md) | `get_viewport_half_extents() const` |
| [float](class_float.md) | `get_z_far() const` |
| [float](class_float.md) | `get_z_near() const` |
| [Projection](class_projection.md) | `inverse() const` |
| [bool](class_bool.md) | `is_orthogonal() const` |
| [Projection](class_projection.md) | `jitter_offseted(offset: Vector2) const` |
| [Projection](class_projection.md) | `perspective_znear_adjusted(new_znear: float) const` |

## Enumerations & Constants

- [Planes] `PLANE_NEAR = 0` — The index value of the projection's near clipping plane.
- [Planes] `PLANE_FAR = 1` — The index value of the projection's far clipping plane.
- [Planes] `PLANE_LEFT = 2` — The index value of the projection's left clipping plane.
- [Planes] `PLANE_TOP = 3` — The index value of the projection's top clipping plane.
- [Planes] `PLANE_RIGHT = 4` — The index value of the projection's right clipping plane.
- [Planes] `PLANE_BOTTOM = 5` — The index value of the projection bottom clipping plane.
- `IDENTITY = Projection(1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1)` — A [Projection](class_projection.md) with no transformation defined. When applied to other data structures, no transformation is performed.
- `ZERO = Projection(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)` — A [Projection](class_projection.md) with all values initialized to 0. When applied to other data structures, they will be zeroed.

## Property Descriptions

### `w` (`Vector4`)

The projection matrix's W vector (column 3). Equivalent to array index `3`.

### `x` (`Vector4`)

The projection matrix's X vector (column 0). Equivalent to array index `0`.

### `y` (`Vector4`)

The projection matrix's Y vector (column 1). Equivalent to array index `1`.

### `z` (`Vector4`)

The projection matrix's Z vector (column 2). Equivalent to array index `2`.

## Method Descriptions

### `create_depth_correction(flip_y: bool) static`

Creates a new [Projection](class_projection.md) that projects positions from a depth range of `-1` to `1` to one that ranges from `0` to `1`, and flips the projected positions vertically, according to `flip_y`.

### `create_fit_aabb(aabb: AABB) static`

Creates a new [Projection](class_projection.md) that scales a given projection to fit around a given [AABB](class_aabb.md) in projection space.

### `create_for_hmd(eye: int, aspect: float, intraocular_dist: float, display_width: float, display_to_lens: float, oversample: float, z_near: float, z_far: float) static`

Creates a new [Projection](class_projection.md) for projecting positions onto a head-mounted display with the given X:Y aspect ratio, distance between eyes, display width, distance to lens, oversampling factor, and depth clipping planes.
				`eye` creates the projection for the left eye when set to 1, or the right eye when set to 2.

### `create_frustum(left: float, right: float, bottom: float, top: float, z_near: float, z_far: float) static`

Creates a new [Projection](class_projection.md) that projects positions in a frustum with the given clipping planes.

### `create_frustum_aspect(size: float, aspect: float, offset: Vector2, z_near: float, z_far: float, flip_fov: bool = false) static`

Creates a new [Projection](class_projection.md) that projects positions in a frustum with the given size, X:Y aspect ratio, offset, and clipping planes.
				`flip_fov` determines whether the projection's field of view is flipped over its diagonal.

### `create_light_atlas_rect(rect: Rect2) static`

Creates a new [Projection](class_projection.md) that projects positions into the given [Rect2](class_rect2.md).

### `create_orthogonal(left: float, right: float, bottom: float, top: float, z_near: float, z_far: float) static`

Creates a new [Projection](class_projection.md) that projects positions using an orthogonal projection with the given clipping planes.

### `create_orthogonal_aspect(size: float, aspect: float, z_near: float, z_far: float, flip_fov: bool = false) static`

Creates a new [Projection](class_projection.md) that projects positions using an orthogonal projection with the given size, X:Y aspect ratio, and clipping planes.
				`flip_fov` determines whether the projection's field of view is flipped over its diagonal.

### `create_perspective(fovy: float, aspect: float, z_near: float, z_far: float, flip_fov: bool = false) static`

Creates a new [Projection](class_projection.md) that projects positions using a perspective projection with the given Y-axis field of view (in degrees), X:Y aspect ratio, and clipping planes.
				`flip_fov` determines whether the projection's field of view is flipped over its diagonal.

### `create_perspective_hmd(fovy: float, aspect: float, z_near: float, z_far: float, flip_fov: bool, eye: int, intraocular_dist: float, convergence_dist: float) static`

Creates a new [Projection](class_projection.md) that projects positions using a perspective projection with the given Y-axis field of view (in degrees), X:Y aspect ratio, and clipping distances. The projection is adjusted for a head-mounted display with the given distance between eyes and distance to a point that can be focused on.
				`eye` creates the projection for the left eye when set to 1, or the right eye when set to 2.
				`flip_fov` determines whether the projection's field of view is flipped over its diagonal.

### `determinant() const`

Returns a scalar value that is the signed factor by which areas are scaled by this matrix. If the sign is negative, the matrix flips the orientation of the area.
				The determinant can be used to calculate the invertibility of a matrix or solve linear systems of equations involving the matrix, among other applications.

### `flipped_y() const`

Returns a copy of this [Projection](class_projection.md) with the signs of the values of the Y column flipped.

### `get_aspect() const`

Returns the X:Y aspect ratio of this [Projection](class_projection.md)'s viewport.

### `get_far_plane_half_extents() const`

Returns the dimensions of the far clipping plane of the projection, divided by two.

### `get_fov() const`

Returns the horizontal field of view of the projection (in degrees).

### `get_fovy(fovx: float, aspect: float) static`

Returns the vertical field of view of the projection (in degrees) associated with the given horizontal field of view (in degrees) and aspect ratio.
				**Note:** Unlike most methods of [Projection](class_projection.md), `aspect` is expected to be 1 divided by the X:Y aspect ratio.

### `get_lod_multiplier() const`

Returns the factor by which the visible level of detail is scaled by this [Projection](class_projection.md).

### `get_pixels_per_meter(for_pixel_width: int) const`

Returns `for_pixel_width` divided by the viewport's width measured in meters on the near plane, after this [Projection](class_projection.md) is applied.

### `get_projection_plane(plane: int) const`

Returns the clipping plane of this [Projection](class_projection.md) whose index is given by `plane`.
				`plane` should be equal to one of `PLANE_NEAR`, `PLANE_FAR`, `PLANE_LEFT`, `PLANE_TOP`, `PLANE_RIGHT`, or `PLANE_BOTTOM`.

### `get_viewport_half_extents() const`

Returns the dimensions of the viewport plane that this [Projection](class_projection.md) projects positions onto, divided by two.

### `get_z_far() const`

Returns the distance for this [Projection](class_projection.md) beyond which positions are clipped.

### `get_z_near() const`

Returns the distance for this [Projection](class_projection.md) before which positions are clipped.

### `inverse() const`

Returns a [Projection](class_projection.md) that performs the inverse of this [Projection](class_projection.md)'s projective transformation.

### `is_orthogonal() const`

Returns `true` if this [Projection](class_projection.md) performs an orthogonal projection.

### `jitter_offseted(offset: Vector2) const`

Returns a [Projection](class_projection.md) with the X and Y values from the given [Vector2](class_vector2.md) added to the first and second values of the final column respectively.

### `perspective_znear_adjusted(new_znear: float) const`

Returns a [Projection](class_projection.md) with the near clipping distance adjusted to be `new_znear`.
				**Note:** The original [Projection](class_projection.md) must be a perspective projection.

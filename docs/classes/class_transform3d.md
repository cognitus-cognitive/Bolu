# Transform3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**A 3×4 matrix representing a 3D transformation.**

## Description

The [Transform3D](class_transform3d.md) built-in [Variant](class_variant.md) type is a 3×4 matrix representing a transformation in 3D space. It contains a [Basis](class_basis.md), which on its own can represent rotation, scale, and shear. Additionally, combined with its own `origin`, the transform can also represent a translation.
		For a general introduction, see the [Matrices and transforms](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/math/matrices_and_transforms.html) tutorial.
		**Note:** Bolu uses a [right-handed coordinate system](https://en.wikipedia.org/wiki/Right-hand_rule), which is a common standard. For directions, the convention for built-in types like [Camera3D](class_camera3d.md) is for -Z to point forward (+X is right, +Y is up, and +Z is back). Other objects may use different direction conventions. For more information, see the [3D asset direction conventions](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/assets_pipeline/importing_3d_scenes/model_export_considerations.html#d-asset-direction-conventions) tutorial.
		**Note:** In a boolean context, a Transform3D will evaluate to `false` if it's equal to `IDENTITY`. Otherwise, a Transform3D will always evaluate to `true`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Basis](class_basis.md) | `basis` | `Basis(1, 0, 0, 0, 1, 0, 0, 0, 1)` |
| [Vector3](class_vector3.md) | `origin` | `Vector3(0, 0, 0)` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Transform3D](class_transform3d.md) | `affine_inverse() const` |
| [Transform3D](class_transform3d.md) | `interpolate_with(xform: Transform3D, weight: float) const` |
| [Transform3D](class_transform3d.md) | `inverse() const` |
| [bool](class_bool.md) | `is_equal_approx(xform: Transform3D) const` |
| [bool](class_bool.md) | `is_finite() const` |
| [Transform3D](class_transform3d.md) | `looking_at(target: Vector3, up: Vector3 = Vector3(0, 1, 0), use_model_front: bool = false) const` |
| [Transform3D](class_transform3d.md) | `orthonormalized() const` |
| [Transform3D](class_transform3d.md) | `rotated(axis: Vector3, angle: float) const` |
| [Transform3D](class_transform3d.md) | `rotated_local(axis: Vector3, angle: float) const` |
| [Transform3D](class_transform3d.md) | `scaled(scale: Vector3) const` |
| [Transform3D](class_transform3d.md) | `scaled_local(scale: Vector3) const` |
| [Transform3D](class_transform3d.md) | `translated(offset: Vector3) const` |
| [Transform3D](class_transform3d.md) | `translated_local(offset: Vector3) const` |

## Enumerations & Constants

- `IDENTITY = Transform3D(1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0)` — The identity [Transform3D](class_transform3d.md). This is a transform with no translation, no rotation, and a scale of `Vector3.ONE`. Its `basis` is equal to `Basis.IDENTITY`. This also means that:
			- Its `Basis.x` points right (`Vector3.RIGHT`);
			- Its `Basis.y` points up (`Vector3.UP`);
			- Its `Basis.z` points back (`Vector3.BACK`).
			
var transform = Transform3D.IDENTITY
			var basis = transform.basis
			print("| X | Y | Z | Origin")
			print("| %.f | %.f | %.f | %.f" % [basis.x.x, basis.y.x, basis.z.x, transform.origin.x])
			print("| %.f | %.f | %.f | %.f" % [basis.x.y, basis.y.y, basis.z.y, transform.origin.y])
			print("| %.f | %.f | %.f | %.f" % [basis.x.z, basis.y.z, basis.z.z, transform.origin.z])
			# Prints:
			# | X | Y | Z | Origin
			# | 1 | 0 | 0 | 0
			# | 0 | 1 | 0 | 0
			# | 0 | 0 | 1 | 0

			If a [Vector3](class_vector3.md), an [AABB](class_aabb.md), a [Plane](class_plane.md), a [PackedVector3Array](class_packedvector3array.md), or another [Transform3D](class_transform3d.md) is transformed (multiplied) by this constant, no transformation occurs.
			**Note:** In GDScript, this constant is equivalent to creating a [constructor Transform3D] without any arguments. It can be used to make your code clearer, and for consistency with C#.
- `FLIP_X = Transform3D(-1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0)` — [Transform3D](class_transform3d.md) with mirroring applied perpendicular to the YZ plane. Its `basis` is equal to `Basis.FLIP_X`.
- `FLIP_Y = Transform3D(1, 0, 0, 0, -1, 0, 0, 0, 1, 0, 0, 0)` — [Transform3D](class_transform3d.md) with mirroring applied perpendicular to the XZ plane. Its `basis` is equal to `Basis.FLIP_Y`.
- `FLIP_Z = Transform3D(1, 0, 0, 0, 1, 0, 0, 0, -1, 0, 0, 0)` — [Transform3D](class_transform3d.md) with mirroring applied perpendicular to the XY plane. Its `basis` is equal to `Basis.FLIP_Z`.

## Property Descriptions

### `basis` (`Basis`)

The [Basis](class_basis.md) of this transform. It is composed by 3 axes (`Basis.x`, `Basis.y`, and `Basis.z`). Together, these represent the transform's rotation, scale, and shear.

### `origin` (`Vector3`)

The translation offset of this transform. In 3D space, this can be seen as the position.

## Method Descriptions

### `affine_inverse() const`

Returns the inverted version of this transform. Unlike `inverse`, this method works with almost any `basis`, including non-uniform ones, but is slower. See also `Basis.inverse`.
				**Note:** For this method to return correctly, the transform's `basis` needs to have a determinant that is not exactly `0.0` (see `Basis.determinant`).

### `interpolate_with(xform: Transform3D, weight: float) const`

Returns the result of the linear interpolation between this transform and `xform` by the given `weight`.
				The `weight` should be between `0.0` and `1.0` (inclusive). Values outside this range are allowed and can be used to perform *extrapolation* instead.

### `inverse() const`

Returns the [inverted version of this transform](https://en.wikipedia.org/wiki/Invertible_matrix). See also `Basis.inverse`.
				**Note:** For this method to return correctly, the transform's `basis` needs to be *orthonormal* (see `orthonormalized`). That means the basis should only represent a rotation. If it does not, use `affine_inverse` instead.

### `is_equal_approx(xform: Transform3D) const`

Returns `true` if this transform and `xform` are approximately equal, by running `@GlobalScope.is_equal_approx` on each component.

### `is_finite() const`

Returns `true` if this transform is finite, by calling `@GlobalScope.is_finite` on each component.

### `looking_at(target: Vector3, up: Vector3 = Vector3(0, 1, 0), use_model_front: bool = false) const`

Returns a copy of this transform rotated so that the forward axis (-Z) points towards the `target` position.
				The up axis (+Y) points as close to the `up` vector as possible while staying perpendicular to the forward axis. The resulting transform is orthonormalized. The existing rotation, scale, and skew information from the original transform is discarded. The `target` and `up` vectors cannot be zero, cannot be parallel to each other, and are defined in global/parent space.
				If `use_model_front` is `true`, the +Z axis (asset front) is treated as forward (implies +X is left) and points toward the `target` position. By default, the -Z axis (camera forward) is treated as forward (implies +X is right).

### `orthonormalized() const`

Returns a copy of this transform with its `basis` orthonormalized. An orthonormal basis is both *orthogonal* (the axes are perpendicular to each other) and *normalized* (the axes have a length of `1.0`), which also means it can only represent a rotation. See also `Basis.orthonormalized`.

### `rotated(axis: Vector3, angle: float) const`

Returns a copy of this transform rotated around the given `axis` by the given `angle` (in radians).
				The `axis` must be a normalized vector (see `Vector3.normalized`). If `angle` is positive, the basis is rotated counter-clockwise around the axis.
				This method is an optimized version of multiplying the given transform `X` with a corresponding rotation transform `R` from the left, i.e., `R * X`.
				This can be seen as transforming with respect to the global/parent frame.

### `rotated_local(axis: Vector3, angle: float) const`

Returns a copy of this transform rotated around the given `axis` by the given `angle` (in radians).
				The `axis` must be a normalized vector in the transform's local coordinate system. For example, to rotate around the local X-axis, use `Vector3.RIGHT`.
				This method is an optimized version of multiplying the given transform `X` with a corresponding rotation transform `R` from the right, i.e., `X * R`.
				This can be seen as transforming with respect to the local frame.

### `scaled(scale: Vector3) const`

Returns a copy of this transform scaled by the given `scale` factor.
				This method is an optimized version of multiplying the given transform `X` with a corresponding scaling transform `S` from the left, i.e., `S * X`.
				This can be seen as transforming with respect to the global/parent frame.

### `scaled_local(scale: Vector3) const`

Returns a copy of this transform scaled by the given `scale` factor.
				This method is an optimized version of multiplying the given transform `X` with a corresponding scaling transform `S` from the right, i.e., `X * S`.
				This can be seen as transforming with respect to the local frame.

### `translated(offset: Vector3) const`

Returns a copy of this transform translated by the given `offset`.
				This method is an optimized version of multiplying the given transform `X` with a corresponding translation transform `T` from the left, i.e., `T * X`.
				This can be seen as transforming with respect to the global/parent frame.

### `translated_local(offset: Vector3) const`

Returns a copy of this transform translated by the given `offset`.
				This method is an optimized version of multiplying the given transform `X` with a corresponding translation transform `T` from the right, i.e., `X * T`.
				This can be seen as transforming with respect to the local frame.

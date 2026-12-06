# Transform2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**A 2×3 matrix representing a 2D transformation.**

## Description

The [Transform2D](class_transform2d.md) built-in [Variant](class_variant.md) type is a 2×3 `matrix`(https://en.wikipedia.org/wiki/Matrix_(mathematics)) representing a transformation in 2D space. It contains three [Vector2](class_vector2.md) values: `x`, `y`, and `origin`. Together, they can represent translation, rotation, scale, and skew.
		The `x` and `y` axes form a 2×2 matrix, known as the transform's **basis**. The length of each axis (`Vector2.length`) influences the transform's scale, while the direction of all axes influence the rotation. Usually, both axes are perpendicular to one another. However, when you rotate one axis individually, the transform becomes skewed. Applying a skewed transform to a 2D sprite will make the sprite appear distorted.
		For a general introduction, see the [Matrices and transforms](https://github.com/cognitus-cognitive/Bolu/tree/main/docs/tutorials/math/matrices_and_transforms.html) tutorial.
		**Note:** Unlike [Transform3D](class_transform3d.md), there is no 2D equivalent to the [Basis](class_basis.md) type. All mentions of "basis" refer to the `x` and `y` components of [Transform2D](class_transform2d.md).
		**Note:** In a boolean context, a Transform2D will evaluate to `false` if it's equal to `IDENTITY`. Otherwise, a Transform2D will always evaluate to `true`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector2](class_vector2.md) | `origin` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `x` | `Vector2(1, 0)` |
| [Vector2](class_vector2.md) | `y` | `Vector2(0, 1)` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Transform2D](class_transform2d.md) | `affine_inverse() const` |
| [Vector2](class_vector2.md) | `basis_xform(v: Vector2) const` |
| [Vector2](class_vector2.md) | `basis_xform_inv(v: Vector2) const` |
| [float](class_float.md) | `determinant() const` |
| [Vector2](class_vector2.md) | `get_origin() const` |
| [float](class_float.md) | `get_rotation() const` |
| [Vector2](class_vector2.md) | `get_scale() const` |
| [float](class_float.md) | `get_skew() const` |
| [Transform2D](class_transform2d.md) | `interpolate_with(xform: Transform2D, weight: float) const` |
| [Transform2D](class_transform2d.md) | `inverse() const` |
| [bool](class_bool.md) | `is_conformal() const` |
| [bool](class_bool.md) | `is_equal_approx(xform: Transform2D) const` |
| [bool](class_bool.md) | `is_finite() const` |
| [Transform2D](class_transform2d.md) | `looking_at(target: Vector2 = Vector2(0, 0)) const` |
| [Transform2D](class_transform2d.md) | `orthonormalized() const` |
| [Transform2D](class_transform2d.md) | `rotated(angle: float) const` |
| [Transform2D](class_transform2d.md) | `rotated_local(angle: float) const` |
| [Transform2D](class_transform2d.md) | `scaled(scale: Vector2) const` |
| [Transform2D](class_transform2d.md) | `scaled_local(scale: Vector2) const` |
| [Transform2D](class_transform2d.md) | `translated(offset: Vector2) const` |
| [Transform2D](class_transform2d.md) | `translated_local(offset: Vector2) const` |

## Enumerations & Constants

- `IDENTITY = Transform2D(1, 0, 0, 1, 0, 0)` — The identity [Transform2D](class_transform2d.md). This is a transform with no translation, no rotation, and a scale of `Vector2.ONE`. This also means that:
			- The `x` points right (`Vector2.RIGHT`);
			- The `y` points down (`Vector2.DOWN`).
			
var transform = Transform2D.IDENTITY
			print("| X | Y | Origin")
			print("| %.f | %.f | %.f" % [transform.x.x, transform.y.x, transform.origin.x])
			print("| %.f | %.f | %.f" % [transform.x.y, transform.y.y, transform.origin.y])
			# Prints:
			# | X | Y | Origin
			# | 1 | 0 | 0
			# | 0 | 1 | 0

			If a [Vector2](class_vector2.md), a [Rect2](class_rect2.md), a [PackedVector2Array](class_packedvector2array.md), or another [Transform2D](class_transform2d.md) is transformed (multiplied) by this constant, no transformation occurs.
			**Note:** In GDScript, this constant is equivalent to creating a [constructor Transform2D] without any arguments. It can be used to make your code clearer, and for consistency with C#.
- `FLIP_X = Transform2D(-1, 0, 0, 1, 0, 0)` — When any transform is multiplied by `FLIP_X`, it negates all components of the `x` axis (the X column).
			When `FLIP_X` is multiplied by any transform, it negates the `Vector2.x` component of all axes (the X row).
- `FLIP_Y = Transform2D(1, 0, 0, -1, 0, 0)` — When any transform is multiplied by `FLIP_Y`, it negates all components of the `y` axis (the Y column).
			When `FLIP_Y` is multiplied by any transform, it negates the `Vector2.y` component of all axes (the Y row).

## Property Descriptions

### `origin` (`Vector2`)

The translation offset of this transform, and the column `2` of the matrix. In 2D space, this can be seen as the position.

### `x` (`Vector2`)

The transform basis's X axis, and the column `0` of the matrix. Combined with `y`, this represents the transform's rotation, scale, and skew.
			On the identity transform, this vector points right (`Vector2.RIGHT`).

### `y` (`Vector2`)

The transform basis's Y axis, and the column `1` of the matrix. Combined with `x`, this represents the transform's rotation, scale, and skew.
			On the identity transform, this vector points down (`Vector2.DOWN`).

## Method Descriptions

### `affine_inverse() const`

Returns the inverted version of this transform. Unlike `inverse`, this method works with almost any basis, including non-uniform ones, but is slower.
				**Note:** For this method to return correctly, the transform's basis needs to have a determinant that is not exactly `0.0` (see `determinant`).

### `basis_xform(v: Vector2) const`

Returns a copy of the `v` vector, transformed (multiplied) by the transform basis's matrix. Unlike the multiplication operator (`*`), this method ignores the `origin`.

### `basis_xform_inv(v: Vector2) const`

Returns a copy of the `v` vector, transformed (multiplied) by the inverse transform basis's matrix (see `inverse`). This method ignores the `origin`.
				**Note:** This method assumes that this transform's basis is *orthonormal* (see `orthonormalized`). If the basis is not orthonormal, `transform.affine_inverse().basis_xform(vector)` should be used instead (see `affine_inverse`).

### `determinant() const`

Returns the `determinant`(https://en.wikipedia.org/wiki/Determinant) of this transform basis's matrix. For advanced math, this number can be used to determine a few attributes:
				- If the determinant is exactly `0.0`, the basis is not invertible (see `inverse`).
				- If the determinant is a negative number, the basis represents a negative scale.
				**Note:** If the basis's scale is the same for every axis, its determinant is always that scale by the power of 2.

### `get_origin() const`

Returns this transform's translation. Equivalent to `origin`.

### `get_rotation() const`

Returns this transform's rotation (in radians). This is equivalent to `x`'s angle (see `Vector2.angle`).

### `get_scale() const`

Returns the length of both `x` and `y`, as a [Vector2](class_vector2.md). If this transform's basis is not skewed, this value is the scaling factor. It is not affected by rotation.
				

```gdscript
var my_transform = Transform2D(
					Vector2(2, 0),
					Vector2(0, 4),
					Vector2(0, 0)
				)
				# Rotating the Transform2D in any way preserves its scale.
				my_transform = my_transform.rotated(TAU / 2)

				print(my_transform.get_scale()) # Prints (2.0, 4.0)
```

				
```csharp
var myTransform = new Transform2D(
					Vector3(2.0f, 0.0f),
					Vector3(0.0f, 4.0f),
					Vector3(0.0f, 0.0f)
				);
				// Rotating the Transform2D in any way preserves its scale.
				myTransform = myTransform.Rotated(Mathf.Tau / 2.0f);

				GD.Print(myTransform.GetScale()); // Prints (2, 4)
```

				**Note:** If the value returned by `determinant` is negative, the scale is also negative.

### `get_skew() const`

Returns this transform's skew (in radians).

### `interpolate_with(xform: Transform2D, weight: float) const`

Returns the result of the linear interpolation between this transform and `xform` by the given `weight`.
				The `weight` should be between `0.0` and `1.0` (inclusive). Values outside this range are allowed and can be used to perform *extrapolation* instead.

### `inverse() const`

Returns the [inverted version of this transform](https://en.wikipedia.org/wiki/Invertible_matrix).
				**Note:** For this method to return correctly, the transform's basis needs to be *orthonormal* (see `orthonormalized`). That means the basis should only represent a rotation. If it does not, use `affine_inverse` instead.

### `is_conformal() const`

Returns `true` if this transform's basis is conformal. A conformal basis is both *orthogonal* (the axes are perpendicular to each other) and *uniform* (the axes share the same length). This method can be especially useful during physics calculations.

### `is_equal_approx(xform: Transform2D) const`

Returns `true` if this transform and `xform` are approximately equal, by running `@GlobalScope.is_equal_approx` on each component.

### `is_finite() const`

Returns `true` if this transform is finite, by calling `@GlobalScope.is_finite` on each component.

### `looking_at(target: Vector2 = Vector2(0, 0)) const`

Returns a copy of the transform rotated such that the rotated X-axis points towards the `target` position, in global space.

### `orthonormalized() const`

Returns a copy of this transform with its basis orthonormalized. An orthonormal basis is both *orthogonal* (the axes are perpendicular to each other) and *normalized* (the axes have a length of `1.0`), which also means it can only represent a rotation.

### `rotated(angle: float) const`

Returns a copy of this transform rotated by the given `angle` (in radians).
				If `angle` is positive, the transform is rotated clockwise.
				This method is an optimized version of multiplying the given transform `X` with a corresponding rotation transform `R` from the left, i.e., `R * X`.
				This can be seen as transforming with respect to the global/parent frame.

### `rotated_local(angle: float) const`

Returns a copy of the transform rotated by the given `angle` (in radians).
				This method is an optimized version of multiplying the given transform `X` with a corresponding rotation transform `R` from the right, i.e., `X * R`.
				This can be seen as transforming with respect to the local frame.

### `scaled(scale: Vector2) const`

Returns a copy of the transform scaled by the given `scale` factor.
				This method is an optimized version of multiplying the given transform `X` with a corresponding scaling transform `S` from the left, i.e., `S * X`.
				This can be seen as transforming with respect to the global/parent frame.

### `scaled_local(scale: Vector2) const`

Returns a copy of the transform scaled by the given `scale` factor.
				This method is an optimized version of multiplying the given transform `X` with a corresponding scaling transform `S` from the right, i.e., `X * S`.
				This can be seen as transforming with respect to the local frame.

### `translated(offset: Vector2) const`

Returns a copy of the transform translated by the given `offset`.
				This method is an optimized version of multiplying the given transform `X` with a corresponding translation transform `T` from the left, i.e., `T * X`.
				This can be seen as transforming with respect to the global/parent frame.

### `translated_local(offset: Vector2) const`

Returns a copy of the transform translated by the given `offset`.
				This method is an optimized version of multiplying the given transform `X` with a corresponding translation transform `T` from the right, i.e., `X * T`.
				This can be seen as transforming with respect to the local frame.

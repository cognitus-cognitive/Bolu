# Vector4

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**A 4D vector using floating-point coordinates.**

## Description

A 4-element structure that can be used to represent 4D coordinates or any other quadruplet of numeric values.
		It uses floating-point coordinates. By default, these floating-point values use 32-bit precision, unlike [float](class_float.md) which is always 64-bit. If double precision is needed, compile the engine with the option `precision=double`.
		See [Vector4i](class_vector4i.md) for its integer counterpart.
		**Note:** In a boolean context, a Vector4 will evaluate to `false` if it's equal to `Vector4(0, 0, 0, 0)`. Otherwise, a Vector4 will always evaluate to `true`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `w` | `0.0` |
| [float](class_float.md) | `x` | `0.0` |
| [float](class_float.md) | `y` | `0.0` |
| [float](class_float.md) | `z` | `0.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Vector4](class_vector4.md) | `abs() const` |
| [Vector4](class_vector4.md) | `ceil() const` |
| [Vector4](class_vector4.md) | `clamp(min: Vector4, max: Vector4) const` |
| [Vector4](class_vector4.md) | `clampf(min: float, max: float) const` |
| [Vector4](class_vector4.md) | `cubic_interpolate(b: Vector4, pre_a: Vector4, post_b: Vector4, weight: float) const` |
| [Vector4](class_vector4.md) | `cubic_interpolate_in_time(b: Vector4, pre_a: Vector4, post_b: Vector4, weight: float, b_t: float, pre_a_t: float, post_b_t: float) const` |
| [Vector4](class_vector4.md) | `direction_to(to: Vector4) const` |
| [float](class_float.md) | `distance_squared_to(to: Vector4) const` |
| [float](class_float.md) | `distance_to(to: Vector4) const` |
| [float](class_float.md) | `dot(with: Vector4) const` |
| [Vector4](class_vector4.md) | `floor() const` |
| [Vector4](class_vector4.md) | `inverse() const` |
| [bool](class_bool.md) | `is_equal_approx(to: Vector4) const` |
| [bool](class_bool.md) | `is_finite() const` |
| [bool](class_bool.md) | `is_normalized() const` |
| [bool](class_bool.md) | `is_zero_approx() const` |
| [float](class_float.md) | `length() const` |
| [float](class_float.md) | `length_squared() const` |
| [Vector4](class_vector4.md) | `lerp(to: Vector4, weight: float) const` |
| [Vector4](class_vector4.md) | `max(with: Vector4) const` |
| [int](class_int.md) | `max_axis_index() const` |
| [Vector4](class_vector4.md) | `maxf(with: float) const` |
| [Vector4](class_vector4.md) | `min(with: Vector4) const` |
| [int](class_int.md) | `min_axis_index() const` |
| [Vector4](class_vector4.md) | `minf(with: float) const` |
| [Vector4](class_vector4.md) | `normalized() const` |
| [Vector4](class_vector4.md) | `posmod(mod: float) const` |
| [Vector4](class_vector4.md) | `posmodv(modv: Vector4) const` |
| [Vector4](class_vector4.md) | `round() const` |
| [Vector4](class_vector4.md) | `sign() const` |
| [Vector4](class_vector4.md) | `snapped(step: Vector4) const` |
| [Vector4](class_vector4.md) | `snappedf(step: float) const` |

## Enumerations & Constants

- [Axis] `AXIS_X = 0` — Enumerated value for the X axis. Returned by `max_axis_index` and `min_axis_index`.
- [Axis] `AXIS_Y = 1` — Enumerated value for the Y axis. Returned by `max_axis_index` and `min_axis_index`.
- [Axis] `AXIS_Z = 2` — Enumerated value for the Z axis. Returned by `max_axis_index` and `min_axis_index`.
- [Axis] `AXIS_W = 3` — Enumerated value for the W axis. Returned by `max_axis_index` and `min_axis_index`.
- `ZERO = Vector4(0, 0, 0, 0)` — Zero vector, a vector with all components set to `0`.
- `ONE = Vector4(1, 1, 1, 1)` — One vector, a vector with all components set to `1`.
- `INF = Vector4(inf, inf, inf, inf)` — Infinity vector, a vector with all components set to `@GDScript.INF`.

## Property Descriptions

### `w` (`float`)

The vector's W component. Also accessible by using the index position ``3``.

### `x` (`float`)

The vector's X component. Also accessible by using the index position ``0``.

### `y` (`float`)

The vector's Y component. Also accessible by using the index position ``1``.

### `z` (`float`)

The vector's Z component. Also accessible by using the index position ``2``.

## Method Descriptions

### `abs() const`

Returns a new vector with all components in absolute values (i.e. positive).

### `ceil() const`

Returns a new vector with all components rounded up (towards positive infinity).

### `clamp(min: Vector4, max: Vector4) const`

Returns a new vector with all components clamped between the components of `min` and `max`, by running `@GlobalScope.clamp` on each component.

### `clampf(min: float, max: float) const`

Returns a new vector with all components clamped between `min` and `max`, by running `@GlobalScope.clamp` on each component.

### `cubic_interpolate(b: Vector4, pre_a: Vector4, post_b: Vector4, weight: float) const`

Performs a cubic interpolation between this vector and `b` using `pre_a` and `post_b` as handles, and returns the result at position `weight`. `weight` is on the range of 0.0 to 1.0, representing the amount of interpolation.

### `cubic_interpolate_in_time(b: Vector4, pre_a: Vector4, post_b: Vector4, weight: float, b_t: float, pre_a_t: float, post_b_t: float) const`

Performs a cubic interpolation between this vector and `b` using `pre_a` and `post_b` as handles, and returns the result at position `weight`. `weight` is on the range of 0.0 to 1.0, representing the amount of interpolation.
				It can perform smoother interpolation than `cubic_interpolate` by the time values.

### `direction_to(to: Vector4) const`

Returns the normalized vector pointing from this vector to `to`. This is equivalent to using `(b - a).normalized()`.

### `distance_squared_to(to: Vector4) const`

Returns the squared [Euclidean distance](https://en.wikipedia.org/wiki/Euclidean_distance) between this vector and `to`.
				This method runs faster than `distance_to`, so prefer it if you need to compare vectors or need the squared distance for some formula.

### `distance_to(to: Vector4) const`

Returns the [Euclidean distance](https://en.wikipedia.org/wiki/Euclidean_distance) between this vector and `to`.

### `dot(with: Vector4) const`

Returns the dot product of this vector and `with`.

### `floor() const`

Returns a new vector with all components rounded down (towards negative infinity).

### `inverse() const`

Returns the inverse of the vector. This is the same as `Vector4(1.0 / v.x, 1.0 / v.y, 1.0 / v.z, 1.0 / v.w)`.

### `is_equal_approx(to: Vector4) const`

Returns `true` if this vector and `to` are approximately equal, by running `@GlobalScope.is_equal_approx` on each component.

### `is_finite() const`

Returns `true` if this vector is finite, by calling `@GlobalScope.is_finite` on each component.

### `is_normalized() const`

Returns `true` if the vector is normalized, i.e. its length is approximately equal to 1.

### `is_zero_approx() const`

Returns `true` if this vector's values are approximately zero, by running `@GlobalScope.is_zero_approx` on each component.
				This method is faster than using `is_equal_approx` with one value as a zero vector.

### `length() const`

Returns the length (magnitude) of this vector.

### `length_squared() const`

Returns the squared length (squared magnitude) of this vector.
				This method runs faster than `length`, so prefer it if you need to compare vectors or need the squared distance for some formula.

### `lerp(to: Vector4, weight: float) const`

Returns the result of the linear interpolation between this vector and `to` by amount `weight`. `weight` is on the range of `0.0` to `1.0`, representing the amount of interpolation.

### `max(with: Vector4) const`

Returns the component-wise maximum of this and `with`, equivalent to `Vector4(maxf(x, with.x), maxf(y, with.y), maxf(z, with.z), maxf(w, with.w))`.

### `max_axis_index() const`

Returns the axis of the vector's highest value. See `AXIS_*` constants. If all components are equal, this method returns `AXIS_X`.

### `maxf(with: float) const`

Returns the component-wise maximum of this and `with`, equivalent to `Vector4(maxf(x, with), maxf(y, with), maxf(z, with), maxf(w, with))`.

### `min(with: Vector4) const`

Returns the component-wise minimum of this and `with`, equivalent to `Vector4(minf(x, with.x), minf(y, with.y), minf(z, with.z), minf(w, with.w))`.

### `min_axis_index() const`

Returns the axis of the vector's lowest value. See `AXIS_*` constants. If all components are equal, this method returns `AXIS_W`.

### `minf(with: float) const`

Returns the component-wise minimum of this and `with`, equivalent to `Vector4(minf(x, with), minf(y, with), minf(z, with), minf(w, with))`.

### `normalized() const`

Returns the result of scaling the vector to unit length. Equivalent to `v / v.length()`. Returns `(0, 0, 0, 0)` if `v.length() == 0`. See also `is_normalized`.
				**Note:** This function may return incorrect values if the input vector length is near zero.

### `posmod(mod: float) const`

Returns a vector composed of the `@GlobalScope.fposmod` of this vector's components and `mod`.

### `posmodv(modv: Vector4) const`

Returns a vector composed of the `@GlobalScope.fposmod` of this vector's components and `modv`'s components.

### `round() const`

Returns a new vector with all components rounded to the nearest integer, with halfway cases rounded away from zero.

### `sign() const`

Returns a new vector with each component set to `1.0` if it's positive, `-1.0` if it's negative, and `0.0` if it's zero. The result is identical to calling `@GlobalScope.sign` on each component.

### `snapped(step: Vector4) const`

Returns a new vector with each component snapped to the nearest multiple of the corresponding component in `step`. This can also be used to round the components to an arbitrary number of decimals.

### `snappedf(step: float) const`

Returns a new vector with each component snapped to the nearest multiple of `step`. This can also be used to round the components to an arbitrary number of decimals.

# Vector2

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**A 2D vector using floating-point coordinates.**

## Description

A 2-element structure that can be used to represent 2D coordinates or any other pair of numeric values.
		It uses floating-point coordinates. By default, these floating-point values use 32-bit precision, unlike [float](class_float.md) which is always 64-bit. If double precision is needed, compile the engine with the option `precision=double`.
		See [Vector2i](class_vector2i.md) for its integer counterpart.
		**Note:** In a boolean context, a Vector2 will evaluate to `false` if it's equal to `Vector2(0, 0)`. Otherwise, a Vector2 will always evaluate to `true`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `x` | `0.0` |
| [float](class_float.md) | `y` | `0.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Vector2](class_vector2.md) | `abs() const` |
| [float](class_float.md) | `angle() const` |
| [float](class_float.md) | `angle_to(to: Vector2) const` |
| [float](class_float.md) | `angle_to_point(to: Vector2) const` |
| [float](class_float.md) | `aspect() const` |
| [Vector2](class_vector2.md) | `bezier_derivative(control_1: Vector2, control_2: Vector2, end: Vector2, t: float) const` |
| [Vector2](class_vector2.md) | `bezier_interpolate(control_1: Vector2, control_2: Vector2, end: Vector2, t: float) const` |
| [Vector2](class_vector2.md) | `bounce(n: Vector2) const` |
| [Vector2](class_vector2.md) | `ceil() const` |
| [Vector2](class_vector2.md) | `clamp(min: Vector2, max: Vector2) const` |
| [Vector2](class_vector2.md) | `clampf(min: float, max: float) const` |
| [float](class_float.md) | `cross(with: Vector2) const` |
| [Vector2](class_vector2.md) | `cubic_interpolate(b: Vector2, pre_a: Vector2, post_b: Vector2, weight: float) const` |
| [Vector2](class_vector2.md) | `cubic_interpolate_in_time(b: Vector2, pre_a: Vector2, post_b: Vector2, weight: float, b_t: float, pre_a_t: float, post_b_t: float) const` |
| [Vector2](class_vector2.md) | `direction_to(to: Vector2) const` |
| [float](class_float.md) | `distance_squared_to(to: Vector2) const` |
| [float](class_float.md) | `distance_to(to: Vector2) const` |
| [float](class_float.md) | `dot(with: Vector2) const` |
| [Vector2](class_vector2.md) | `floor() const` |
| [Vector2](class_vector2.md) | `from_angle(angle: float) static` |
| [bool](class_bool.md) | `is_equal_approx(to: Vector2) const` |
| [bool](class_bool.md) | `is_finite() const` |
| [bool](class_bool.md) | `is_normalized() const` |
| [bool](class_bool.md) | `is_zero_approx() const` |
| [float](class_float.md) | `length() const` |
| [float](class_float.md) | `length_squared() const` |
| [Vector2](class_vector2.md) | `lerp(to: Vector2, weight: float) const` |
| [Vector2](class_vector2.md) | `limit_length(length: float = 1.0) const` |
| [Vector2](class_vector2.md) | `max(with: Vector2) const` |
| [int](class_int.md) | `max_axis_index() const` |
| [Vector2](class_vector2.md) | `maxf(with: float) const` |
| [Vector2](class_vector2.md) | `min(with: Vector2) const` |
| [int](class_int.md) | `min_axis_index() const` |
| [Vector2](class_vector2.md) | `minf(with: float) const` |
| [Vector2](class_vector2.md) | `move_toward(to: Vector2, delta: float) const` |
| [Vector2](class_vector2.md) | `normalized() const` |
| [Vector2](class_vector2.md) | `orthogonal() const` |
| [Vector2](class_vector2.md) | `posmod(mod: float) const` |
| [Vector2](class_vector2.md) | `posmodv(modv: Vector2) const` |
| [Vector2](class_vector2.md) | `project(b: Vector2) const` |
| [Vector2](class_vector2.md) | `reflect(line: Vector2) const` |
| [Vector2](class_vector2.md) | `rotated(angle: float) const` |
| [Vector2](class_vector2.md) | `round() const` |
| [Vector2](class_vector2.md) | `sign() const` |
| [Vector2](class_vector2.md) | `slerp(to: Vector2, weight: float) const` |
| [Vector2](class_vector2.md) | `slide(n: Vector2) const` |
| [Vector2](class_vector2.md) | `snapped(step: Vector2) const` |
| [Vector2](class_vector2.md) | `snappedf(step: float) const` |

## Enumerations & Constants

- [Axis] `AXIS_X = 0` — Enumerated value for the X axis. Returned by `max_axis_index` and `min_axis_index`.
- [Axis] `AXIS_Y = 1` — Enumerated value for the Y axis. Returned by `max_axis_index` and `min_axis_index`.
- `ZERO = Vector2(0, 0)` — Zero vector, a vector with all components set to `0`.
- `ONE = Vector2(1, 1)` — One vector, a vector with all components set to `1`.
- `INF = Vector2(inf, inf)` — Infinity vector, a vector with all components set to `@GDScript.INF`.
- `LEFT = Vector2(-1, 0)` — Left unit vector. Represents the direction of left.
- `RIGHT = Vector2(1, 0)` — Right unit vector. Represents the direction of right.
- `UP = Vector2(0, -1)` — Up unit vector. Y is down in 2D, so this vector points -Y.
- `DOWN = Vector2(0, 1)` — Down unit vector. Y is down in 2D, so this vector points +Y.

## Property Descriptions

### `x` (`float`)

The vector's X component. Also accessible by using the index position ``0``.

### `y` (`float`)

The vector's Y component. Also accessible by using the index position ``1``.

## Method Descriptions

### `abs() const`

Returns a new vector with all components in absolute values (i.e. positive).

### `angle() const`

Returns this vector's angle with respect to the positive X axis, or `(1, 0)` vector, in radians.
				For example, `Vector2.RIGHT.angle()` will return zero, `Vector2.DOWN.angle()` will return `PI / 2` (a quarter turn, or 90 degrees), and `Vector2(1, -1).angle()` will return `-PI / 4` (a negative eighth turn, or -45 degrees).
				This is equivalent to calling `@GlobalScope.atan2` with `y` and `x`.
				[Illustration of the returned angle.](https://raw.githubusercontent.com/godotengine/godot-docs/master/img/vector2_angle.png)

### `angle_to(to: Vector2) const`

Returns the signed angle to the given vector, in radians. The result ranges from `-PI` to `PI` (inclusive).
				[Illustration of the returned angle.](https://raw.githubusercontent.com/godotengine/godot-docs/master/img/vector2_angle_to.png)

### `angle_to_point(to: Vector2) const`

Returns the signed angle between the X axis and the line from this vector to point `to`, in radians. The result ranges from `-PI` to `PI` (inclusive).
				`a.angle_to_point(b)` is equivalent to `(b - a).angle()`. See also `angle`.
				[Illustration of the returned angle.](https://raw.githubusercontent.com/godotengine/godot-docs/master/img/vector2_angle_to_point.png)

### `aspect() const`

Returns this vector's aspect ratio, which is `x` divided by `y`.

### `bezier_derivative(control_1: Vector2, control_2: Vector2, end: Vector2, t: float) const`

Returns the derivative at the given `t` on the [Bézier curve](https://en.wikipedia.org/wiki/B%C3%A9zier_curve) defined by this vector and the given `control_1`, `control_2`, and `end` points.

### `bezier_interpolate(control_1: Vector2, control_2: Vector2, end: Vector2, t: float) const`

Returns the point at the given `t` on the [Bézier curve](https://en.wikipedia.org/wiki/B%C3%A9zier_curve) defined by this vector and the given `control_1`, `control_2`, and `end` points.

### `bounce(n: Vector2) const`

Returns the vector "bounced off" from a line defined by the given normal `n` perpendicular to the line.
				**Note:** `bounce` performs the operation that most engines and frameworks call [code skip-lint]reflect()[/code].

### `ceil() const`

Returns a new vector with all components rounded up (towards positive infinity).

### `clamp(min: Vector2, max: Vector2) const`

Returns a new vector with all components clamped between the components of `min` and `max`, by running `@GlobalScope.clamp` on each component.

### `clampf(min: float, max: float) const`

Returns a new vector with all components clamped between `min` and `max`, by running `@GlobalScope.clamp` on each component.

### `cross(with: Vector2) const`

Returns the 2D analog of the cross product for this vector and `with`.
				This is the signed area of the parallelogram formed by the two vectors. If the second vector is clockwise from the first vector, then the cross product is the positive area. If counter-clockwise, the cross product is the negative area. If the two vectors are parallel this returns zero, making it useful for testing if two vectors are parallel.
				**Note:** Cross product is not defined in 2D mathematically. This method embeds the 2D vectors in the XY plane of 3D space and uses their cross product's Z component as the analog.

### `cubic_interpolate(b: Vector2, pre_a: Vector2, post_b: Vector2, weight: float) const`

Performs a cubic interpolation between this vector and `b` using `pre_a` and `post_b` as handles, and returns the result at position `weight`. `weight` is on the range of 0.0 to 1.0, representing the amount of interpolation.

### `cubic_interpolate_in_time(b: Vector2, pre_a: Vector2, post_b: Vector2, weight: float, b_t: float, pre_a_t: float, post_b_t: float) const`

Performs a cubic interpolation between this vector and `b` using `pre_a` and `post_b` as handles, and returns the result at position `weight`. `weight` is on the range of 0.0 to 1.0, representing the amount of interpolation.
				It can perform smoother interpolation than `cubic_interpolate` by the time values.

### `direction_to(to: Vector2) const`

Returns the normalized vector pointing from this vector to `to`.
				`a.direction_to(b)` is equivalent to `(b - a).normalized()`. See also `normalized`.

### `distance_squared_to(to: Vector2) const`

Returns the squared [Euclidean distance](https://en.wikipedia.org/wiki/Euclidean_distance) between this vector and `to`.
				This method runs faster than `distance_to`, so prefer it if you need to compare vectors or need the squared distance for some formula.

### `distance_to(to: Vector2) const`

Returns the [Euclidean distance](https://en.wikipedia.org/wiki/Euclidean_distance) between this vector and `to`.

### `dot(with: Vector2) const`

Returns the dot product of this vector and `with`. This can be used to compare the angle between two vectors. For example, this can be used to determine whether an enemy is facing the player.
				The dot product will be `0` for a right angle (90 degrees), greater than 0 for angles narrower than 90 degrees and lower than 0 for angles wider than 90 degrees.
				When using unit (normalized) vectors, the result will always be between `-1.0` (180 degree angle) when the vectors are facing opposite directions, and `1.0` (0 degree angle) when the vectors are aligned.
				**Note:** `a.dot(b)` is equivalent to `b.dot(a)`.

### `floor() const`

Returns a new vector with all components rounded down (towards negative infinity).

### `from_angle(angle: float) static`

Creates a [Vector2](class_vector2.md) rotated to the given `angle` in radians. This is equivalent to doing `Vector2(cos(angle), sin(angle))` or `Vector2.RIGHT.rotated(angle)`.
				
print(Vector2.from_angle(0)) # Prints (1.0, 0.0)
				print(Vector2(1, 0).angle()) # Prints 0.0, which is the angle used above.
				print(Vector2.from_angle(PI / 2)) # Prints (0.0, 1.0)

				**Note:** The length of the returned [Vector2](class_vector2.md) is *approximately* `1.0`, but is is not guaranteed to be exactly `1.0` due to floating-point precision issues. Call `normalized` on the returned [Vector2](class_vector2.md) if you require a unit vector.

### `is_equal_approx(to: Vector2) const`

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

### `lerp(to: Vector2, weight: float) const`

Returns the result of the linear interpolation between this vector and `to` by amount `weight`. `weight` is on the range of `0.0` to `1.0`, representing the amount of interpolation.

### `limit_length(length: float = 1.0) const`

Returns the vector with a maximum length by limiting its length to `length`. If the vector is non-finite, the result is undefined.

### `max(with: Vector2) const`

Returns the component-wise maximum of this and `with`, equivalent to `Vector2(maxf(x, with.x), maxf(y, with.y))`.

### `max_axis_index() const`

Returns the axis of the vector's highest value. See `AXIS_*` constants. If all components are equal, this method returns `AXIS_X`.

### `maxf(with: float) const`

Returns the component-wise maximum of this and `with`, equivalent to `Vector2(maxf(x, with), maxf(y, with))`.

### `min(with: Vector2) const`

Returns the component-wise minimum of this and `with`, equivalent to `Vector2(minf(x, with.x), minf(y, with.y))`.

### `min_axis_index() const`

Returns the axis of the vector's lowest value. See `AXIS_*` constants. If all components are equal, this method returns `AXIS_Y`.

### `minf(with: float) const`

Returns the component-wise minimum of this and `with`, equivalent to `Vector2(minf(x, with), minf(y, with))`.

### `move_toward(to: Vector2, delta: float) const`

Returns a new vector moved toward `to` by the fixed `delta` amount. Will not go past the final value.

### `normalized() const`

Returns the result of scaling the vector to unit length. Equivalent to `v / v.length()`. Returns `(0, 0)` if `v.length() == 0`. See also `is_normalized`.
				**Note:** This function may return incorrect values if the input vector length is near zero.

### `orthogonal() const`

Returns a perpendicular vector rotated 90 degrees counter-clockwise compared to the original, with the same length.

### `posmod(mod: float) const`

Returns a vector composed of the `@GlobalScope.fposmod` of this vector's components and `mod`.

### `posmodv(modv: Vector2) const`

Returns a vector composed of the `@GlobalScope.fposmod` of this vector's components and `modv`'s components.

### `project(b: Vector2) const`

Returns a new vector resulting from projecting this vector onto the given vector `b`. The resulting new vector is parallel to `b`. See also `slide`.
				**Note:** If the vector `b` is a zero vector, the components of the resulting new vector will be `@GDScript.NAN`.

### `reflect(line: Vector2) const`

Returns the result of reflecting the vector from a line defined by the given direction vector `line`.
				**Note:** `reflect` differs from what other engines and frameworks call [code skip-lint]reflect()[/code]. In other engines, [code skip-lint]reflect()[/code] takes a normal direction which is a direction perpendicular to the line. In Bolu, you specify the direction of the line directly. See also `bounce` which does what most engines call [code skip-lint]reflect()[/code].

### `rotated(angle: float) const`

Returns the result of rotating this vector by `angle` (in radians). See also `@GlobalScope.deg_to_rad`.

### `round() const`

Returns a new vector with all components rounded to the nearest integer, with halfway cases rounded away from zero.

### `sign() const`

Returns a new vector with each component set to `1.0` if it's positive, `-1.0` if it's negative, and `0.0` if it's zero. The result is identical to calling `@GlobalScope.sign` on each component.

### `slerp(to: Vector2, weight: float) const`

Returns the result of spherical linear interpolation between this vector and `to`, by amount `weight`. `weight` is on the range of 0.0 to 1.0, representing the amount of interpolation.
				This method also handles interpolating the lengths if the input vectors have different lengths. For the special case of one or both input vectors having zero length, this method behaves like `lerp`.

### `slide(n: Vector2) const`

Returns a new vector resulting from sliding this vector along a line with normal `n`. The resulting new vector is perpendicular to `n`, and is equivalent to this vector minus its projection on `n`. See also `project`.
				**Note:** The vector `n` must be normalized. See also `normalized`.

### `snapped(step: Vector2) const`

Returns a new vector with each component snapped to the nearest multiple of the corresponding component in `step`. This can also be used to round the components to an arbitrary number of decimals.

### `snappedf(step: float) const`

Returns a new vector with each component snapped to the nearest multiple of `step`. This can also be used to round the components to an arbitrary number of decimals.

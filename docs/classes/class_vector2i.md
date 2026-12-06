# Vector2i

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**A 2D vector using integer coordinates.**

## Description

A 2-element structure that can be used to represent 2D grid coordinates or any other pair of integers.
		It uses integer coordinates and is therefore preferable to [Vector2](class_vector2.md) when exact precision is required. Note that the values are limited to 32 bits, and unlike [Vector2](class_vector2.md) this cannot be configured with an engine build option. Use [int](class_int.md) or [PackedInt64Array](class_packedint64array.md) if 64-bit values are needed.
		**Note:** In a boolean context, a Vector2i will evaluate to `false` if it's equal to `Vector2i(0, 0)`. Otherwise, a Vector2i will always evaluate to `true`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `x` | `0` |
| [int](class_int.md) | `y` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Vector2i](class_vector2i.md) | `abs() const` |
| [float](class_float.md) | `aspect() const` |
| [Vector2i](class_vector2i.md) | `clamp(min: Vector2i, max: Vector2i) const` |
| [Vector2i](class_vector2i.md) | `clampi(min: int, max: int) const` |
| [int](class_int.md) | `distance_squared_to(to: Vector2i) const` |
| [float](class_float.md) | `distance_to(to: Vector2i) const` |
| [float](class_float.md) | `length() const` |
| [int](class_int.md) | `length_squared() const` |
| [Vector2i](class_vector2i.md) | `max(with: Vector2i) const` |
| [int](class_int.md) | `max_axis_index() const` |
| [Vector2i](class_vector2i.md) | `maxi(with: int) const` |
| [Vector2i](class_vector2i.md) | `min(with: Vector2i) const` |
| [int](class_int.md) | `min_axis_index() const` |
| [Vector2i](class_vector2i.md) | `mini(with: int) const` |
| [Vector2i](class_vector2i.md) | `sign() const` |
| [Vector2i](class_vector2i.md) | `snapped(step: Vector2i) const` |
| [Vector2i](class_vector2i.md) | `snappedi(step: int) const` |

## Enumerations & Constants

- [Axis] `AXIS_X = 0` — Enumerated value for the X axis. Returned by `max_axis_index` and `min_axis_index`.
- [Axis] `AXIS_Y = 1` — Enumerated value for the Y axis. Returned by `max_axis_index` and `min_axis_index`.
- `ZERO = Vector2i(0, 0)` — Zero vector, a vector with all components set to `0`.
- `ONE = Vector2i(1, 1)` — One vector, a vector with all components set to `1`.
- `MIN = Vector2i(-2147483648, -2147483648)` — Min vector, a vector with all components equal to `INT32_MIN`. Can be used as a negative integer equivalent of `Vector2.INF`.
- `MAX = Vector2i(2147483647, 2147483647)` — Max vector, a vector with all components equal to `INT32_MAX`. Can be used as an integer equivalent of `Vector2.INF`.
- `LEFT = Vector2i(-1, 0)` — Left unit vector. Represents the direction of left.
- `RIGHT = Vector2i(1, 0)` — Right unit vector. Represents the direction of right.
- `UP = Vector2i(0, -1)` — Up unit vector. Y is down in 2D, so this vector points -Y.
- `DOWN = Vector2i(0, 1)` — Down unit vector. Y is down in 2D, so this vector points +Y.

## Property Descriptions

### `x` (`int`)

The vector's X component. Also accessible by using the index position ``0``.

### `y` (`int`)

The vector's Y component. Also accessible by using the index position ``1``.

## Method Descriptions

### `abs() const`

Returns a new vector with all components in absolute values (i.e. positive).

### `aspect() const`

Returns the aspect ratio of this vector, the ratio of `x` to `y`.

### `clamp(min: Vector2i, max: Vector2i) const`

Returns a new vector with all components clamped between the components of `min` and `max`, by running `@GlobalScope.clamp` on each component.

### `clampi(min: int, max: int) const`

Returns a new vector with all components clamped between `min` and `max`, by running `@GlobalScope.clamp` on each component.

### `distance_squared_to(to: Vector2i) const`

Returns the squared [Euclidean distance](https://en.wikipedia.org/wiki/Euclidean_distance) between this vector and `to`.
				This method runs faster than `distance_to`, so prefer it if you need to compare vectors or need the squared distance for some formula.

### `distance_to(to: Vector2i) const`

Returns the [Euclidean distance](https://en.wikipedia.org/wiki/Euclidean_distance) between this vector and `to`.

### `length() const`

Returns the length (magnitude) of this vector.

### `length_squared() const`

Returns the squared length (squared magnitude) of this vector.
				This method runs faster than `length`, so prefer it if you need to compare vectors or need the squared distance for some formula.

### `max(with: Vector2i) const`

Returns the component-wise maximum of this and `with`, equivalent to `Vector2i(maxi(x, with.x), maxi(y, with.y))`.

### `max_axis_index() const`

Returns the axis of the vector's highest value. See `AXIS_*` constants. If all components are equal, this method returns `AXIS_X`.

### `maxi(with: int) const`

Returns the component-wise maximum of this and `with`, equivalent to `Vector2i(maxi(x, with), maxi(y, with))`.

### `min(with: Vector2i) const`

Returns the component-wise minimum of this and `with`, equivalent to `Vector2i(mini(x, with.x), mini(y, with.y))`.

### `min_axis_index() const`

Returns the axis of the vector's lowest value. See `AXIS_*` constants. If all components are equal, this method returns `AXIS_Y`.

### `mini(with: int) const`

Returns the component-wise minimum of this and `with`, equivalent to `Vector2i(mini(x, with), mini(y, with))`.

### `sign() const`

Returns a new vector with each component set to `1` if it's positive, `-1` if it's negative, and `0` if it's zero. The result is identical to calling `@GlobalScope.sign` on each component.

### `snapped(step: Vector2i) const`

Returns a new vector with each component snapped to the closest multiple of the corresponding component in `step`.

### `snappedi(step: int) const`

Returns a new vector with each component snapped to the closest multiple of `step`.

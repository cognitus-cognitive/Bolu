# Vector3i

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**A 3D vector using integer coordinates.**

## Description

A 3-element structure that can be used to represent 3D grid coordinates or any other triplet of integers.
		It uses integer coordinates and is therefore preferable to [Vector3](class_vector3.md) when exact precision is required. Note that the values are limited to 32 bits, and unlike [Vector3](class_vector3.md) this cannot be configured with an engine build option. Use [int](class_int.md) or [PackedInt64Array](class_packedint64array.md) if 64-bit values are needed.
		**Note:** In a boolean context, a Vector3i will evaluate to `false` if it's equal to `Vector3i(0, 0, 0)`. Otherwise, a Vector3i will always evaluate to `true`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `x` | `0` |
| [int](class_int.md) | `y` | `0` |
| [int](class_int.md) | `z` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Vector3i](class_vector3i.md) | `abs() const` |
| [Vector3i](class_vector3i.md) | `clamp(min: Vector3i, max: Vector3i) const` |
| [Vector3i](class_vector3i.md) | `clampi(min: int, max: int) const` |
| [int](class_int.md) | `distance_squared_to(to: Vector3i) const` |
| [float](class_float.md) | `distance_to(to: Vector3i) const` |
| [float](class_float.md) | `length() const` |
| [int](class_int.md) | `length_squared() const` |
| [Vector3i](class_vector3i.md) | `max(with: Vector3i) const` |
| [int](class_int.md) | `max_axis_index() const` |
| [Vector3i](class_vector3i.md) | `maxi(with: int) const` |
| [Vector3i](class_vector3i.md) | `min(with: Vector3i) const` |
| [int](class_int.md) | `min_axis_index() const` |
| [Vector3i](class_vector3i.md) | `mini(with: int) const` |
| [Vector3i](class_vector3i.md) | `sign() const` |
| [Vector3i](class_vector3i.md) | `snapped(step: Vector3i) const` |
| [Vector3i](class_vector3i.md) | `snappedi(step: int) const` |

## Enumerations & Constants

- [Axis] `AXIS_X = 0` — Enumerated value for the X axis. Returned by `max_axis_index` and `min_axis_index`.
- [Axis] `AXIS_Y = 1` — Enumerated value for the Y axis. Returned by `max_axis_index` and `min_axis_index`.
- [Axis] `AXIS_Z = 2` — Enumerated value for the Z axis. Returned by `max_axis_index` and `min_axis_index`.
- `ZERO = Vector3i(0, 0, 0)` — Zero vector, a vector with all components set to `0`.
- `ONE = Vector3i(1, 1, 1)` — One vector, a vector with all components set to `1`.
- `MIN = Vector3i(-2147483648, -2147483648, -2147483648)` — Min vector, a vector with all components equal to `INT32_MIN`. Can be used as a negative integer equivalent of `Vector3.INF`.
- `MAX = Vector3i(2147483647, 2147483647, 2147483647)` — Max vector, a vector with all components equal to `INT32_MAX`. Can be used as an integer equivalent of `Vector3.INF`.
- `LEFT = Vector3i(-1, 0, 0)` — Left unit vector. Represents the local direction of left, and the global direction of west.
- `RIGHT = Vector3i(1, 0, 0)` — Right unit vector. Represents the local direction of right, and the global direction of east.
- `UP = Vector3i(0, 1, 0)` — Up unit vector.
- `DOWN = Vector3i(0, -1, 0)` — Down unit vector.
- `FORWARD = Vector3i(0, 0, -1)` — Forward unit vector. Represents the local direction of forward, and the global direction of north.
- `BACK = Vector3i(0, 0, 1)` — Back unit vector. Represents the local direction of back, and the global direction of south.

## Property Descriptions

### `x` (`int`)

The vector's X component. Also accessible by using the index position ``0``.

### `y` (`int`)

The vector's Y component. Also accessible by using the index position ``1``.

### `z` (`int`)

The vector's Z component. Also accessible by using the index position ``2``.

## Method Descriptions

### `abs() const`

Returns a new vector with all components in absolute values (i.e. positive).

### `clamp(min: Vector3i, max: Vector3i) const`

Returns a new vector with all components clamped between the components of `min` and `max`, by running `@GlobalScope.clamp` on each component.

### `clampi(min: int, max: int) const`

Returns a new vector with all components clamped between `min` and `max`, by running `@GlobalScope.clamp` on each component.

### `distance_squared_to(to: Vector3i) const`

Returns the squared [Euclidean distance](https://en.wikipedia.org/wiki/Euclidean_distance) between this vector and `to`.
				This method runs faster than `distance_to`, so prefer it if you need to compare vectors or need the squared distance for some formula.

### `distance_to(to: Vector3i) const`

Returns the [Euclidean distance](https://en.wikipedia.org/wiki/Euclidean_distance) between this vector and `to`.

### `length() const`

Returns the length (magnitude) of this vector.

### `length_squared() const`

Returns the squared length (squared magnitude) of this vector.
				This method runs faster than `length`, so prefer it if you need to compare vectors or need the squared distance for some formula.

### `max(with: Vector3i) const`

Returns the component-wise maximum of this and `with`, equivalent to `Vector3i(maxi(x, with.x), maxi(y, with.y), maxi(z, with.z))`.

### `max_axis_index() const`

Returns the axis of the vector's highest value. See `AXIS_*` constants. If all components are equal, this method returns `AXIS_X`.

### `maxi(with: int) const`

Returns the component-wise maximum of this and `with`, equivalent to `Vector3i(maxi(x, with), maxi(y, with), maxi(z, with))`.

### `min(with: Vector3i) const`

Returns the component-wise minimum of this and `with`, equivalent to `Vector3i(mini(x, with.x), mini(y, with.y), mini(z, with.z))`.

### `min_axis_index() const`

Returns the axis of the vector's lowest value. See `AXIS_*` constants. If all components are equal, this method returns `AXIS_Z`.

### `mini(with: int) const`

Returns the component-wise minimum of this and `with`, equivalent to `Vector3i(mini(x, with), mini(y, with), mini(z, with))`.

### `sign() const`

Returns a new vector with each component set to `1` if it's positive, `-1` if it's negative, and `0` if it's zero. The result is identical to calling `@GlobalScope.sign` on each component.

### `snapped(step: Vector3i) const`

Returns a new vector with each component snapped to the closest multiple of the corresponding component in `step`.

### `snappedi(step: int) const`

Returns a new vector with each component snapped to the closest multiple of `step`.

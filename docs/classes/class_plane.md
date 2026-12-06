# Plane

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**A plane in Hessian normal form.**

## Description

Represents a normalized plane equation. `normal` is the normal of the plane (a, b, c normalized), and `d` is the distance from the origin to the plane (in the direction of "normal"). "Over" or "Above" the plane is considered the side of the plane towards where the normal is pointing.
		**Note:** In a boolean context, a plane will evaluate to `false` if all its components equal `0`. Otherwise, a plane will always evaluate to `true`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `d` | `0.0` |
| [Vector3](class_vector3.md) | `normal` | `Vector3(0, 0, 0)` |
| [float](class_float.md) | `x` | `0.0` |
| [float](class_float.md) | `y` | `0.0` |
| [float](class_float.md) | `z` | `0.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [float](class_float.md) | `distance_to(point: Vector3) const` |
| [Vector3](class_vector3.md) | `get_center() const` |
| [bool](class_bool.md) | `has_point(point: Vector3, tolerance: float = 1e-05) const` |
| [Variant](class_variant.md) | `intersect_3(b: Plane, c: Plane) const` |
| [Variant](class_variant.md) | `intersects_ray(from: Vector3, dir: Vector3) const` |
| [Variant](class_variant.md) | `intersects_segment(from: Vector3, to: Vector3) const` |
| [bool](class_bool.md) | `is_equal_approx(to_plane: Plane) const` |
| [bool](class_bool.md) | `is_finite() const` |
| [bool](class_bool.md) | `is_point_over(point: Vector3) const` |
| [Plane](class_plane.md) | `normalized() const` |
| [Vector3](class_vector3.md) | `project(point: Vector3) const` |

## Enumerations & Constants

- `PLANE_YZ = Plane(1, 0, 0, 0)` — A plane that extends in the Y and Z axes (normal vector points +X).
- `PLANE_XZ = Plane(0, 1, 0, 0)` — A plane that extends in the X and Z axes (normal vector points +Y).
- `PLANE_XY = Plane(0, 0, 1, 0)` — A plane that extends in the X and Y axes (normal vector points +Z).

## Property Descriptions

### `d` (`float`)

The distance from the origin to the plane, expressed in terms of `normal` (according to its direction and magnitude). Actual absolute distance from the origin to the plane can be calculated as `abs(d) / normal.length()` (if `normal` has zero length then this [Plane](class_plane.md) does not represent a valid plane).
			In the scalar equation of the plane `ax + by + cz = d`, this is [code skip-lint]d[/code], while the `(a, b, c)` coordinates are represented by the `normal` property.

### `normal` (`Vector3`)

The normal of the plane, typically a unit vector. Shouldn't be a zero vector as [Plane](class_plane.md) with such `normal` does not represent a valid plane.
			In the scalar equation of the plane `ax + by + cz = d`, this is the vector `(a, b, c)`, where [code skip-lint]d[/code] is the `d` property.

### `x` (`float`)

The X component of the plane's `normal` vector.

### `y` (`float`)

The Y component of the plane's `normal` vector.

### `z` (`float`)

The Z component of the plane's `normal` vector.

## Method Descriptions

### `distance_to(point: Vector3) const`

Returns the shortest distance from the plane to the position `point`. If the point is above the plane, the distance will be positive. If below, the distance will be negative.

### `get_center() const`

Returns the center of the plane.

### `has_point(point: Vector3, tolerance: float = 1e-05) const`

Returns `true` if `point` is inside the plane. Comparison uses a custom minimum `tolerance` threshold.

### `intersect_3(b: Plane, c: Plane) const`

Returns the intersection point of the three planes `b`, `c` and this plane. If no intersection is found, `null` is returned.

### `intersects_ray(from: Vector3, dir: Vector3) const`

Returns the intersection point of a ray consisting of the position `from` and the direction normal `dir` with this plane. If no intersection is found, `null` is returned.

### `intersects_segment(from: Vector3, to: Vector3) const`

Returns the intersection point of a segment from position `from` to position `to` with this plane. If no intersection is found, `null` is returned.

### `is_equal_approx(to_plane: Plane) const`

Returns `true` if this plane and `to_plane` are approximately equal, by running `@GlobalScope.is_equal_approx` on each component.

### `is_finite() const`

Returns `true` if this plane is finite, by calling `@GlobalScope.is_finite` on each component.

### `is_point_over(point: Vector3) const`

Returns `true` if `point` is located above the plane.

### `normalized() const`

Returns a copy of the plane, with normalized `normal` (so it's a unit vector). Returns `Plane(0, 0, 0, 0)` if `normal` can't be normalized (it has zero length).

### `project(point: Vector3) const`

Returns the orthogonal projection of `point` into a point in the plane.

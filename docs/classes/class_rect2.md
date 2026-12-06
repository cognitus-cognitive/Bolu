# Rect2

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**A 2D axis-aligned bounding box using floating-point coordinates.**

## Description

The [Rect2](class_rect2.md) built-in [Variant](class_variant.md) type represents an axis-aligned rectangle in a 2D space. It is defined by its `position` and `size`, which are [Vector2](class_vector2.md). It is frequently used for fast overlap tests (see `intersects`). Although [Rect2](class_rect2.md) itself is axis-aligned, it can be combined with [Transform2D](class_transform2d.md) to represent a rotated or skewed rectangle.
		For integer coordinates, use [Rect2i](class_rect2i.md). The 3D equivalent to [Rect2](class_rect2.md) is [AABB](class_aabb.md).
		**Note:** Negative values for `size` are not supported. With negative size, most [Rect2](class_rect2.md) methods do not work correctly. Use `abs` to get an equivalent [Rect2](class_rect2.md) with a non-negative size.
		**Note:** In a boolean context, a [Rect2](class_rect2.md) evaluates to `false` if both `position` and `size` are zero (equal to `Vector2.ZERO`). Otherwise, it always evaluates to `true`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector2](class_vector2.md) | `end` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `position` | `Vector2(0, 0)` |
| [Vector2](class_vector2.md) | `size` | `Vector2(0, 0)` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Rect2](class_rect2.md) | `abs() const` |
| [bool](class_bool.md) | `encloses(b: Rect2) const` |
| [Rect2](class_rect2.md) | `expand(to: Vector2) const` |
| [float](class_float.md) | `get_area() const` |
| [Vector2](class_vector2.md) | `get_center() const` |
| [Vector2](class_vector2.md) | `get_support(direction: Vector2) const` |
| [Rect2](class_rect2.md) | `grow(amount: float) const` |
| [Rect2](class_rect2.md) | `grow_individual(left: float, top: float, right: float, bottom: float) const` |
| [Rect2](class_rect2.md) | `grow_side(side: int, amount: float) const` |
| [bool](class_bool.md) | `has_area() const` |
| [bool](class_bool.md) | `has_point(point: Vector2) const` |
| [Rect2](class_rect2.md) | `intersection(b: Rect2) const` |
| [bool](class_bool.md) | `intersects(b: Rect2, include_borders: bool = false) const` |
| [bool](class_bool.md) | `is_equal_approx(rect: Rect2) const` |
| [bool](class_bool.md) | `is_finite() const` |
| [Rect2](class_rect2.md) | `merge(b: Rect2) const` |

## Property Descriptions

### `end` (`Vector2`)

The ending point. This is usually the bottom-right corner of the rectangle, and is equivalent to `position + size`. Setting this point affects the `size`.

### `position` (`Vector2`)

The origin point. This is usually the top-left corner of the rectangle.

### `size` (`Vector2`)

The rectangle's width and height, starting from `position`. Setting this value also affects the `end` point.
			**Note:** It's recommended setting the width and height to non-negative values, as most methods in Bolu assume that the `position` is the top-left corner, and the `end` is the bottom-right corner. To get an equivalent rectangle with non-negative size, use `abs`.

## Method Descriptions

### `abs() const`

Returns a [Rect2](class_rect2.md) equivalent to this rectangle, with its width and height modified to be non-negative values, and with its `position` being the top-left corner of the rectangle.
				

```gdscript
var rect = Rect2(25, 25, -100, -50)
				var absolute = rect.abs() # absolute is Rect2(-75, -25, 100, 50)
```

				
```csharp
var rect = new Rect2(25, 25, -100, -50);
				var absolute = rect.Abs(); // absolute is Rect2(-75, -25, 100, 50)
```

				**Note:** It's recommended to use this method when `size` is negative, as most other methods in Bolu assume that the `position` is the top-left corner, and the `end` is the bottom-right corner.

### `encloses(b: Rect2) const`

Returns `true` if this rectangle *completely* encloses the `b` rectangle.

### `expand(to: Vector2) const`

Returns a copy of this rectangle expanded to align the edges with the given `to` point, if necessary.
				

```gdscript
var rect = Rect2(0, 0, 5, 2)

				rect = rect.expand(Vector2(10, 0)) # rect is Rect2(0, 0, 10, 2)
				rect = rect.expand(Vector2(-5, 5)) # rect is Rect2(-5, 0, 15, 5)
```

				
```csharp
var rect = new Rect2(0, 0, 5, 2);

				rect = rect.Expand(new Vector2(10, 0)); // rect is Rect2(0, 0, 10, 2)
				rect = rect.Expand(new Vector2(-5, 5)); // rect is Rect2(-5, 0, 15, 5)
```

### `get_area() const`

Returns the rectangle's area. This is equivalent to `size.x * size.y`. See also `has_area`.

### `get_center() const`

Returns the center point of the rectangle. This is the same as `position + (size / 2.0)`.

### `get_support(direction: Vector2) const`

Returns the vertex's position of this rect that's the farthest in the given direction. This point is commonly known as the support point in collision detection algorithms.

### `grow(amount: float) const`

Returns a copy of this rectangle extended on all sides by the given `amount`. A negative `amount` shrinks the rectangle instead. See also `grow_individual` and `grow_side`.
				

```gdscript
var a = Rect2(4, 4, 8, 8).grow(4) # a is Rect2(0, 0, 16, 16)
				var b = Rect2(0, 0, 8, 4).grow(2) # b is Rect2(-2, -2, 12, 8)
```

				
```csharp
var a = new Rect2(4, 4, 8, 8).Grow(4); // a is Rect2(0, 0, 16, 16)
				var b = new Rect2(0, 0, 8, 4).Grow(2); // b is Rect2(-2, -2, 12, 8)
```

### `grow_individual(left: float, top: float, right: float, bottom: float) const`

Returns a copy of this rectangle with its `left`, `top`, `right`, and `bottom` sides extended by the given amounts. Negative values shrink the sides, instead. See also `grow` and `grow_side`.

### `grow_side(side: int, amount: float) const`

Returns a copy of this rectangle with its `side` extended by the given `amount` (see `Side` constants). A negative `amount` shrinks the rectangle, instead. See also `grow` and `grow_individual`.

### `has_area() const`

Returns `true` if this rectangle has positive width and height. See also `get_area`.

### `has_point(point: Vector2) const`

Returns `true` if the rectangle contains the given `point`. By convention, points on the right and bottom edges are **not** included.
				**Note:** This method is not reliable for [Rect2](class_rect2.md) with a *negative* `size`. Use `abs` first to get a valid rectangle.

### `intersection(b: Rect2) const`

Returns the intersection between this rectangle and `b`. If the rectangles do not intersect, returns an empty [Rect2](class_rect2.md).
				

```gdscript
var rect1 = Rect2(0, 0, 5, 10)
				var rect2 = Rect2(2, 0, 8, 4)

				var a = rect1.intersection(rect2) # a is Rect2(2, 0, 3, 4)
```

				
```csharp
var rect1 = new Rect2(0, 0, 5, 10);
				var rect2 = new Rect2(2, 0, 8, 4);

				var a = rect1.Intersection(rect2); // a is Rect2(2, 0, 3, 4)
```

				**Note:** If you only need to know whether two rectangles are overlapping, use `intersects`, instead.

### `intersects(b: Rect2, include_borders: bool = false) const`

Returns `true` if this rectangle overlaps with the `b` rectangle. The edges of both rectangles are excluded, unless `include_borders` is `true`.

### `is_equal_approx(rect: Rect2) const`

Returns `true` if this rectangle and `rect` are approximately equal, by calling `Vector2.is_equal_approx` on the `position` and the `size`.

### `is_finite() const`

Returns `true` if this rectangle's values are finite, by calling `Vector2.is_finite` on the `position` and the `size`.

### `merge(b: Rect2) const`

Returns a [Rect2](class_rect2.md) that encloses both this rectangle and `b` around the edges. See also `encloses`.

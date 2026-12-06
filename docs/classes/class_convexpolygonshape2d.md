# ConvexPolygonShape2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Shape2D](class_shape2d.md)

**A 2D convex polygon shape used for physics collision.**

## Description

A 2D convex polygon shape, intended for use in physics. Used internally in [CollisionPolygon2D](class_collisionpolygon2d.md) when it's in `CollisionPolygon2D.BUILD_SOLIDS` mode.
		[ConvexPolygonShape2D](class_convexpolygonshape2d.md) is *solid*, which means it detects collisions from objects that are fully inside it, unlike [ConcavePolygonShape2D](class_concavepolygonshape2d.md) which is hollow. This makes it more suitable for both detection and physics.
		**Convex decomposition:** A concave polygon can be split up into several convex polygons. This allows dynamic physics bodies to have complex concave collisions (at a performance cost) and can be achieved by using several [ConvexPolygonShape2D](class_convexpolygonshape2d.md) nodes or by using the [CollisionPolygon2D](class_collisionpolygon2d.md) node in `CollisionPolygon2D.BUILD_SOLIDS` mode. To generate a collision polygon from a sprite, select the [Sprite2D](class_sprite2d.md) node, go to the **Sprite2D** menu that appears above the viewport, and choose **Create Polygon2D Sibling**.
		**Performance:** [ConvexPolygonShape2D](class_convexpolygonshape2d.md) is faster to check collisions against compared to [ConcavePolygonShape2D](class_concavepolygonshape2d.md), but it is slower than primitive collision shapes such as [CircleShape2D](class_circleshape2d.md) and [RectangleShape2D](class_rectangleshape2d.md). Its use should generally be limited to medium-sized objects that cannot have their collision accurately represented by primitive shapes.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [PackedVector2Array](class_packedvector2array.md) | `points` | `PackedVector2Array()` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `set_point_cloud(point_cloud: PackedVector2Array)` |

## Property Descriptions

### `points` (`PackedVector2Array`)

The polygon's list of vertices that form a convex hull. Can be in either clockwise or counterclockwise order.
			**Warning:** Only set this property to a list of points that actually form a convex hull. Use `set_point_cloud` to generate the convex hull of an arbitrary set of points.

## Method Descriptions

### `set_point_cloud(point_cloud: PackedVector2Array)`

Based on the set of points provided, this assigns the `points` property using the convex hull algorithm, removing all unneeded points. See `Geometry2D.convex_hull` for details.

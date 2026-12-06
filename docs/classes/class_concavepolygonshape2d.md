# ConcavePolygonShape2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Shape2D](class_shape2d.md)

**A 2D polyline shape used for physics collision.**

## Description

A 2D polyline shape, intended for use in physics. Used internally in [CollisionPolygon2D](class_collisionpolygon2d.md) when it's in `CollisionPolygon2D.BUILD_SEGMENTS` mode.
		Being just a collection of interconnected line segments, [ConcavePolygonShape2D](class_concavepolygonshape2d.md) is the most freely configurable single 2D shape. It can be used to form polygons of any nature, or even shapes that don't enclose an area. However, [ConcavePolygonShape2D](class_concavepolygonshape2d.md) is *hollow* even if the interconnected line segments do enclose an area, which often makes it unsuitable for physics or detection.
		**Note:** When used for collision, [ConcavePolygonShape2D](class_concavepolygonshape2d.md) is intended to work with static [CollisionShape2D](class_collisionshape2d.md) nodes like [StaticBody2D](class_staticbody2d.md) and will likely not behave well for [CharacterBody2D](class_characterbody2d.md)s or [RigidBody2D](class_rigidbody2d.md)s in a mode other than Static.
		**Warning:** Physics bodies that are small have a chance to clip through this shape when moving fast. This happens because on one frame, the physics body may be on the "outside" of the shape, and on the next frame it may be "inside" it. [ConcavePolygonShape2D](class_concavepolygonshape2d.md) is hollow, so it won't detect a collision.
		**Performance:** Due to its complexity, [ConcavePolygonShape2D](class_concavepolygonshape2d.md) is the slowest 2D collision shape to check collisions against. Its use should generally be limited to level geometry. If the polyline is closed, [CollisionPolygon2D](class_collisionpolygon2d.md)'s `CollisionPolygon2D.BUILD_SOLIDS` mode can be used, which decomposes the polygon into convex ones; see [ConvexPolygonShape2D](class_convexpolygonshape2d.md)'s documentation for instructions.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [PackedVector2Array](class_packedvector2array.md) | `segments` | `PackedVector2Array()` |

## Property Descriptions

### `segments` (`PackedVector2Array`)

The array of points that make up the [ConcavePolygonShape2D](class_concavepolygonshape2d.md)'s line segments. The array (of length divisible by two) is naturally divided into pairs (one pair for each segment); each pair consists of the starting point of a segment and the endpoint of a segment.

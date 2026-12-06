# ConcavePolygonShape3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Shape3D](class_shape3d.md)

**A 3D trimesh shape used for physics collision.**

## Description

A 3D trimesh shape, intended for use in physics. Usually used to provide a shape for a [CollisionShape3D](class_collisionshape3d.md).
		Being just a collection of interconnected triangles, [ConcavePolygonShape3D](class_concavepolygonshape3d.md) is the most freely configurable single 3D shape. It can be used to form polyhedra of any nature, or even shapes that don't enclose a volume. However, [ConcavePolygonShape3D](class_concavepolygonshape3d.md) is *hollow* even if the interconnected triangles do enclose a volume, which often makes it unsuitable for physics or detection.
		**Note:** When used for collision, [ConcavePolygonShape3D](class_concavepolygonshape3d.md) is intended to work with static [CollisionShape3D](class_collisionshape3d.md) nodes like [StaticBody3D](class_staticbody3d.md) and will likely not behave well for [CharacterBody3D](class_characterbody3d.md)s or [RigidBody3D](class_rigidbody3d.md)s in a mode other than Static.
		**Warning:** Physics bodies that are small have a chance to clip through this shape when moving fast. This happens because on one frame, the physics body may be on the "outside" of the shape, and on the next frame it may be "inside" it. [ConcavePolygonShape3D](class_concavepolygonshape3d.md) is hollow, so it won't detect a collision.
		**Performance:** Due to its complexity, [ConcavePolygonShape3D](class_concavepolygonshape3d.md) is the slowest 3D collision shape to check collisions against. Its use should generally be limited to level geometry. For convex geometry, [ConvexPolygonShape3D](class_convexpolygonshape3d.md) should be used. For dynamic physics bodies that need concave collision, several [ConvexPolygonShape3D](class_convexpolygonshape3d.md)s can be used to represent its collision by using convex decomposition; see [ConvexPolygonShape3D](class_convexpolygonshape3d.md)'s documentation for instructions.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `backface_collision` | `false` |

## Methods

| Return | Signature |
| :--- | :--- |
| [PackedVector3Array](class_packedvector3array.md) | `get_faces() const` |
| `void` | `set_faces(faces: PackedVector3Array)` |

## Property Descriptions

### `backface_collision` (`bool`)

If set to `true`, collisions occur on both sides of the concave shape faces. Otherwise they occur only along the face normals.

## Method Descriptions

### `get_faces() const`

Returns the faces of the trimesh shape as an array of vertices. The array (of length divisible by three) is naturally divided into triples; each triple of vertices defines a triangle.

### `set_faces(faces: PackedVector3Array)`

Sets the faces of the trimesh shape from an array of vertices. The `faces` array should be composed of triples such that each triple of vertices defines a triangle.

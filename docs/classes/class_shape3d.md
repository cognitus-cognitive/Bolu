# Shape3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Abstract base class for 3D shapes used for physics collision.**

## Description

Abstract base class for all 3D shapes, intended for use in physics.
		**Performance:** Primitive shapes, especially [SphereShape3D](class_sphereshape3d.md), are fast to check collisions against. [ConvexPolygonShape3D](class_convexpolygonshape3d.md) and [HeightMapShape3D](class_heightmapshape3d.md) are slower, and [ConcavePolygonShape3D](class_concavepolygonshape3d.md) is the slowest.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `custom_solver_bias` | `0.0` |
| [float](class_float.md) | `margin` | `0.04` |

## Methods

| Return | Signature |
| :--- | :--- |
| [ArrayMesh](class_arraymesh.md) | `get_debug_mesh()` |

## Property Descriptions

### `custom_solver_bias` (`float`)

The shape's custom solver bias. Defines how much bodies react to enforce contact separation when this shape is involved.
			When set to `0`, the default value from `ProjectSettings.physics/3d/solver/default_contact_bias` is used.
			**Note:** `custom_solver_bias` is only effective when using GodotPhysics3D. It has no effect when using Jolt Physics.

### `margin` (`float`)

The collision margin for the shape. This is not used in Bolu Physics.
			Collision margins allow collision detection to be more efficient by adding an extra shell around shapes. Collision algorithms are more expensive when objects overlap by more than their margin, so a higher value for margins is better for performance, at the cost of accuracy around edges as it makes them less sharp.

## Method Descriptions

### `get_debug_mesh()`

Returns the [ArrayMesh](class_arraymesh.md) used to draw the debug collision for this [Shape3D](class_shape3d.md).

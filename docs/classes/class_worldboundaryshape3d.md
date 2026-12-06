# WorldBoundaryShape3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Shape3D](class_shape3d.md)

**A 3D world boundary (half-space) shape used for physics collision.**

## Description

A 3D world boundary shape, intended for use in physics. [WorldBoundaryShape3D](class_worldboundaryshape3d.md) works like an infinite plane that forces all physics bodies to stay above it. The `plane`'s normal determines which direction is considered as "above" and in the editor, the line over the plane represents this direction. It can for example be used for endless flat floors.
		**Note:** When the physics engine is set to **Jolt Physics** in the project settings (`ProjectSettings.physics/3d/physics_engine`), [WorldBoundaryShape3D](class_worldboundaryshape3d.md) has a finite size (centered at the shape's origin). It can be adjusted by changing `ProjectSettings.physics/jolt_physics_3d/limits/world_boundary_shape_size`.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Plane](class_plane.md) | `plane` | `Plane(0, 1, 0, 0)` |

## Property Descriptions

### `plane` (`Plane`)

The [Plane](class_plane.md) used by the [WorldBoundaryShape3D](class_worldboundaryshape3d.md) for collision.

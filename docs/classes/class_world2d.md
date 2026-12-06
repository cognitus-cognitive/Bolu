# World2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A resource that holds all components of a 2D world, such as a canvas and a physics space.**

## Description

Class that has everything pertaining to a 2D world: A physics space, a canvas, and a sound space. 2D nodes register their resources into the current 2D world.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [RID](class_rid.md) | `canvas` | `—` |
| [PhysicsDirectSpaceState2D](class_physicsdirectspacestate2d.md) | `direct_space_state` | `—` |
| [RID](class_rid.md) | `navigation_map` | `—` |
| [RID](class_rid.md) | `space` | `—` |

## Property Descriptions

### `canvas` (`RID`)

The [RID](class_rid.md) of this world's canvas resource. Used by the [RenderingServer](class_renderingserver.md) for 2D drawing.

### `direct_space_state` (`PhysicsDirectSpaceState2D`)

Direct access to the world's physics 2D space state. Used for querying current and potential collisions. When using multi-threaded physics, access is limited to `Node._physics_process` in the main thread.

### `navigation_map` (`RID`)

The [RID](class_rid.md) of this world's navigation map. Used by the [NavigationServer2D](class_navigationserver2d.md).

### `space` (`RID`)

The [RID](class_rid.md) of this world's physics space resource. Used by the [PhysicsServer2D](class_physicsserver2d.md) for 2D physics, treating it as both a space and an area.

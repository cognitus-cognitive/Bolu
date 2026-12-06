# World3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**A resource that holds all components of a 3D world, such as a visual scenario and a physics space.**

## Description

Class that has everything pertaining to a world: A physics space, a visual scenario, and a sound space. 3D nodes register their resources into the current 3D world.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [CameraAttributes](class_cameraattributes.md) | `camera_attributes` | `—` |
| [PhysicsDirectSpaceState3D](class_physicsdirectspacestate3d.md) | `direct_space_state` | `—` |
| [Environment](class_environment.md) | `environment` | `—` |
| [Environment](class_environment.md) | `fallback_environment` | `—` |
| [RID](class_rid.md) | `navigation_map` | `—` |
| [RID](class_rid.md) | `scenario` | `—` |
| [RID](class_rid.md) | `space` | `—` |

## Property Descriptions

### `camera_attributes` (`CameraAttributes`)

The default [CameraAttributes](class_cameraattributes.md) resource to use if none set on the [Camera3D](class_camera3d.md).

### `direct_space_state` (`PhysicsDirectSpaceState3D`)

Direct access to the world's physics 3D space state. Used for querying current and potential collisions. When using multi-threaded physics, access is limited to `Node._physics_process` in the main thread.

### `environment` (`Environment`)

The World3D's [Environment](class_environment.md).

### `fallback_environment` (`Environment`)

The World3D's fallback environment will be used if `environment` fails or is missing.

### `navigation_map` (`RID`)

The [RID](class_rid.md) of this world's navigation map. Used by the [NavigationServer3D](class_navigationserver3d.md).

### `scenario` (`RID`)

The World3D's visual scenario.

### `space` (`RID`)

The World3D's physics space.

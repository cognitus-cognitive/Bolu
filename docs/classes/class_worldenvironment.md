# WorldEnvironment

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node](class_node.md)

**Default environment properties for the entire scene (post-processing effects, lighting and background settings).**

## Description

The [WorldEnvironment](class_worldenvironment.md) node is used to configure the default [Environment](class_environment.md) for the scene.
		The parameters defined in the [WorldEnvironment](class_worldenvironment.md) can be overridden by an [Environment](class_environment.md) node set on the current [Camera3D](class_camera3d.md). Additionally, only one [WorldEnvironment](class_worldenvironment.md) may be instantiated in a given scene at a time.
		The [WorldEnvironment](class_worldenvironment.md) allows the user to specify default lighting parameters (e.g. ambient lighting), various post-processing effects (e.g. SSAO, DOF, Tonemapping), and how to draw the background (e.g. solid color, skybox). Usually, these are added in order to improve the realism/color balance of the scene.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [CameraAttributes](class_cameraattributes.md) | `camera_attributes` | `—` |
| [Compositor](class_compositor.md) | `compositor` | `—` |
| [Environment](class_environment.md) | `environment` | `—` |

## Property Descriptions

### `camera_attributes` (`CameraAttributes`)

The default [CameraAttributes](class_cameraattributes.md) resource to use if none set on the [Camera3D](class_camera3d.md).

### `compositor` (`Compositor`)

The default [Compositor](class_compositor.md) resource to use if none set on the [Camera3D](class_camera3d.md).

### `environment` (`Environment`)

The [Environment](class_environment.md) resource used by this [WorldEnvironment](class_worldenvironment.md), defining the default properties.

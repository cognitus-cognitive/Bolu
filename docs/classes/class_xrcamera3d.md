# XRCamera3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Camera3D](class_camera3d.md)

**A camera node which automatically positions itself based on XR tracking data.**

## Description

A camera node which automatically positions itself based on XR tracking data.
		In contrast to [XRController3D](class_xrcontroller3d.md), the render thread has access to more up-to-date tracking data, and the location of the [XRCamera3D](class_xrcamera3d.md) node can lag a few milliseconds behind what is used for rendering.
		**Note:** If `Viewport.use_xr` is `true`, most of the camera properties are overridden by the active [XRInterface](class_xrinterface.md). The only properties that can be trusted are the near and far planes.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `physics_interpolation_mode` | `2` |

## Property Descriptions

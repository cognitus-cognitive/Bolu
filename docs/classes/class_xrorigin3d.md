# XROrigin3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**The origin point in AR/VR.**

## Description

This is a special node within the AR/VR system that maps the physical location of the center of our tracking space to the virtual location within our game world.
		Multiple origin points can be added to the scene tree, but only one can used at a time. All the [XRCamera3D](class_xrcamera3d.md), [XRController3D](class_xrcontroller3d.md), and [XRAnchor3D](class_xranchor3d.md) nodes should be direct children of this node for spatial tracking to work correctly.
		It is the position of this node that you update when your character needs to move through your game world while we're not moving in the real world. Movement in the real world is always in relation to this origin point.
		For example, if your character is driving a car, the [XROrigin3D](class_xrorigin3d.md) node should be a child node of this car. Or, if you're implementing a teleport system to move your character, you should change the position of this node.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `current` | `false` |
| [float](class_float.md) | `world_scale` | `1.0` |

## Property Descriptions

### `current` (`bool`)

If `true`, this origin node is currently being used by the [XRServer](class_xrserver.md). Only one origin point can be used at a time.

### `world_scale` (`float`)

The scale of the game world compared to the real world. This is the same as `XRServer.world_scale`. By default, most AR/VR platforms assume that 1 game unit corresponds to 1 real world meter.

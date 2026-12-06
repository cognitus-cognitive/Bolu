# XRFaceModifier3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**A node for driving standard face meshes from [XRFaceTracker](class_xrfacetracker.md) weights.**

## Description

This node applies weights from an [XRFaceTracker](class_xrfacetracker.md) to a mesh with supporting face blend shapes.
		The [Unified Expressions](https://docs.vrcft.io/docs/tutorial-avatars/tutorial-avatars-extras/unified-blendshapes) blend shapes are supported, as well as ARKit and SRanipal blend shapes.
		The node attempts to identify blend shapes based on name matching. Blend shapes should match the names listed in the [Unified Expressions Compatibility](https://docs.vrcft.io/docs/tutorial-avatars/tutorial-avatars-extras/compatibility/overview) chart.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [StringName](class_stringname.md) | `face_tracker` | `&"/user/face_tracker"` |
| [NodePath](class_nodepath.md) | `target` | `NodePath("")` |

## Property Descriptions

### `face_tracker` (`StringName`)

The [XRFaceTracker](class_xrfacetracker.md) path.

### `target` (`NodePath`)

The [NodePath](class_nodepath.md) of the face [MeshInstance3D](class_meshinstance3d.md).

# FBXState

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [GLTFState](class_gltfstate.md)

## Description

The FBXState handles the state data imported from FBX files.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `allow_geometry_helper_nodes` | `false` |

## Property Descriptions

### `allow_geometry_helper_nodes` (`bool`)

If `true`, the import process used auxiliary nodes called geometry helper nodes. These nodes help preserve the pivots and transformations of the original 3D model during import.

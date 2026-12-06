# Node3DGizmo

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Abstract class to expose editor gizmos for [Node3D](class_node3d.md).**

## Description

This abstract class helps connect the [Node3D](class_node3d.md) scene with the editor-specific [EditorNode3DGizmo](class_editornode3dgizmo.md) class.
		[Node3DGizmo](class_node3dgizmo.md) by itself has no exposed API, refer to `Node3D.add_gizmo` and pass it an [EditorNode3DGizmo](class_editornode3dgizmo.md) instance.

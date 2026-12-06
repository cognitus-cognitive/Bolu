# PlaceholderMesh

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Mesh](class_mesh.md)

**Placeholder class for a mesh.**

## Description

This class is used when loading a project that uses a [Mesh](class_mesh.md) subclass in 2 conditions:
		- When running the project exported in dedicated server mode, only the texture's dimensions are kept (as they may be relied upon for gameplay purposes or positioning of other elements). This allows reducing the exported PCK's size significantly.
		- When this subclass is missing due to using a different engine version or build (e.g. modules disabled).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [AABB](class_aabb.md) | `aabb` | `AABB(0, 0, 0, 0, 0, 0)` |

## Property Descriptions

### `aabb` (`AABB`)

The smallest [AABB](class_aabb.md) enclosing this mesh in local space.

# GridContainer

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Container](class_container.md)

**A container that arranges its child controls in a grid layout.**

## Description

[GridContainer](class_gridcontainer.md) arranges its child controls in a grid layout. The number of columns is specified by the `columns` property, whereas the number of rows depends on how many are needed for the child controls. The number of rows and columns is preserved for every size of the container.
		**Note:** [GridContainer](class_gridcontainer.md) only works with child nodes inheriting from [Control](class_control.md). It won't rearrange child nodes inheriting from [Node2D](class_node2d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `columns` | `1` |

## Property Descriptions

### `columns` (`int`)

The number of columns in the [GridContainer](class_gridcontainer.md). If modified, [GridContainer](class_gridcontainer.md) reorders its Control-derived children to accommodate the new layout.

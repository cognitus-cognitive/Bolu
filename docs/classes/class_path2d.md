# Path2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**Contains a [Curve2D](class_curve2d.md) path for [PathFollow2D](class_pathfollow2d.md) nodes to follow.**

## Description

Can have [PathFollow2D](class_pathfollow2d.md) child nodes moving along the [Curve2D](class_curve2d.md). See [PathFollow2D](class_pathfollow2d.md) for more information on usage.
		**Note:** The path is considered as relative to the moved nodes (children of [PathFollow2D](class_pathfollow2d.md)). As such, the curve should usually start with a zero vector (`(0, 0)`).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Curve2D](class_curve2d.md) | `curve` | `—` |

## Property Descriptions

### `curve` (`Curve2D`)

A [Curve2D](class_curve2d.md) describing the path.

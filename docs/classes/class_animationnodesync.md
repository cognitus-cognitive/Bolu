# AnimationNodeSync

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AnimationNode](class_animationnode.md)

**Base class for [AnimationNode](class_animationnode.md)s with multiple input ports that must be synchronized.**

## Description

An animation node used to combine, mix, or blend two or more animations together while keeping them synchronized within an [AnimationTree](class_animationtree.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `sync` | `false` |

## Property Descriptions

### `sync` (`bool`)

If `false`, the blended animations' frame are stopped when the blend value is `0`.
			If `true`, forcing the blended animations to advance frame.

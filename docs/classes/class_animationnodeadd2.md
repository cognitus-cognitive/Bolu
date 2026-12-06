# AnimationNodeAdd2

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AnimationNodeSync](class_animationnodesync.md)

**Blends two animations additively inside of an [AnimationNodeBlendTree](class_animationnodeblendtree.md).**

## Description

A resource to add to an [AnimationNodeBlendTree](class_animationnodeblendtree.md). Blends two animations additively based on the amount value.
		If the amount is greater than `1.0`, the animation connected to "in" port is blended with the amplified animation connected to "add" port.
		If the amount is less than `0.0`, the animation connected to "in" port is blended with the inverted animation connected to "add" port.

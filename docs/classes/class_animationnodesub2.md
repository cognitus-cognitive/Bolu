# AnimationNodeSub2

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AnimationNodeSync](class_animationnodesync.md)

**Blends two animations subtractively inside of an [AnimationNodeBlendTree](class_animationnodeblendtree.md).**

## Description

A resource to add to an [AnimationNodeBlendTree](class_animationnodeblendtree.md). Blends two animations subtractively based on the amount value.
		This animation node is usually used for pre-calculation to cancel out any extra poses from the animation for the "add" animation source in [AnimationNodeAdd2](class_animationnodeadd2.md) or [AnimationNodeAdd3](class_animationnodeadd3.md).
		In general, the blend value should be in the `[0.0, 1.0]` range, but values outside of this range can be used for amplified or inverted animations.
		**Note:** This calculation is different from using a negative value in [AnimationNodeAdd2](class_animationnodeadd2.md), since the transformation matrices do not satisfy the commutative law. [AnimationNodeSub2](class_animationnodesub2.md) multiplies the transformation matrix of the inverted animation from the left side, while negative [AnimationNodeAdd2](class_animationnodeadd2.md) multiplies it from the right side.

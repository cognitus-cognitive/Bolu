# JointLimitationCone3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [JointLimitation3D](class_jointlimitation3d.md)

**A cone shape limitation that interacts with [ChainIK3D](class_chainik3d.md).**

## Description

A cone shape limitation that interacts with [ChainIK3D](class_chainik3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `angle` | `1.5707964` |

## Property Descriptions

### `angle` (`float`)

The radius range of the hole made by the cone.
			`0` degrees makes a sphere without hole, `180` degrees makes a hemisphere, and `360` degrees become empty (no limitation).

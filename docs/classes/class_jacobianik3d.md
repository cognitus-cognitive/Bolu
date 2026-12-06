# JacobianIK3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [IterateIK3D](class_iterateik3d.md)

**Jacobian transpose based inverse kinematics solver.**

## Description

[JacobianIK3D](class_jacobianik3d.md) calculates rotations for all joints simultaneously, producing natural and smooth movement. It is particularly suited for biological animations.
		The resulting twist around the forward vector will always be kept from the previous pose.
		**Note:** It converges more slowly than other IK solvers, leading to gentler and less immediate tracking of targets.

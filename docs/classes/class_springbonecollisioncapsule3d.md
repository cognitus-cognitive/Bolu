# SpringBoneCollisionCapsule3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SpringBoneCollision3D](class_springbonecollision3d.md)

**A capsule shape collision that interacts with [SpringBoneSimulator3D](class_springbonesimulator3d.md).**

## Description

A capsule shape collision that interacts with [SpringBoneSimulator3D](class_springbonesimulator3d.md).

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `height` | `0.5` |
| [bool](class_bool.md) | `inside` | `false` |
| [float](class_float.md) | `mid_height` | `—` |
| [float](class_float.md) | `radius` | `0.1` |

## Property Descriptions

### `height` (`float`)

The capsule's full height, including the hemispheres.
			**Note:** The `height` of a capsule must be at least twice its `radius`. Otherwise, the capsule becomes a sphere. If the `height` is less than twice the `radius`, the properties adjust to a valid value.

### `inside` (`bool`)

If `true`, the collision acts to trap the joint within the collision.

### `mid_height` (`float`)

The capsule's height, excluding the hemispheres. This is the height of the central cylindrical part in the middle of the capsule, and is the distance between the centers of the two hemispheres. This is a wrapper for `height`.

### `radius` (`float`)

The capsule's radius.
			**Note:** The `radius` of a capsule cannot be greater than half of its `height`. Otherwise, the capsule becomes a sphere. If the `radius` is greater than half of the `height`, the properties adjust to a valid value.

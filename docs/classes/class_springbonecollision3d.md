# SpringBoneCollision3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**A base class of the collision that interacts with [SpringBoneSimulator3D](class_springbonesimulator3d.md).**

## Description

A collision can be a child of [SpringBoneSimulator3D](class_springbonesimulator3d.md). If it is not a child of [SpringBoneSimulator3D](class_springbonesimulator3d.md), it has no effect.
		The colliding and sliding are done in the [SpringBoneSimulator3D](class_springbonesimulator3d.md)'s modification process in order of its collision list which is set by `SpringBoneSimulator3D.set_collision_path`. If `SpringBoneSimulator3D.are_all_child_collisions_enabled` is `true`, the order matches [SceneTree](class_scenetree.md).
		If `bone` is set, it synchronizes with the bone pose of the ancestor [Skeleton3D](class_skeleton3d.md), which is done in before the [SpringBoneSimulator3D](class_springbonesimulator3d.md)'s modification process as the pre-process.
		**Warning:** A scaled [SpringBoneCollision3D](class_springbonecollision3d.md) will likely not behave as expected. Make sure that the parent [Skeleton3D](class_skeleton3d.md) and its bones are not scaled.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [int](class_int.md) | `bone` | `-1` |
| [String](class_string.md) | `bone_name` | `""` |
| [Vector3](class_vector3.md) | `position_offset` | `—` |
| [Quaternion](class_quaternion.md) | `rotation_offset` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Skeleton3D](class_skeleton3d.md) | `get_skeleton() const` |

## Property Descriptions

### `bone` (`int`)

The index of the attached bone.

### `bone_name` (`String`)

The name of the attached bone.

### `position_offset` (`Vector3`)

The offset of the position from [Skeleton3D](class_skeleton3d.md)'s `bone` pose position.

### `rotation_offset` (`Quaternion`)

The offset of the rotation from [Skeleton3D](class_skeleton3d.md)'s `bone` pose rotation.

## Method Descriptions

### `get_skeleton() const`

Get parent [Skeleton3D](class_skeleton3d.md) node of the parent [SpringBoneSimulator3D](class_springbonesimulator3d.md) if found.

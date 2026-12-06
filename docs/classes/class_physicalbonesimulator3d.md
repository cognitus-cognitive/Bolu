# PhysicalBoneSimulator3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [SkeletonModifier3D](class_skeletonmodifier3d.md)

**Node that can be the parent of [PhysicalBone3D](class_physicalbone3d.md) and can apply the simulation results to [Skeleton3D](class_skeleton3d.md).**

## Description

Node that can be the parent of [PhysicalBone3D](class_physicalbone3d.md) and can apply the simulation results to [Skeleton3D](class_skeleton3d.md).

## Methods

| Return | Signature |
| :--- | :--- |
| [bool](class_bool.md) | `is_simulating_physics() const` |
| `void` | `physical_bones_add_collision_exception(exception: RID)` |
| `void` | `physical_bones_remove_collision_exception(exception: RID)` |
| `void` | `physical_bones_start_simulation(bones: StringName[] = [])` |
| `void` | `physical_bones_stop_simulation()` |

## Method Descriptions

### `is_simulating_physics() const`

Returns a boolean that indicates whether the [PhysicalBoneSimulator3D](class_physicalbonesimulator3d.md) is running and simulating.

### `physical_bones_add_collision_exception(exception: RID)`

Adds a collision exception to the physical bone.
				Works just like the [RigidBody3D](class_rigidbody3d.md) node.

### `physical_bones_remove_collision_exception(exception: RID)`

Removes a collision exception to the physical bone.
				Works just like the [RigidBody3D](class_rigidbody3d.md) node.

### `physical_bones_start_simulation(bones: StringName[] = [])`

Tells the [PhysicalBone3D](class_physicalbone3d.md) nodes in the Skeleton to start simulating and reacting to the physics world.
				Optionally, a list of bone names can be passed-in, allowing only the passed-in bones to be simulated.

### `physical_bones_stop_simulation()`

Tells the [PhysicalBone3D](class_physicalbone3d.md) nodes in the Skeleton to stop simulating.

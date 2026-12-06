# GLTFPhysicsShape

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Represents a glTF physics shape.**

## Description

Represents a physics shape as defined by the `OMI_physics_shape` or `OMI_collider` glTF extensions. This class is an intermediary between the glTF data and Bolu's nodes, and it's abstracted in a way that allows adding support for different glTF physics extensions in the future.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `height` | `2.0` |
| [ImporterMesh](class_importermesh.md) | `importer_mesh` | `—` |
| [bool](class_bool.md) | `is_trigger` | `false` |
| [int](class_int.md) | `mesh_index` | `-1` |
| [float](class_float.md) | `radius` | `0.5` |
| [String](class_string.md) | `shape_type` | `""` |
| [Vector3](class_vector3.md) | `size` | `Vector3(1, 1, 1)` |

## Methods

| Return | Signature |
| :--- | :--- |
| [GLTFPhysicsShape](class_gltfphysicsshape.md) | `from_dictionary(dictionary: Dictionary) static` |
| [GLTFPhysicsShape](class_gltfphysicsshape.md) | `from_node(shape_node: CollisionShape3D) static` |
| [GLTFPhysicsShape](class_gltfphysicsshape.md) | `from_resource(shape_resource: Shape3D) static` |
| [Dictionary](class_dictionary.md) | `to_dictionary() const` |
| [CollisionShape3D](class_collisionshape3d.md) | `to_node(cache_shapes: bool = false)` |
| [Shape3D](class_shape3d.md) | `to_resource(cache_shapes: bool = false)` |

## Property Descriptions

### `height` (`float`)

The height of the shape, in meters. This is only used when the shape type is `"capsule"` or `"cylinder"`. This value should not be negative, and for `"capsule"` it should be at least twice the radius.

### `importer_mesh` (`ImporterMesh`)

The [ImporterMesh](class_importermesh.md) resource of the shape. This is only used when the shape type is `"hull"` (convex hull) or `"trimesh"` (concave trimesh).

### `is_trigger` (`bool`)

If `true`, indicates that this shape is a trigger. For Bolu, this means that the shape should be a child of an [Area3D](class_area3d.md) node.
			This is the only variable not used in the `to_node` method, it's intended to be used alongside when deciding where to add the generated node as a child.

### `mesh_index` (`int`)

The index of the shape's mesh in the glTF file. This is only used when the shape type is `"hull"` (convex hull) or `"trimesh"` (concave trimesh).

### `radius` (`float`)

The radius of the shape, in meters. This is only used when the shape type is `"capsule"`, `"cylinder"`, or `"sphere"`. This value should not be negative.

### `shape_type` (`String`)

The type of shape this shape represents. Valid values are `"box"`, `"capsule"`, `"cylinder"`, `"sphere"`, `"hull"`, and `"trimesh"`.

### `size` (`Vector3`)

The size of the shape, in meters. This is only used when the shape type is `"box"`, and it represents the `"diameter"` of the box. This value should not be negative.

## Method Descriptions

### `from_dictionary(dictionary: Dictionary) static`

Creates a new GLTFPhysicsShape instance by parsing the given [Dictionary](class_dictionary.md).

### `from_node(shape_node: CollisionShape3D) static`

Creates a new GLTFPhysicsShape instance from the given Bolu [CollisionShape3D](class_collisionshape3d.md) node.

### `from_resource(shape_resource: Shape3D) static`

Creates a new GLTFPhysicsShape instance from the given Bolu [Shape3D](class_shape3d.md) resource.

### `to_dictionary() const`

Serializes this GLTFPhysicsShape instance into a [Dictionary](class_dictionary.md) in the format defined by `OMI_physics_shape`.

### `to_node(cache_shapes: bool = false)`

Converts this GLTFPhysicsShape instance into a Bolu [CollisionShape3D](class_collisionshape3d.md) node.

### `to_resource(cache_shapes: bool = false)`

Converts this GLTFPhysicsShape instance into a Bolu [Shape3D](class_shape3d.md) resource.

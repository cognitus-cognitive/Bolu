# GLTFPhysicsBody

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Represents a glTF physics body.**

## Description

Represents a physics body as an intermediary between the `OMI_physics_body` glTF data and Bolu's nodes, and it's abstracted in a way that allows adding support for different glTF physics extensions in the future.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector3](class_vector3.md) | `angular_velocity` | `Vector3(0, 0, 0)` |
| [String](class_string.md) | `body_type` | `"rigid"` |
| [Vector3](class_vector3.md) | `center_of_mass` | `Vector3(0, 0, 0)` |
| [Vector3](class_vector3.md) | `inertia_diagonal` | `Vector3(0, 0, 0)` |
| [Quaternion](class_quaternion.md) | `inertia_orientation` | `Quaternion(0, 0, 0, 1)` |
| [Basis](class_basis.md) | `inertia_tensor` | `Basis(0, 0, 0, 0, 0, 0, 0, 0, 0)` |
| [Vector3](class_vector3.md) | `linear_velocity` | `Vector3(0, 0, 0)` |
| [float](class_float.md) | `mass` | `1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [GLTFPhysicsBody](class_gltfphysicsbody.md) | `from_dictionary(dictionary: Dictionary) static` |
| [GLTFPhysicsBody](class_gltfphysicsbody.md) | `from_node(body_node: CollisionObject3D) static` |
| [Dictionary](class_dictionary.md) | `to_dictionary() const` |
| [CollisionObject3D](class_collisionobject3d.md) | `to_node() const` |

## Property Descriptions

### `angular_velocity` (`Vector3`)

The angular velocity of the physics body, in radians per second. This is only used when the body type is "rigid" or "vehicle".

### `body_type` (`String`)

The type of the body.
			When importing, this controls what type of [CollisionObject3D](class_collisionobject3d.md) node Bolu should generate. Valid values are `"static"`, `"animatable"`, `"character"`, `"rigid"`, `"vehicle"`, and `"trigger"`.
			When exporting, this will be squashed down to one of `"static"`, `"kinematic"`, or `"dynamic"` motion types, or the `"trigger"` property.

### `center_of_mass` (`Vector3`)

The center of mass of the body, in meters. This is in local space relative to the body. By default, the center of the mass is the body's origin.

### `inertia_diagonal` (`Vector3`)

The inertia strength of the physics body, in kilogram meter squared (kg⋅m²). This represents the inertia around the principle axes, the diagonal of the inertia tensor matrix. This is only used when the body type is "rigid" or "vehicle".
			When converted to a Bolu [RigidBody3D](class_rigidbody3d.md) node, if this value is zero, then the inertia will be calculated automatically.

### `inertia_orientation` (`Quaternion`)

The inertia orientation of the physics body. This defines the rotation of the inertia's principle axes relative to the object's local axes. This is only used when the body type is "rigid" or "vehicle" and `inertia_diagonal` is set to a non-zero value.

### `inertia_tensor` (`Basis`)

The inertia tensor of the physics body, in kilogram meter squared (kg⋅m²). This is only used when the body type is "rigid" or "vehicle".
			When converted to a Bolu [RigidBody3D](class_rigidbody3d.md) node, if this value is zero, then the inertia will be calculated automatically.

### `linear_velocity` (`Vector3`)

The linear velocity of the physics body, in meters per second. This is only used when the body type is "rigid" or "vehicle".

### `mass` (`float`)

The mass of the physics body, in kilograms. This is only used when the body type is "rigid" or "vehicle".

## Method Descriptions

### `from_dictionary(dictionary: Dictionary) static`

Creates a new GLTFPhysicsBody instance by parsing the given [Dictionary](class_dictionary.md) in the `OMI_physics_body` glTF extension format.

### `from_node(body_node: CollisionObject3D) static`

Creates a new GLTFPhysicsBody instance from the given Bolu [CollisionObject3D](class_collisionobject3d.md) node.

### `to_dictionary() const`

Serializes this GLTFPhysicsBody instance into a [Dictionary](class_dictionary.md). It will be in the format expected by the `OMI_physics_body` glTF extension.

### `to_node() const`

Converts this GLTFPhysicsBody instance into a Bolu [CollisionObject3D](class_collisionobject3d.md) node.

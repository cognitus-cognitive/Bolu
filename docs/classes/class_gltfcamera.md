# GLTFCamera

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Represents a glTF camera.**

## Description

Represents a camera as defined by the base glTF spec.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [float](class_float.md) | `depth_far` | `4000.0` |
| [float](class_float.md) | `depth_near` | `0.05` |
| [float](class_float.md) | `fov` | `1.3089969` |
| [bool](class_bool.md) | `perspective` | `true` |
| [float](class_float.md) | `size_mag` | `0.5` |

## Methods

| Return | Signature |
| :--- | :--- |
| [GLTFCamera](class_gltfcamera.md) | `from_dictionary(dictionary: Dictionary) static` |
| [GLTFCamera](class_gltfcamera.md) | `from_node(camera_node: Camera3D) static` |
| [Dictionary](class_dictionary.md) | `to_dictionary() const` |
| [Camera3D](class_camera3d.md) | `to_node() const` |

## Property Descriptions

### `depth_far` (`float`)

The distance to the far culling boundary for this camera relative to its local Z axis, in meters. This maps to glTF's `zfar` property.

### `depth_near` (`float`)

The distance to the near culling boundary for this camera relative to its local Z axis, in meters. This maps to glTF's `znear` property.

### `fov` (`float`)

The FOV of the camera. This class and glTF define the camera FOV in radians, while Bolu uses degrees. This maps to glTF's `yfov` property. This value is only used for perspective cameras, when `perspective` is `true`.

### `perspective` (`bool`)

If `true`, the camera is in perspective mode. Otherwise, the camera is in orthographic/orthogonal mode. This maps to glTF's camera `type` property. See `Camera3D.projection` and the glTF spec for more information.

### `size_mag` (`float`)

The size of the camera. This class and glTF define the camera size magnitude as a radius in meters, while Bolu defines it as a diameter in meters. This maps to glTF's `ymag` property. This value is only used for orthographic/orthogonal cameras, when `perspective` is `false`.

## Method Descriptions

### `from_dictionary(dictionary: Dictionary) static`

Creates a new GLTFCamera instance by parsing the given [Dictionary](class_dictionary.md).

### `from_node(camera_node: Camera3D) static`

Create a new GLTFCamera instance from the given Bolu [Camera3D](class_camera3d.md) node.

### `to_dictionary() const`

Serializes this GLTFCamera instance into a [Dictionary](class_dictionary.md).

### `to_node() const`

Converts this GLTFCamera instance into a Bolu [Camera3D](class_camera3d.md) node.

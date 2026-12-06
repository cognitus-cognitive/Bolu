# GLTFLight

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Represents a glTF light.**

## Description

Represents a light as defined by the `KHR_lights_punctual` glTF extension.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Color](class_color.md) | `color` | `Color(1, 1, 1, 1)` |
| [float](class_float.md) | `inner_cone_angle` | `0.0` |
| [float](class_float.md) | `intensity` | `1.0` |
| [String](class_string.md) | `light_type` | `""` |
| [float](class_float.md) | `outer_cone_angle` | `0.7853982` |
| [float](class_float.md) | `range` | `inf` |

## Methods

| Return | Signature |
| :--- | :--- |
| [GLTFLight](class_gltflight.md) | `from_dictionary(dictionary: Dictionary) static` |
| [GLTFLight](class_gltflight.md) | `from_node(light_node: Light3D) static` |
| [Variant](class_variant.md) | `get_additional_data(extension_name: StringName)` |
| `void` | `set_additional_data(extension_name: StringName, additional_data: Variant)` |
| [Dictionary](class_dictionary.md) | `to_dictionary() const` |
| [Light3D](class_light3d.md) | `to_node() const` |

## Property Descriptions

### `color` (`Color`)

The [Color](class_color.md) of the light in linear space. Defaults to white. A black color causes the light to have no effect.
			This value is linear to match glTF, but will be converted to nonlinear sRGB when creating a Bolu [Light3D](class_light3d.md) node upon import, or converted to linear when exporting a Bolu [Light3D](class_light3d.md) to glTF.

### `inner_cone_angle` (`float`)

The inner angle of the cone in a spotlight. Must be less than or equal to the outer cone angle.
			Within this angle, the light is at full brightness. Between the inner and outer cone angles, there is a transition from full brightness to zero brightness. When creating a Bolu [SpotLight3D](class_spotlight3d.md), the ratio between the inner and outer cone angles is used to calculate the attenuation of the light.

### `intensity` (`float`)

The intensity of the light. This is expressed in candelas (lumens per steradian) for point and spot lights, and lux (lumens per m²) for directional lights. When creating a Bolu light, this value is converted to a unitless multiplier.

### `light_type` (`String`)

The type of the light. The values accepted by Bolu are "point", "spot", and "directional", which correspond to Bolu's [OmniLight3D](class_omnilight3d.md), [SpotLight3D](class_spotlight3d.md), and [DirectionalLight3D](class_directionallight3d.md) respectively.

### `outer_cone_angle` (`float`)

The outer angle of the cone in a spotlight. Must be greater than or equal to the inner angle.
			At this angle, the light drops off to zero brightness. Between the inner and outer cone angles, there is a transition from full brightness to zero brightness. If this angle is a half turn, then the spotlight emits in all directions. When creating a Bolu [SpotLight3D](class_spotlight3d.md), the outer cone angle is used as the angle of the spotlight.

### `range` (`float`)

The range of the light, beyond which the light has no effect. glTF lights with no range defined behave like physical lights (which have infinite range). When creating a Bolu light, the range is clamped to `4096.0`.

## Method Descriptions

### `from_dictionary(dictionary: Dictionary) static`

Creates a new GLTFLight instance by parsing the given [Dictionary](class_dictionary.md).

### `from_node(light_node: Light3D) static`

Create a new GLTFLight instance from the given Bolu [Light3D](class_light3d.md) node.

### `to_dictionary() const`

Serializes this GLTFLight instance into a [Dictionary](class_dictionary.md).

### `to_node() const`

Converts this GLTFLight instance into a Bolu [Light3D](class_light3d.md) node.

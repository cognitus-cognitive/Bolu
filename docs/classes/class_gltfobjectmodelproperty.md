# GLTFObjectModelProperty

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [RefCounted](class_refcounted.md)

**Describes how to access a property as defined in the glTF object model.**

## Description

GLTFObjectModelProperty defines a mapping between a property in the glTF object model and a NodePath in the Bolu scene tree. This can be used to animate properties in a glTF file using the `KHR_animation_pointer` extension, or to access them through an engine-agnostic script such as a behavior graph as defined by the `KHR_interactivity` extension.
		The glTF property is identified by JSON pointer(s) stored in `json_pointers`, while the Bolu property it maps to is defined by `node_paths`. In most cases `json_pointers` and `node_paths` will each only have one item, but in some cases a single glTF JSON pointer will map to multiple Bolu properties, or a single Bolu property will be mapped to multiple glTF JSON pointers, or it might be a many-to-many relationship.
		[Expression](class_expression.md) objects can be used to define conversions between the data, such as when glTF defines an angle in radians and Bolu uses degrees. The `object_model_type` property defines the type of data stored in the glTF file as defined by the object model, see `GLTFObjectModelType` for possible values.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Expression](class_expression.md) | `gltf_to_godot_expression` | `—` |
| [Expression](class_expression.md) | `godot_to_gltf_expression` | `—` |
| `PackedStringArray[]` | `json_pointers` | `[]` |
| `NodePath[]` | `node_paths` | `[]` |
| [int](class_int.md) | `object_model_type` | `0` |
| [int](class_int.md) | `variant_type` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `append_node_path(node_path: NodePath)` |
| `void` | `append_path_to_property(node_path: NodePath, prop_name: StringName)` |
| [int](class_int.md) | `get_accessor_type() const` |
| [bool](class_bool.md) | `has_json_pointers() const` |
| [bool](class_bool.md) | `has_node_paths() const` |
| `void` | `set_types(variant_type: int, obj_model_type: int)` |

## Enumerations & Constants

- [GLTFObjectModelType] `GLTF_OBJECT_MODEL_TYPE_UNKNOWN = 0` — Unknown or not set object model type. If the object model type is set to this value, the real type still needs to be determined.
- [GLTFObjectModelType] `GLTF_OBJECT_MODEL_TYPE_BOOL = 1` — Object model type "bool". Represented in the glTF JSON as a boolean, and encoded in a [GLTFAccessor](class_gltfaccessor.md) as "SCALAR". When encoded in an accessor, a value of `0` is `false`, and any other value is `true`.
- [GLTFObjectModelType] `GLTF_OBJECT_MODEL_TYPE_FLOAT = 2` — Object model type "float". Represented in the glTF JSON as a number, and encoded in a [GLTFAccessor](class_gltfaccessor.md) as "SCALAR".
- [GLTFObjectModelType] `GLTF_OBJECT_MODEL_TYPE_FLOAT_ARRAY = 3` — Object model type "float`lb``rb`". Represented in the glTF JSON as an array of numbers, and encoded in a [GLTFAccessor](class_gltfaccessor.md) as "SCALAR".
- [GLTFObjectModelType] `GLTF_OBJECT_MODEL_TYPE_FLOAT2 = 4` — Object model type "float2". Represented in the glTF JSON as an array of two numbers, and encoded in a [GLTFAccessor](class_gltfaccessor.md) as "VEC2".
- [GLTFObjectModelType] `GLTF_OBJECT_MODEL_TYPE_FLOAT3 = 5` — Object model type "float3". Represented in the glTF JSON as an array of three numbers, and encoded in a [GLTFAccessor](class_gltfaccessor.md) as "VEC3".
- [GLTFObjectModelType] `GLTF_OBJECT_MODEL_TYPE_FLOAT4 = 6` — Object model type "float4". Represented in the glTF JSON as an array of four numbers, and encoded in a [GLTFAccessor](class_gltfaccessor.md) as "VEC4".
- [GLTFObjectModelType] `GLTF_OBJECT_MODEL_TYPE_FLOAT2X2 = 7` — Object model type "float2x2". Represented in the glTF JSON as an array of four numbers, and encoded in a [GLTFAccessor](class_gltfaccessor.md) as "MAT2".
- [GLTFObjectModelType] `GLTF_OBJECT_MODEL_TYPE_FLOAT3X3 = 8` — Object model type "float3x3". Represented in the glTF JSON as an array of nine numbers, and encoded in a [GLTFAccessor](class_gltfaccessor.md) as "MAT3".
- [GLTFObjectModelType] `GLTF_OBJECT_MODEL_TYPE_FLOAT4X4 = 9` — Object model type "float4x4". Represented in the glTF JSON as an array of sixteen numbers, and encoded in a [GLTFAccessor](class_gltfaccessor.md) as "MAT4".
- [GLTFObjectModelType] `GLTF_OBJECT_MODEL_TYPE_INT = 10` — Object model type "int". Represented in the glTF JSON as a number, and encoded in a [GLTFAccessor](class_gltfaccessor.md) as "SCALAR". The range of values is limited to signed integers. For `KHR_interactivity`, only 32-bit integers are supported.

## Property Descriptions

### `gltf_to_godot_expression` (`Expression`)

If set, this [Expression](class_expression.md) will be used to convert the property value from the glTF object model to the value expected by the Bolu property. This is useful when the glTF object model uses a different unit system, or when the data needs to be transformed in some way. If `null`, the value will be copied as-is.

### `godot_to_gltf_expression` (`Expression`)

If set, this [Expression](class_expression.md) will be used to convert the property value from the Bolu property to the value expected by the glTF object model. This is useful when the glTF object model uses a different unit system, or when the data needs to be transformed in some way. If `null`, the value will be copied as-is.

### `json_pointers` (`PackedStringArray[]`)

The glTF object model JSON pointers used to identify the property in the glTF object model. In most cases, there will be only one item in this array, but specific cases may require multiple pointers. The items are themselves arrays which represent the JSON pointer split into its components.

### `node_paths` (`NodePath[]`)

An array of [NodePath](class_nodepath.md)s that point to a property, or multiple properties, in the Bolu scene tree. On import, this will either be set by [GLTFDocument](class_gltfdocument.md), or by a [GLTFDocumentExtension](class_gltfdocumentextension.md) class. For simple cases, use `append_path_to_property` to add properties to this array.
			In most cases `node_paths` will only have one item, but in some cases a single glTF JSON pointer will map to multiple Bolu properties. For example, a [GLTFCamera](class_gltfcamera.md) or [GLTFLight](class_gltflight.md) used on multiple glTF nodes will be represented by multiple Bolu nodes.

### `object_model_type` (`int`)

The type of data stored in the glTF file as defined by the object model. This is a superset of the available accessor types, and determines the accessor type.

### `variant_type` (`int`)

The type of data stored in the Bolu property. This is the type of the property that the `node_paths` point to.

## Method Descriptions

### `append_node_path(node_path: NodePath)`

Appends a [NodePath](class_nodepath.md) to `node_paths`. This can be used by [GLTFDocumentExtension](class_gltfdocumentextension.md) classes to define how a glTF object model property maps to a Bolu property, or multiple Bolu properties. Prefer using `append_path_to_property` for simple cases. Be sure to also call `set_types` once (the order does not matter).

### `append_path_to_property(node_path: NodePath, prop_name: StringName)`

High-level wrapper over `append_node_path` that handles the most common cases. It constructs a new [NodePath](class_nodepath.md) using `node_path` as a base and appends `prop_name` to the subpath. Be sure to also call `set_types` once (the order does not matter).

### `get_accessor_type() const`

The GLTF accessor type associated with this property's `object_model_type`. See `GLTFAccessor.accessor_type` for possible values, and see `GLTFObjectModelType` for how the object model type maps to accessor types.

### `has_json_pointers() const`

Returns `true` if `json_pointers` is not empty. This is used during export to determine if a [GLTFObjectModelProperty](class_gltfobjectmodelproperty.md) can handle converting a Bolu property to a glTF object model property.

### `has_node_paths() const`

Returns `true` if `node_paths` is not empty. This is used during import to determine if a [GLTFObjectModelProperty](class_gltfobjectmodelproperty.md) can handle converting a glTF object model property to a Bolu property.

### `set_types(variant_type: int, obj_model_type: int)`

Sets the `variant_type` and `object_model_type` properties. This is a convenience method to set both properties at once, since they are almost always known at the same time. This method should be called once. Calling it again with the same values will have no effect.

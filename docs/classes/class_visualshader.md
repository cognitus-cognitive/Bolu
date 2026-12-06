# VisualShader

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Shader](class_shader.md)

**A custom shader program with a visual editor.**

## Description

This class provides a graph-like visual editor for creating a [Shader](class_shader.md). Although [VisualShader](class_visualshader.md)s do not require coding, they share the same logic with script shaders. They use [VisualShaderNode](class_visualshadernode.md)s that can be connected to each other to control the flow of the shader. The visual shader graph is converted to a script shader behind the scenes.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector2](class_vector2.md) | `graph_offset` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_node(type: int, node: VisualShaderNode, position: Vector2, id: int)` |
| `void` | `add_varying(name: String, mode: int, type: int)` |
| `void` | `attach_node_to_frame(type: int, id: int, frame: int)` |
| [bool](class_bool.md) | `can_connect_nodes(type: int, from_node: int, from_port: int, to_node: int, to_port: int) const` |
| [int](class_int.md) | `connect_nodes(type: int, from_node: int, from_port: int, to_node: int, to_port: int)` |
| `void` | `connect_nodes_forced(type: int, from_node: int, from_port: int, to_node: int, to_port: int)` |
| `void` | `detach_node_from_frame(type: int, id: int)` |
| `void` | `disconnect_nodes(type: int, from_node: int, from_port: int, to_node: int, to_port: int)` |
| [VisualShaderNode](class_visualshadernode.md) | `get_node(type: int, id: int) const` |
| `Dictionary[]` | `get_node_connections(type: int) const` |
| [PackedInt32Array](class_packedint32array.md) | `get_node_list(type: int) const` |
| [Vector2](class_vector2.md) | `get_node_position(type: int, id: int) const` |
| [int](class_int.md) | `get_valid_node_id(type: int) const` |
| [bool](class_bool.md) | `has_varying(name: String) const` |
| [bool](class_bool.md) | `is_node_connection(type: int, from_node: int, from_port: int, to_node: int, to_port: int) const` |
| `void` | `remove_node(type: int, id: int)` |
| `void` | `remove_varying(name: String)` |
| `void` | `replace_node(type: int, id: int, new_class: StringName)` |
| `void` | `set_mode(mode: int)` |
| `void` | `set_node_position(type: int, id: int, position: Vector2)` |

## Enumerations & Constants

- [Type] `TYPE_VERTEX = 0` — A vertex shader, operating on vertices.
- [Type] `TYPE_FRAGMENT = 1` — A fragment shader, operating on fragments (pixels).
- [Type] `TYPE_LIGHT = 2` — A shader for light calculations.
- [Type] `TYPE_START = 3` — A function for the "start" stage of particle shader.
- [Type] `TYPE_PROCESS = 4` — A function for the "process" stage of particle shader.
- [Type] `TYPE_COLLIDE = 5` — A function for the "collide" stage (particle collision handler) of particle shader.
- [Type] `TYPE_START_CUSTOM = 6` — A function for the "start" stage of particle shader, with customized output.
- [Type] `TYPE_PROCESS_CUSTOM = 7` — A function for the "process" stage of particle shader, with customized output.
- [Type] `TYPE_SKY = 8` — A shader for 3D environment's sky.
- [Type] `TYPE_FOG = 9` — A compute shader that runs for each froxel of the volumetric fog map.
- [Type] `TYPE_TEXTURE_BLIT = 10` — A shader used to process blit calls to a DrawableTexture.
- [Type] `TYPE_MAX = 11` — Represents the size of the `Type` enum.
- [VaryingMode] `VARYING_MODE_VERTEX_TO_FRAG_LIGHT = 0` — Varying is passed from `Vertex` function to `Fragment` and `Light` functions.
- [VaryingMode] `VARYING_MODE_FRAG_TO_LIGHT = 1` — Varying is passed from `Fragment` function to `Light` function.
- [VaryingMode] `VARYING_MODE_MAX = 2` — Represents the size of the `VaryingMode` enum.
- [VaryingType] `VARYING_TYPE_FLOAT = 0` — Varying is of type [float](class_float.md).
- [VaryingType] `VARYING_TYPE_INT = 1` — Varying is of type [int](class_int.md).
- [VaryingType] `VARYING_TYPE_UINT = 2` — Varying is of type unsigned [int](class_int.md).
- [VaryingType] `VARYING_TYPE_VECTOR_2D = 3` — Varying is of type [Vector2](class_vector2.md).
- [VaryingType] `VARYING_TYPE_VECTOR_3D = 4` — Varying is of type [Vector3](class_vector3.md).
- [VaryingType] `VARYING_TYPE_VECTOR_4D = 5` — Varying is of type [Vector4](class_vector4.md).
- [VaryingType] `VARYING_TYPE_BOOLEAN = 6` — Varying is of type [bool](class_bool.md).
- [VaryingType] `VARYING_TYPE_TRANSFORM = 7` — Varying is of type [Transform3D](class_transform3d.md).
- [VaryingType] `VARYING_TYPE_MAX = 8` — Represents the size of the `VaryingType` enum.
- `NODE_ID_INVALID = -1` — Indicates an invalid [VisualShader](class_visualshader.md) node.
- `NODE_ID_OUTPUT = 0` — Indicates an output node of [VisualShader](class_visualshader.md).

## Property Descriptions

### `graph_offset` (`Vector2`)

Deprecated.

## Method Descriptions

### `add_node(type: int, node: VisualShaderNode, position: Vector2, id: int)`

Adds the specified `node` to the shader.

### `add_varying(name: String, mode: int, type: int)`

Adds a new varying value node to the shader.

### `attach_node_to_frame(type: int, id: int, frame: int)`

Attaches the given node to the given frame.

### `can_connect_nodes(type: int, from_node: int, from_port: int, to_node: int, to_port: int) const`

Returns `true` if the specified nodes and ports can be connected together.

### `connect_nodes(type: int, from_node: int, from_port: int, to_node: int, to_port: int)`

Connects the specified nodes and ports.

### `connect_nodes_forced(type: int, from_node: int, from_port: int, to_node: int, to_port: int)`

Connects the specified nodes and ports, even if they can't be connected. Such connection is invalid and will not function properly.

### `detach_node_from_frame(type: int, id: int)`

Detaches the given node from the frame it is attached to.

### `disconnect_nodes(type: int, from_node: int, from_port: int, to_node: int, to_port: int)`

Connects the specified nodes and ports.

### `get_node(type: int, id: int) const`

Returns the shader node instance with specified `type` and `id`.

### `get_node_connections(type: int) const`

Returns the list of connected nodes with the specified type.

### `get_node_list(type: int) const`

Returns the list of all nodes in the shader with the specified type.

### `get_node_position(type: int, id: int) const`

Returns the position of the specified node within the shader graph.

### `get_valid_node_id(type: int) const`

Returns next valid node ID that can be added to the shader graph.

### `has_varying(name: String) const`

Returns `true` if the shader has a varying with the given `name`.

### `is_node_connection(type: int, from_node: int, from_port: int, to_node: int, to_port: int) const`

Returns `true` if the specified node and port connection exist.

### `remove_node(type: int, id: int)`

Removes the specified node from the shader.

### `remove_varying(name: String)`

Removes a varying value node with the given `name`. Prints an error if a node with this name is not found.

### `replace_node(type: int, id: int, new_class: StringName)`

Replaces the specified node with a node of new class type.

### `set_mode(mode: int)`

Sets the mode of this shader.

### `set_node_position(type: int, id: int, position: Vector2)`

Sets the position of the specified node.

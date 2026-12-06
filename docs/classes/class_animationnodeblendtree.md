# AnimationNodeBlendTree

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AnimationRootNode](class_animationrootnode.md)

**A sub-tree of many type [AnimationNode](class_animationnode.md)s used for complex animations. Used by [AnimationTree](class_animationtree.md).**

## Description

This animation node may contain a sub-tree of any other type animation nodes, such as [AnimationNodeTransition](class_animationnodetransition.md), [AnimationNodeBlend2](class_animationnodeblend2.md), [AnimationNodeBlend3](class_animationnodeblend3.md), [AnimationNodeOneShot](class_animationnodeoneshot.md), etc. This is one of the most commonly used animation node roots.
		An [AnimationNodeOutput](class_animationnodeoutput.md) node named `output` is created by default.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [Vector2](class_vector2.md) | `graph_offset` | `Vector2(0, 0)` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_node(name: StringName, node: AnimationNode, position: Vector2 = Vector2(0, 0))` |
| `void` | `connect_node(input_node: StringName, input_index: int, output_node: StringName)` |
| `void` | `disconnect_node(input_node: StringName, input_index: int)` |
| [AnimationNode](class_animationnode.md) | `get_node(name: StringName) const` |
| `StringName[]` | `get_node_list() const` |
| [Vector2](class_vector2.md) | `get_node_position(name: StringName) const` |
| [bool](class_bool.md) | `has_node(name: StringName) const` |
| `void` | `remove_node(name: StringName)` |
| `void` | `rename_node(name: StringName, new_name: StringName)` |
| `void` | `set_node_position(name: StringName, position: Vector2)` |

## Signals

- **`node_changed(node_name: StringName)`** — Emitted when the input port information is changed.

## Enumerations & Constants

- `CONNECTION_OK = 0` — The connection was successful.
- `CONNECTION_ERROR_NO_INPUT = 1` — The input node is `null`.
- `CONNECTION_ERROR_NO_INPUT_INDEX = 2` — The specified input port is out of range.
- `CONNECTION_ERROR_NO_OUTPUT = 3` — The output node is `null`.
- `CONNECTION_ERROR_SAME_NODE = 4` — Input and output nodes are the same.
- `CONNECTION_ERROR_CONNECTION_EXISTS = 5` — The specified connection already exists.

## Property Descriptions

### `graph_offset` (`Vector2`)

The global offset of all sub animation nodes.

## Method Descriptions

### `add_node(name: StringName, node: AnimationNode, position: Vector2 = Vector2(0, 0))`

Adds an [AnimationNode](class_animationnode.md) at the given `position`. The `name` is used to identify the created sub animation node later.

### `connect_node(input_node: StringName, input_index: int, output_node: StringName)`

Connects the output of an [AnimationNode](class_animationnode.md) as input for another [AnimationNode](class_animationnode.md), at the input port specified by `input_index`.

### `disconnect_node(input_node: StringName, input_index: int)`

Disconnects the animation node connected to the specified input.

### `get_node(name: StringName) const`

Returns the sub animation node with the specified `name`.

### `get_node_list() const`

Returns a list containing the names of all sub animation nodes in this blend tree.

### `get_node_position(name: StringName) const`

Returns the position of the sub animation node with the specified `name`.

### `has_node(name: StringName) const`

Returns `true` if a sub animation node with specified `name` exists.

### `remove_node(name: StringName)`

Removes a sub animation node.

### `rename_node(name: StringName, new_name: StringName)`

Changes the name of a sub animation node.

### `set_node_position(name: StringName, position: Vector2)`

Modifies the position of a sub animation node.

# AnimationNodeStateMachine

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [AnimationRootNode](class_animationrootnode.md)

**A state machine with multiple [AnimationRootNode](class_animationrootnode.md)s, used by [AnimationTree](class_animationtree.md).**

## Description

Contains multiple [AnimationRootNode](class_animationrootnode.md)s representing animation states, connected in a graph. State transitions can be configured to happen automatically or via code, using a shortest-path algorithm. Retrieve the [AnimationNodeStateMachinePlayback](class_animationnodestatemachineplayback.md) object from the [AnimationTree](class_animationtree.md) node to control it programmatically.
		

```gdscript
var state_machine = $AnimationTree.get("parameters/playback")
		state_machine.travel("some_state")
```

		
```csharp
var stateMachine = GetNode<AnimationTree>("AnimationTree").Get("parameters/playback") as AnimationNodeStateMachinePlayback;
		stateMachine.Travel("some_state");
```

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `allow_transition_to_self` | `false` |
| [bool](class_bool.md) | `reset_ends` | `false` |
| [int](class_int.md) | `state_machine_type` | `0` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_node(name: StringName, node: AnimationNode, position: Vector2 = Vector2(0, 0))` |
| `void` | `add_transition(from: StringName, to: StringName, transition: AnimationNodeStateMachineTransition)` |
| [Vector2](class_vector2.md) | `get_graph_offset() const` |
| [AnimationNode](class_animationnode.md) | `get_node(name: StringName) const` |
| `StringName[]` | `get_node_list() const` |
| [StringName](class_stringname.md) | `get_node_name(node: AnimationNode) const` |
| [Vector2](class_vector2.md) | `get_node_position(name: StringName) const` |
| [AnimationNodeStateMachineTransition](class_animationnodestatemachinetransition.md) | `get_transition(idx: int) const` |
| [int](class_int.md) | `get_transition_count() const` |
| [StringName](class_stringname.md) | `get_transition_from(idx: int) const` |
| [StringName](class_stringname.md) | `get_transition_to(idx: int) const` |
| [bool](class_bool.md) | `has_node(name: StringName) const` |
| [bool](class_bool.md) | `has_transition(from: StringName, to: StringName) const` |
| `void` | `remove_node(name: StringName)` |
| `void` | `remove_transition(from: StringName, to: StringName)` |
| `void` | `remove_transition_by_index(idx: int)` |
| `void` | `rename_node(name: StringName, new_name: StringName)` |
| `void` | `replace_node(name: StringName, node: AnimationNode)` |
| `void` | `set_graph_offset(offset: Vector2)` |
| `void` | `set_node_position(name: StringName, position: Vector2)` |

## Enumerations & Constants

- [StateMachineType] `STATE_MACHINE_TYPE_ROOT = 0` — Seeking to the beginning is treated as playing from the start state. Transition to the end state is treated as exiting the state machine.
- [StateMachineType] `STATE_MACHINE_TYPE_NESTED = 1` — Seeking to the beginning is treated as seeking to the beginning of the animation in the current state. Transition to the end state, or the absence of transitions in each state, is treated as exiting the state machine.
- [StateMachineType] `STATE_MACHINE_TYPE_GROUPED = 2` — This is a grouped state machine that can be controlled from a parent state machine. It does not work independently. There must be a state machine with `state_machine_type` of `STATE_MACHINE_TYPE_ROOT` or `STATE_MACHINE_TYPE_NESTED` in the parent or ancestor.

## Property Descriptions

### `allow_transition_to_self` (`bool`)

If `true`, allows teleport to the self state with `AnimationNodeStateMachinePlayback.travel`. When the reset option is enabled in `AnimationNodeStateMachinePlayback.travel`, the animation is restarted. If `false`, nothing happens on the teleportation to the self state.

### `reset_ends` (`bool`)

If `true`, treat the cross-fade to the start and end nodes as a blend with the RESET animation.
			In most cases, when additional cross-fades are performed in the parent [AnimationNode](class_animationnode.md) of the state machine, setting this property to `false` and matching the cross-fade time of the parent [AnimationNode](class_animationnode.md) and the state machine's start node and end node gives good results.

### `state_machine_type` (`int`)

This property can define the process of transitions for different use cases. See also `AnimationNodeStateMachine.StateMachineType`.

## Method Descriptions

### `add_node(name: StringName, node: AnimationNode, position: Vector2 = Vector2(0, 0))`

Adds a new animation node to the graph. The `position` is used for display in the editor.

### `add_transition(from: StringName, to: StringName, transition: AnimationNodeStateMachineTransition)`

Adds a transition between the given animation nodes.

### `get_graph_offset() const`

Returns the draw offset of the graph. Used for display in the editor.

### `get_node(name: StringName) const`

Returns the animation node with the given name.

### `get_node_list() const`

Returns a list containing the names of all animation nodes in this state machine.

### `get_node_name(node: AnimationNode) const`

Returns the given animation node's name.

### `get_node_position(name: StringName) const`

Returns the given animation node's coordinates. Used for display in the editor.

### `get_transition(idx: int) const`

Returns the given transition.

### `get_transition_count() const`

Returns the number of connections in the graph.

### `get_transition_from(idx: int) const`

Returns the given transition's start node.

### `get_transition_to(idx: int) const`

Returns the given transition's end node.

### `has_node(name: StringName) const`

Returns `true` if the graph contains the given animation node.

### `has_transition(from: StringName, to: StringName) const`

Returns `true` if there is a transition between the given animation nodes.

### `remove_node(name: StringName)`

Deletes the given animation node from the graph.

### `remove_transition(from: StringName, to: StringName)`

Deletes the transition between the two specified animation nodes.

### `remove_transition_by_index(idx: int)`

Deletes the given transition by index.

### `rename_node(name: StringName, new_name: StringName)`

Renames the given animation node.

### `replace_node(name: StringName, node: AnimationNode)`

Replaces the given animation node with a new animation node.

### `set_graph_offset(offset: Vector2)`

Sets the draw offset of the graph. Used for display in the editor.

### `set_node_position(name: StringName, position: Vector2)`

Sets the animation node's coordinates. Used for display in the editor.

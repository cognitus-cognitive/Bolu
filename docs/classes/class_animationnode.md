# AnimationNode

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Resource](class_resource.md)

**Base class for [AnimationTree](class_animationtree.md) nodes. Not related to scene nodes.**

## Description

Base resource for [AnimationTree](class_animationtree.md) nodes. In general, it's not used directly, but you can create custom ones with custom blending formulas.
		Inherit this when creating animation nodes mainly for use in [AnimationNodeBlendTree](class_animationnodeblendtree.md), otherwise [AnimationRootNode](class_animationrootnode.md) should be used instead.
		You can access the time information as read-only parameter which is processed and stored in the previous frame for all nodes except [AnimationNodeOutput](class_animationnodeoutput.md).
		**Note:** If multiple inputs exist in the [AnimationNode](class_animationnode.md), which time information takes precedence depends on the type of [AnimationNode](class_animationnode.md).
		
var current_length = $AnimationTree["parameters/AnimationNodeName/current_length"]
		var current_position = $AnimationTree["parameters/AnimationNodeName/current_position"]
		var current_delta = $AnimationTree["parameters/AnimationNodeName/current_delta"]

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `filter_enabled` | `—` |

## Methods

| Return | Signature |
| :--- | :--- |
| [String](class_string.md) | `_get_caption() virtual const` |
| [AnimationNode](class_animationnode.md) | `_get_child_by_name(name: StringName) virtual const` |
| [Dictionary](class_dictionary.md) | `_get_child_nodes() virtual const` |
| [Variant](class_variant.md) | `_get_parameter_default_value(parameter: StringName) virtual const` |
| [Array](class_array.md) | `_get_parameter_list() virtual const` |
| [bool](class_bool.md) | `_has_filter() virtual const` |
| [bool](class_bool.md) | `_is_parameter_read_only(parameter: StringName) virtual const` |
| [float](class_float.md) | `_process(time: float, seek: bool, is_external_seeking: bool, test_only: bool) virtual` |
| [bool](class_bool.md) | `add_input(name: String)` |
| `void` | `blend_animation(animation: StringName, time: float, delta: float, seeked: bool, is_external_seeking: bool, blend: float, looped_flag: int = 0)` |
| [float](class_float.md) | `blend_input(input_index: int, time: float, seek: bool, is_external_seeking: bool, blend: float, filter: int = 0, sync: bool = true, test_only: bool = false)` |
| [float](class_float.md) | `blend_node(name: StringName, node: AnimationNode, time: float, seek: bool, is_external_seeking: bool, blend: float, filter: int = 0, sync: bool = true, test_only: bool = false)` |
| [int](class_int.md) | `find_input(name: String) const` |
| [int](class_int.md) | `get_input_count() const` |
| [String](class_string.md) | `get_input_name(input: int) const` |
| [Variant](class_variant.md) | `get_parameter(name: StringName) const` |
| [int](class_int.md) | `get_processing_animation_tree_instance_id() const` |
| [bool](class_bool.md) | `is_path_filtered(path: NodePath) const` |
| [bool](class_bool.md) | `is_process_testing() const` |
| `void` | `remove_input(index: int)` |
| `void` | `set_filter_path(path: NodePath, enable: bool)` |
| [bool](class_bool.md) | `set_input_name(input: int, name: String)` |
| `void` | `set_parameter(name: StringName, value: Variant)` |

## Signals

- **`animation_node_removed(object_id: int, node_name: String)`** — Emitted by nodes that inherit from this class and that have an internal tree when one of their animation nodes removes. The animation nodes that emit this signal are [AnimationNodeBlendSpace1D](class_animationnodeblendspace1d.md), [AnimationNodeBlendSpace2D](class_animationnodeblendspace2d.md), [AnimationNodeStateMachine](class_animationnodestatemachine.md), and [AnimationNodeBlendTree](class_animationnodeblendtree.md).
- **`animation_node_renamed(object_id: int, old_name: String, new_name: String)`** — Emitted by nodes that inherit from this class and that have an internal tree when one of their animation node names changes. The animation nodes that emit this signal are [AnimationNodeBlendSpace1D](class_animationnodeblendspace1d.md), [AnimationNodeBlendSpace2D](class_animationnodeblendspace2d.md), [AnimationNodeStateMachine](class_animationnodestatemachine.md), and [AnimationNodeBlendTree](class_animationnodeblendtree.md).
- **`node_updated(object_id: int)`** — Emitted by [AnimationNodeAnimation](class_animationnodeanimation.md) when its `AnimationNodeAnimation.animation` resource is changed, or by [AnimationNodeBlendTree](class_animationnodeblendtree.md) when its connections change.
- **`tree_changed()`** — Emitted by nodes that inherit from this class and that have an internal tree when one of their animation nodes changes. The animation nodes that emit this signal are [AnimationNodeBlendSpace1D](class_animationnodeblendspace1d.md), [AnimationNodeBlendSpace2D](class_animationnodeblendspace2d.md), [AnimationNodeStateMachine](class_animationnodestatemachine.md), [AnimationNodeBlendTree](class_animationnodeblendtree.md) and [AnimationNodeTransition](class_animationnodetransition.md).

## Enumerations & Constants

- [FilterAction] `FILTER_IGNORE = 0` — Do not use filtering.
- [FilterAction] `FILTER_PASS = 1` — Paths matching the filter will be allowed to pass.
- [FilterAction] `FILTER_STOP = 2` — Paths matching the filter will be discarded.
- [FilterAction] `FILTER_BLEND = 3` — Paths matching the filter will be blended (by the blend value).

## Property Descriptions

### `filter_enabled` (`bool`)

If `true`, filtering is enabled.

## Method Descriptions

### `_get_caption() virtual const`

When inheriting from [AnimationRootNode](class_animationrootnode.md), implement this virtual method to override the text caption for this animation node.

### `_get_child_by_name(name: StringName) virtual const`

When inheriting from [AnimationRootNode](class_animationrootnode.md), implement this virtual method to return a child animation node by its `name`.

### `_get_child_nodes() virtual const`

When inheriting from [AnimationRootNode](class_animationrootnode.md), implement this virtual method to return all child animation nodes in order as a `name: node` dictionary.

### `_get_parameter_default_value(parameter: StringName) virtual const`

When inheriting from [AnimationRootNode](class_animationrootnode.md), implement this virtual method to return the default value of a `parameter`. Parameters are custom local memory used for your animation nodes, given a resource can be reused in multiple trees.

### `_get_parameter_list() virtual const`

When inheriting from [AnimationRootNode](class_animationrootnode.md), implement this virtual method to return a list of the properties on this animation node. Parameters are custom local memory used for your animation nodes, given a resource can be reused in multiple trees. Format is similar to `Object.get_property_list`.

### `_has_filter() virtual const`

When inheriting from [AnimationRootNode](class_animationrootnode.md), implement this virtual method to return whether the blend tree editor should display filter editing on this animation node.

### `_is_parameter_read_only(parameter: StringName) virtual const`

When inheriting from [AnimationRootNode](class_animationrootnode.md), implement this virtual method to return whether the `parameter` is read-only. Parameters are custom local memory used for your animation nodes, given a resource can be reused in multiple trees.

### `_process(time: float, seek: bool, is_external_seeking: bool, test_only: bool) virtual`

When inheriting from [AnimationRootNode](class_animationrootnode.md), implement this virtual method to run some code when this animation node is processed. The `time` parameter is a relative delta, unless `seek` is `true`, in which case it is absolute.
				Here, call the `blend_input`, `blend_node` or `blend_animation` functions. You can also use `get_parameter` and `set_parameter` to modify local memory.
				This function should return the delta.

### `add_input(name: String)`

Adds an input to the animation node. This is only useful for animation nodes created for use in an [AnimationNodeBlendTree](class_animationnodeblendtree.md). If the addition fails, returns `false`.

### `blend_animation(animation: StringName, time: float, delta: float, seeked: bool, is_external_seeking: bool, blend: float, looped_flag: int = 0)`

Blends an animation by `blend` amount (name must be valid in the linked [AnimationPlayer](class_animationplayer.md)). A `time` and `delta` may be passed, as well as whether `seeked` happened.
				A `looped_flag` is used by internal processing immediately after the loop.

### `blend_input(input_index: int, time: float, seek: bool, is_external_seeking: bool, blend: float, filter: int = 0, sync: bool = true, test_only: bool = false)`

Blends an input. This is only useful for animation nodes created for an [AnimationNodeBlendTree](class_animationnodeblendtree.md). The `time` parameter is a relative delta, unless `seek` is `true`, in which case it is absolute. A filter mode may be optionally passed.

### `blend_node(name: StringName, node: AnimationNode, time: float, seek: bool, is_external_seeking: bool, blend: float, filter: int = 0, sync: bool = true, test_only: bool = false)`

Blend another animation node (in case this animation node contains child animation nodes). This function is only useful if you inherit from [AnimationRootNode](class_animationrootnode.md) instead, otherwise editors will not display your animation node for addition.

### `find_input(name: String) const`

Returns the input index which corresponds to `name`. If not found, returns `-1`.

### `get_input_count() const`

Amount of inputs in this animation node, only useful for animation nodes that go into [AnimationNodeBlendTree](class_animationnodeblendtree.md).

### `get_input_name(input: int) const`

Gets the name of an input by index.

### `get_parameter(name: StringName) const`

Gets the value of a parameter. Parameters are custom local memory used for your animation nodes, given a resource can be reused in multiple trees.

### `get_processing_animation_tree_instance_id() const`

Returns the object id of the [AnimationTree](class_animationtree.md) that owns this node.
				**Note:** This method should only be called from within the `AnimationNodeExtension._process_animation_node` method, and will return an invalid id otherwise.

### `is_path_filtered(path: NodePath) const`

Returns `true` if the given path is filtered.

### `is_process_testing() const`

Returns `true` if this animation node is being processed in test-only mode.

### `remove_input(index: int)`

Removes an input, call this only when inactive.

### `set_filter_path(path: NodePath, enable: bool)`

Adds or removes a path for the filter.

### `set_input_name(input: int, name: String)`

Sets the name of the input at the given `input` index. If the setting fails, returns `false`.

### `set_parameter(name: StringName, value: Variant)`

Sets a custom parameter. These are used as local memory, because resources can be reused across the tree or scenes.

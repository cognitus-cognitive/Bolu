# InstancePlaceholder

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node](class_node.md)

**Placeholder for the root [Node](class_node.md) of a [PackedScene](class_packedscene.md).**

## Description

Turning on the option **Load As Placeholder** for an instantiated scene in the editor causes it to be replaced by an [InstancePlaceholder](class_instanceplaceholder.md) when running the game, this will not replace the node in the editor. This makes it possible to delay actually loading the scene until calling `create_instance`. This is useful to avoid loading large scenes all at once by loading parts of it selectively.
		**Note:** Like [Node](class_node.md), [InstancePlaceholder](class_instanceplaceholder.md) does not have a transform. This causes any child nodes to be positioned relatively to the [Viewport](class_viewport.md) origin, rather than their parent as displayed in the editor. Replacing the placeholder with a scene with a transform will transform children relatively to their parent again.

## Methods

| Return | Signature |
| :--- | :--- |
| [Node](class_node.md) | `create_instance(replace: bool = false, custom_scene: PackedScene = null)` |
| [String](class_string.md) | `get_instance_path() const` |
| [Dictionary](class_dictionary.md) | `get_stored_values(with_order: bool = false)` |

## Method Descriptions

### `create_instance(replace: bool = false, custom_scene: PackedScene = null)`

Call this method to actually load in the node. The created node will be placed as a sibling *above* the [InstancePlaceholder](class_instanceplaceholder.md) in the scene tree. The [Node](class_node.md)'s reference is also returned for convenience.
				**Note:** `create_instance` is not thread-safe. Use `Object.call_deferred` if calling from a thread.

### `get_instance_path() const`

Gets the path to the [PackedScene](class_packedscene.md) resource file that is loaded by default when calling `create_instance`. Not thread-safe. Use `Object.call_deferred` if calling from a thread.

### `get_stored_values(with_order: bool = false)`

Returns the list of properties that will be applied to the node when `create_instance` is called.
				If `with_order` is `true`, a key named `.order` (note the leading period) is added to the dictionary. This `.order` key is an [Array](class_array.md) of [String](class_string.md) property names specifying the order in which properties will be applied (with index 0 being the first).

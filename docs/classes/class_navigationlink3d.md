# NavigationLink3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**A link between two positions on [NavigationRegion3D](class_navigationregion3d.md)s that agents can be routed through.**

## Description

A link between two positions on [NavigationRegion3D](class_navigationregion3d.md)s that agents can be routed through. These positions can be on the same [NavigationRegion3D](class_navigationregion3d.md) or on two different ones. Links are useful to express navigation methods other than traveling along the surface of the navigation mesh, such as ziplines, teleporters, or gaps that can be jumped across.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `bidirectional` | `true` |
| [bool](class_bool.md) | `enabled` | `true` |
| [Vector3](class_vector3.md) | `end_position` | `Vector3(0, 0, 0)` |
| [float](class_float.md) | `enter_cost` | `0.0` |
| [int](class_int.md) | `navigation_layers` | `1` |
| [Vector3](class_vector3.md) | `start_position` | `Vector3(0, 0, 0)` |
| [float](class_float.md) | `travel_cost` | `1.0` |

## Methods

| Return | Signature |
| :--- | :--- |
| [Vector3](class_vector3.md) | `get_global_end_position() const` |
| [Vector3](class_vector3.md) | `get_global_start_position() const` |
| [bool](class_bool.md) | `get_navigation_layer_value(layer_number: int) const` |
| [RID](class_rid.md) | `get_navigation_map() const` |
| [RID](class_rid.md) | `get_rid() const` |
| `void` | `set_global_end_position(position: Vector3)` |
| `void` | `set_global_start_position(position: Vector3)` |
| `void` | `set_navigation_layer_value(layer_number: int, value: bool)` |
| `void` | `set_navigation_map(navigation_map: RID)` |

## Property Descriptions

### `bidirectional` (`bool`)

Whether this link can be traveled in both directions or only from `start_position` to `end_position`.

### `enabled` (`bool`)

Whether this link is currently active. If `false`, `NavigationServer3D.map_get_path` will ignore this link.

### `end_position` (`Vector3`)

Ending position of the link.
			This position will search out the nearest polygon in the navigation mesh to attach to.
			The distance the link will search is controlled by `NavigationServer3D.map_set_link_connection_radius`.

### `enter_cost` (`float`)

When pathfinding enters this link from another regions navigation mesh the `enter_cost` value is added to the path distance for determining the shortest path.

### `navigation_layers` (`int`)

A bitfield determining all navigation layers the link belongs to. These navigation layers will be checked when requesting a path with `NavigationServer3D.map_get_path`.

### `start_position` (`Vector3`)

Starting position of the link.
			This position will search out the nearest polygon in the navigation mesh to attach to.
			The distance the link will search is controlled by `NavigationServer3D.map_set_link_connection_radius`.

### `travel_cost` (`float`)

When pathfinding moves along the link the traveled distance is multiplied with `travel_cost` for determining the shortest path.

## Method Descriptions

### `get_global_end_position() const`

Returns the `end_position` that is relative to the link as a global position.

### `get_global_start_position() const`

Returns the `start_position` that is relative to the link as a global position.

### `get_navigation_layer_value(layer_number: int) const`

Returns whether or not the specified layer of the `navigation_layers` bitmask is enabled, given a `layer_number` between 1 and 32.

### `get_navigation_map() const`

Returns the current navigation map [RID](class_rid.md) used by this link.

### `get_rid() const`

Returns the [RID](class_rid.md) of this link on the [NavigationServer3D](class_navigationserver3d.md).

### `set_global_end_position(position: Vector3)`

Sets the `end_position` that is relative to the link from a global `position`.

### `set_global_start_position(position: Vector3)`

Sets the `start_position` that is relative to the link from a global `position`.

### `set_navigation_layer_value(layer_number: int, value: bool)`

Based on `value`, enables or disables the specified layer in the `navigation_layers` bitmask, given a `layer_number` between 1 and 32.

### `set_navigation_map(navigation_map: RID)`

Sets the [RID](class_rid.md) of the navigation map this link should use. By default the link will automatically join the [World3D](class_world3d.md) default navigation map so this function is only required to override the default map.

# NavigationRegion3D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node3D](class_node3d.md)

**A traversable 3D region that [NavigationAgent3D](class_navigationagent3d.md)s can use for pathfinding.**

## Description

A traversable 3D region based on a [NavigationMesh](class_navigationmesh.md) that [NavigationAgent3D](class_navigationagent3d.md)s can use for pathfinding.
		Two regions can be connected to each other if they share a similar edge. You can set the minimum distance between two vertices required to connect two edges by using `NavigationServer3D.map_set_edge_connection_margin`.
		**Note:** Overlapping two regions' navigation meshes is not enough for connecting two regions. They must share a similar edge.
		The cost of entering this region from another region can be controlled with the `enter_cost` value.
		**Note:** This value is not added to the path cost when the start position is already inside this region.
		The cost of traveling distances inside this region can be controlled with the `travel_cost` multiplier.
		**Note:** This node caches changes to its properties, so if you make changes to the underlying region [RID](class_rid.md) in [NavigationServer3D](class_navigationserver3d.md), they will not be reflected in this node's properties.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `enabled` | `true` |
| [float](class_float.md) | `enter_cost` | `0.0` |
| [int](class_int.md) | `navigation_layers` | `1` |
| [NavigationMesh](class_navigationmesh.md) | `navigation_mesh` | `—` |
| [float](class_float.md) | `travel_cost` | `1.0` |
| [bool](class_bool.md) | `use_edge_connections` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `bake_navigation_mesh(on_thread: bool = true)` |
| [AABB](class_aabb.md) | `get_bounds() const` |
| [bool](class_bool.md) | `get_navigation_layer_value(layer_number: int) const` |
| [RID](class_rid.md) | `get_navigation_map() const` |
| [RID](class_rid.md) | `get_region_rid() const` |
| [RID](class_rid.md) | `get_rid() const` |
| [bool](class_bool.md) | `is_baking() const` |
| `void` | `set_navigation_layer_value(layer_number: int, value: bool)` |
| `void` | `set_navigation_map(navigation_map: RID)` |

## Signals

- **`bake_finished()`** — Notifies when the navigation mesh bake operation is completed.
- **`navigation_mesh_changed()`** — Notifies when the [NavigationMesh](class_navigationmesh.md) has changed.

## Property Descriptions

### `enabled` (`bool`)

Determines if the [NavigationRegion3D](class_navigationregion3d.md) is enabled or disabled.

### `enter_cost` (`float`)

When pathfinding enters this region's navigation mesh from another regions navigation mesh the `enter_cost` value is added to the path distance for determining the shortest path.

### `navigation_layers` (`int`)

A bitfield determining all navigation layers the region belongs to. These navigation layers can be checked upon when requesting a path with `NavigationServer3D.map_get_path`.

### `navigation_mesh` (`NavigationMesh`)

The [NavigationMesh](class_navigationmesh.md) resource to use.

### `travel_cost` (`float`)

When pathfinding moves inside this region's navigation mesh the traveled distances are multiplied with `travel_cost` for determining the shortest path.

### `use_edge_connections` (`bool`)

If enabled the navigation region will use edge connections to connect with other navigation regions within proximity of the navigation map edge connection margin.

## Method Descriptions

### `bake_navigation_mesh(on_thread: bool = true)`

Bakes the [NavigationMesh](class_navigationmesh.md). If `on_thread` is set to `true` (default), the baking is done on a separate thread. Baking on separate thread is useful because navigation baking is not a cheap operation. When it is completed, it automatically sets the new [NavigationMesh](class_navigationmesh.md). Please note that baking on separate thread may be very slow if geometry is parsed from meshes as async access to each mesh involves heavy synchronization. Also, please note that baking on a separate thread is automatically disabled on operating systems that cannot use threads (such as Web with threads disabled).

### `get_bounds() const`

Returns the axis-aligned bounding box for the region's transformed navigation mesh.

### `get_navigation_layer_value(layer_number: int) const`

Returns whether or not the specified layer of the `navigation_layers` bitmask is enabled, given a `layer_number` between 1 and 32.

### `get_navigation_map() const`

Returns the current navigation map [RID](class_rid.md) used by this region.

### `get_region_rid() const`

Returns the [RID](class_rid.md) of this region on the [NavigationServer3D](class_navigationserver3d.md).

### `get_rid() const`

Returns the [RID](class_rid.md) of this region on the [NavigationServer3D](class_navigationserver3d.md). Combined with `NavigationServer3D.map_get_closest_point_owner` can be used to identify the [NavigationRegion3D](class_navigationregion3d.md) closest to a point on the merged navigation map.

### `is_baking() const`

Returns `true` when the [NavigationMesh](class_navigationmesh.md) is being baked on a background thread.

### `set_navigation_layer_value(layer_number: int, value: bool)`

Based on `value`, enables or disables the specified layer in the `navigation_layers` bitmask, given a `layer_number` between 1 and 32.

### `set_navigation_map(navigation_map: RID)`

Sets the [RID](class_rid.md) of the navigation map this region should use. By default the region will automatically join the [World3D](class_world3d.md) default navigation map so this function is only required to override the default map.

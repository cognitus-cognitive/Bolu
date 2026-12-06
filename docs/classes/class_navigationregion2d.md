# NavigationRegion2D

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Node2D](class_node2d.md)

**A traversable 2D region that [NavigationAgent2D](class_navigationagent2d.md)s can use for pathfinding.**

## Description

A traversable 2D region based on a [NavigationPolygon](class_navigationpolygon.md) that [NavigationAgent2D](class_navigationagent2d.md)s can use for pathfinding.
		Two regions can be connected to each other if they share a similar edge. You can set the minimum distance between two vertices required to connect two edges by using `NavigationServer2D.map_set_edge_connection_margin`.
		**Note:** Overlapping two regions' navigation polygons is not enough for connecting two regions. They must share a similar edge.
		The pathfinding cost of entering a region from another region can be controlled with the `enter_cost` value.
		**Note:** This value is not added to the path cost when the start position is already inside this region.
		The pathfinding cost of traveling distances inside this region can be controlled with the `travel_cost` multiplier.
		**Note:** This node caches changes to its properties, so if you make changes to the underlying region [RID](class_rid.md) in [NavigationServer2D](class_navigationserver2d.md), they will not be reflected in this node's properties.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `enabled` | `true` |
| [float](class_float.md) | `enter_cost` | `0.0` |
| [int](class_int.md) | `navigation_layers` | `1` |
| [NavigationPolygon](class_navigationpolygon.md) | `navigation_polygon` | `—` |
| [float](class_float.md) | `travel_cost` | `1.0` |
| [bool](class_bool.md) | `use_edge_connections` | `true` |

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `bake_navigation_polygon(on_thread: bool = true)` |
| [Rect2](class_rect2.md) | `get_bounds() const` |
| [bool](class_bool.md) | `get_navigation_layer_value(layer_number: int) const` |
| [RID](class_rid.md) | `get_navigation_map() const` |
| [RID](class_rid.md) | `get_region_rid() const` |
| [RID](class_rid.md) | `get_rid() const` |
| [bool](class_bool.md) | `is_baking() const` |
| `void` | `set_navigation_layer_value(layer_number: int, value: bool)` |
| `void` | `set_navigation_map(navigation_map: RID)` |

## Signals

- **`bake_finished()`** — Emitted when a navigation polygon bake operation is completed.
- **`navigation_polygon_changed()`** — Emitted when the used navigation polygon is replaced or changes to the internals of the current navigation polygon are committed.

## Property Descriptions

### `enabled` (`bool`)

Determines if the [NavigationRegion2D](class_navigationregion2d.md) is enabled or disabled.

### `enter_cost` (`float`)

When pathfinding enters this region's navigation mesh from another regions navigation mesh the `enter_cost` value is added to the path distance for determining the shortest path.

### `navigation_layers` (`int`)

A bitfield determining all navigation layers the region belongs to. These navigation layers can be checked upon when requesting a path with `NavigationServer2D.map_get_path`.

### `navigation_polygon` (`NavigationPolygon`)

The [NavigationPolygon](class_navigationpolygon.md) resource to use.

### `travel_cost` (`float`)

When pathfinding moves inside this region's navigation mesh the traveled distances are multiplied with `travel_cost` for determining the shortest path.

### `use_edge_connections` (`bool`)

If enabled the navigation region will use edge connections to connect with other navigation regions within proximity of the navigation map edge connection margin.

## Method Descriptions

### `bake_navigation_polygon(on_thread: bool = true)`

Bakes the [NavigationPolygon](class_navigationpolygon.md). If `on_thread` is set to `true` (default), the baking is done on a separate thread.

### `get_bounds() const`

Returns the axis-aligned rectangle for the region's transformed navigation mesh.

### `get_navigation_layer_value(layer_number: int) const`

Returns whether or not the specified layer of the `navigation_layers` bitmask is enabled, given a `layer_number` between 1 and 32.

### `get_navigation_map() const`

Returns the current navigation map [RID](class_rid.md) used by this region.

### `get_region_rid() const`

Returns the [RID](class_rid.md) of this region on the [NavigationServer2D](class_navigationserver2d.md).

### `get_rid() const`

Returns the [RID](class_rid.md) of this region on the [NavigationServer2D](class_navigationserver2d.md). Combined with `NavigationServer2D.map_get_closest_point_owner` can be used to identify the [NavigationRegion2D](class_navigationregion2d.md) closest to a point on the merged navigation map.

### `is_baking() const`

Returns `true` when the [NavigationPolygon](class_navigationpolygon.md) is being baked on a background thread.

### `set_navigation_layer_value(layer_number: int, value: bool)`

Based on `value`, enables or disables the specified layer in the `navigation_layers` bitmask, given a `layer_number` between 1 and 32.

### `set_navigation_map(navigation_map: RID)`

Sets the [RID](class_rid.md) of the navigation map this region should use. By default the region will automatically join the [World2D](class_world2d.md) default navigation map so this function is only required to override the default map.

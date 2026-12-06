# GraphEdit

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [Control](class_control.md)

**An editor for graph-like structures, using [GraphNode](class_graphnode.md)s.**

## Description

[GraphEdit](class_graphedit.md) provides tools for creation, manipulation, and display of various graphs. Its main purpose in the engine is to power the visual programming systems, such as visual shaders, but it is also available for use in user projects.
		[GraphEdit](class_graphedit.md) by itself is only an empty container, representing an infinite grid where [GraphNode](class_graphnode.md)s can be placed. Each [GraphNode](class_graphnode.md) represents a node in the graph, a single unit of data in the connected scheme. [GraphEdit](class_graphedit.md), in turn, helps to control various interactions with nodes and between nodes. When the user attempts to connect, disconnect, or delete a [GraphNode](class_graphnode.md), a signal is emitted in the [GraphEdit](class_graphedit.md), but no action is taken by default. It is the responsibility of the programmer utilizing this control to implement the necessary logic to determine how each request should be handled.
		**Performance:** It is greatly advised to enable low-processor usage mode (see `OS.low_processor_usage_mode`) when using GraphEdits.
		**Note:** Keep in mind that `Node.get_children` will also return the connection layer node named `_connection_layer` due to technical limitations. This behavior may change in future releases.

## Properties

| Type | Property | Default |
| :--- | :--- | :--- |
| [bool](class_bool.md) | `clip_contents` | `true` |
| [bool](class_bool.md) | `connection_lines_antialiased` | `true` |
| [float](class_float.md) | `connection_lines_curvature` | `0.5` |
| [float](class_float.md) | `connection_lines_thickness` | `4.0` |
| `Dictionary[]` | `connections` | `[]` |
| [int](class_int.md) | `focus_mode` | `2` |
| [int](class_int.md) | `grid_pattern` | `0` |
| [bool](class_bool.md) | `minimap_enabled` | `true` |
| [float](class_float.md) | `minimap_opacity` | `0.65` |
| [Vector2](class_vector2.md) | `minimap_size` | `Vector2(240, 160)` |
| [int](class_int.md) | `panning_scheme` | `0` |
| [bool](class_bool.md) | `right_disconnects` | `false` |
| [Vector2](class_vector2.md) | `scroll_offset` | `Vector2(0, 0)` |
| [bool](class_bool.md) | `show_arrange_button` | `true` |
| [bool](class_bool.md) | `show_grid` | `true` |
| [bool](class_bool.md) | `show_grid_buttons` | `true` |
| [bool](class_bool.md) | `show_menu` | `true` |
| [bool](class_bool.md) | `show_minimap_button` | `true` |
| [bool](class_bool.md) | `show_zoom_buttons` | `true` |
| [bool](class_bool.md) | `show_zoom_label` | `false` |
| [int](class_int.md) | `snapping_distance` | `20` |
| [bool](class_bool.md) | `snapping_enabled` | `true` |
| [Dictionary](class_dictionary.md) | `type_names` | `{}` |
| [float](class_float.md) | `zoom` | `1.0` |
| [float](class_float.md) | `zoom_max` | `2.0736003` |
| [float](class_float.md) | `zoom_min` | `0.23256795` |
| [float](class_float.md) | `zoom_step` | `1.2` |

## Methods

| Return | Signature |
| :--- | :--- |
| [PackedVector2Array](class_packedvector2array.md) | `_get_connection_line(from_position: Vector2, to_position: Vector2) virtual const` |
| [bool](class_bool.md) | `_is_in_input_hotzone(in_node: Object, in_port: int, mouse_position: Vector2) virtual` |
| [bool](class_bool.md) | `_is_in_output_hotzone(in_node: Object, in_port: int, mouse_position: Vector2) virtual` |
| [bool](class_bool.md) | `_is_node_hover_valid(from_node: StringName, from_port: int, to_node: StringName, to_port: int) virtual` |
| `void` | `add_valid_connection_type(from_type: int, to_type: int)` |
| `void` | `add_valid_left_disconnect_type(type: int)` |
| `void` | `add_valid_right_disconnect_type(type: int)` |
| `void` | `arrange_nodes()` |
| `void` | `attach_graph_element_to_frame(element: StringName, frame: StringName)` |
| `void` | `clear_connections()` |
| [int](class_int.md) | `connect_node(from_node: StringName, from_port: int, to_node: StringName, to_port: int, keep_alive: bool = false)` |
| `void` | `detach_graph_element_from_frame(element: StringName)` |
| `void` | `disconnect_node(from_node: StringName, from_port: int, to_node: StringName, to_port: int)` |
| `void` | `force_connection_drag_end()` |
| `StringName[]` | `get_attached_nodes_of_frame(frame: StringName)` |
| [Dictionary](class_dictionary.md) | `get_closest_connection_at_point(point: Vector2, max_distance: float = 4.0) const` |
| [int](class_int.md) | `get_connection_count(from_node: StringName, from_port: int)` |
| [PackedVector2Array](class_packedvector2array.md) | `get_connection_line(from_node: Vector2, to_node: Vector2) const` |
| `Dictionary[]` | `get_connection_list_from_node(node: StringName) const` |
| `Dictionary[]` | `get_connections_intersecting_with_rect(rect: Rect2) const` |
| [GraphFrame](class_graphframe.md) | `get_element_frame(element: StringName)` |
| [HBoxContainer](class_hboxcontainer.md) | `get_menu_hbox()` |
| [bool](class_bool.md) | `is_node_connected(from_node: StringName, from_port: int, to_node: StringName, to_port: int)` |
| [bool](class_bool.md) | `is_valid_connection_type(from_type: int, to_type: int) const` |
| `void` | `remove_valid_connection_type(from_type: int, to_type: int)` |
| `void` | `remove_valid_left_disconnect_type(type: int)` |
| `void` | `remove_valid_right_disconnect_type(type: int)` |
| `void` | `set_connection_activity(from_node: StringName, from_port: int, to_node: StringName, to_port: int, amount: float)` |
| `void` | `set_selected(node: Node)` |

## Signals

- **`begin_node_move()`** — Emitted at the beginning of a [GraphElement](class_graphelement.md)'s movement.
- **`connection_drag_ended()`** — Emitted at the end of a connection drag.
- **`connection_drag_started(from_node: StringName, from_port: int, is_output: bool)`** — Emitted at the beginning of a connection drag.
- **`connection_from_empty(to_node: StringName, to_port: int, release_position: Vector2)`** — Emitted when user drags a connection from an input port into the empty space of the graph.
- **`connection_request(from_node: StringName, from_port: int, to_node: StringName, to_port: int)`** — Emitted to the GraphEdit when the connection between the `from_port` of the `from_node` [GraphNode](class_graphnode.md) and the `to_port` of the `to_node` [GraphNode](class_graphnode.md) is attempted to be created.
- **`connection_to_empty(from_node: StringName, from_port: int, release_position: Vector2)`** — Emitted when user drags a connection from an output port into the empty space of the graph.
- **`copy_nodes_request()`** — Emitted when this [GraphEdit](class_graphedit.md) captures a `ui_copy` action (`Ctrl + C` by default). In general, this signal indicates that the selected [GraphElement](class_graphelement.md)s should be copied.
- **`cut_nodes_request()`** — Emitted when this [GraphEdit](class_graphedit.md) captures a `ui_cut` action (`Ctrl + X` by default). In general, this signal indicates that the selected [GraphElement](class_graphelement.md)s should be cut.
- **`delete_nodes_request(nodes: StringName[])`** — Emitted when this [GraphEdit](class_graphedit.md) captures a `ui_graph_delete` action (`Delete` by default).
				`nodes` is an array of node names that should be removed. These usually include all selected nodes.
- **`disconnection_request(from_node: StringName, from_port: int, to_node: StringName, to_port: int)`** — Emitted to the GraphEdit when the connection between `from_port` of `from_node` [GraphNode](class_graphnode.md) and `to_port` of `to_node` [GraphNode](class_graphnode.md) is attempted to be removed.
- **`duplicate_nodes_request()`** — Emitted when this [GraphEdit](class_graphedit.md) captures a `ui_graph_duplicate` action (`Ctrl + D` by default). In general, this signal indicates that the selected [GraphElement](class_graphelement.md)s should be duplicated.
- **`end_node_move()`** — Emitted at the end of a [GraphElement](class_graphelement.md)'s movement.
- **`frame_rect_changed(frame: GraphFrame, new_rect: Rect2)`** — Emitted when the [GraphFrame](class_graphframe.md) `frame` is resized to `new_rect`.
- **`graph_elements_linked_to_frame_request(elements: Array, frame: StringName)`** — Emitted when one or more [GraphElement](class_graphelement.md)s are dropped onto the [GraphFrame](class_graphframe.md) named `frame`, when they were not previously attached to any other one.
				`elements` is an array of [GraphElement](class_graphelement.md)s to be attached.
- **`node_deselected(node: Node)`** — Emitted when the given [GraphElement](class_graphelement.md) node is deselected.
- **`node_selected(node: Node)`** — Emitted when the given [GraphElement](class_graphelement.md) node is selected.
- **`paste_nodes_request()`** — Emitted when this [GraphEdit](class_graphedit.md) captures a `ui_paste` action (`Ctrl + V` by default). In general, this signal indicates that previously copied [GraphElement](class_graphelement.md)s should be pasted.
- **`popup_request(at_position: Vector2)`** — Emitted when a popup is requested. Happens on right-clicking in the GraphEdit. `at_position` is the position of the mouse pointer when the signal is sent.
- **`scroll_offset_changed(offset: Vector2)`** — Emitted when the scroll offset is changed by the user. It will not be emitted when changed in code.

## Enumerations & Constants

- [PanningScheme] `SCROLL_ZOOMS = 0` — `Mouse Wheel` will zoom, `Ctrl + Mouse Wheel` will move the view.
- [PanningScheme] `SCROLL_PANS = 1` — `Mouse Wheel` will move the view, `Ctrl + Mouse Wheel` will zoom.
- [GridPattern] `GRID_PATTERN_LINES = 0` — Draw the grid using solid lines.
- [GridPattern] `GRID_PATTERN_DOTS = 1` — Draw the grid using dots.

## Property Descriptions

### `connection_lines_antialiased` (`bool`)

If `true`, the lines between nodes will use antialiasing.

### `connection_lines_curvature` (`float`)

The curvature of the lines between the nodes. 0 results in straight lines.

### `connection_lines_thickness` (`float`)

The thickness of the lines between the nodes.

### `connections` (`Dictionary[]`)

The connections between [GraphNode](class_graphnode.md)s.
			A connection is represented as a [Dictionary](class_dictionary.md) in the form of:
			
{
				from_node: StringName,
				from_port: int,
				to_node: StringName,
				to_port: int,
				keep_alive: bool
			}

			Connections with `keep_alive` set to `false` may be deleted automatically if invalid during a redraw.

### `grid_pattern` (`int`)

The pattern used for drawing the grid.

### `minimap_enabled` (`bool`)

If `true`, the minimap is visible.

### `minimap_opacity` (`float`)

The opacity of the minimap rectangle.

### `minimap_size` (`Vector2`)

The size of the minimap rectangle. The map itself is based on the size of the grid area and is scaled to fit this rectangle.

### `panning_scheme` (`int`)

Defines the control scheme for panning with mouse wheel.

### `right_disconnects` (`bool`)

If `true`, enables disconnection of existing connections in the GraphEdit by dragging the right end.

### `scroll_offset` (`Vector2`)

The scroll offset.

### `show_arrange_button` (`bool`)

If `true`, the button to automatically arrange graph nodes is visible.

### `show_grid` (`bool`)

If `true`, the grid is visible.

### `show_grid_buttons` (`bool`)

If `true`, buttons that allow to configure grid and snapping options are visible.

### `show_menu` (`bool`)

If `true`, the menu toolbar is visible.

### `show_minimap_button` (`bool`)

If `true`, the button to toggle the minimap is visible.

### `show_zoom_buttons` (`bool`)

If `true`, buttons that allow to change and reset the zoom level are visible.

### `show_zoom_label` (`bool`)

If `true`, the label with the current zoom level is visible. The zoom level is displayed in percents.

### `snapping_distance` (`int`)

The snapping distance in pixels, also determines the grid line distance.

### `snapping_enabled` (`bool`)

If `true`, enables snapping.

### `type_names` (`Dictionary`)

[Dictionary](class_dictionary.md) of human-readable port type names.

### `zoom` (`float`)

The current zoom value.

### `zoom_max` (`float`)

The upper zoom limit.

### `zoom_min` (`float`)

The lower zoom limit.

### `zoom_step` (`float`)

The step of each zoom level.

## Method Descriptions

### `_get_connection_line(from_position: Vector2, to_position: Vector2) virtual const`

Virtual method which can be overridden to customize how connections are drawn.

### `_is_in_input_hotzone(in_node: Object, in_port: int, mouse_position: Vector2) virtual`

Returns whether the `mouse_position` is in the input hot zone.
				By default, a hot zone is a [Rect2](class_rect2.md) positioned such that its center is at `in_node`.`GraphNode.get_input_port_position`(`in_port`) (For output's case, call `GraphNode.get_output_port_position` instead). The hot zone's width is twice the Theme Property `port_grab_distance_horizontal`, and its height is twice the `port_grab_distance_vertical`.
				Below is a sample code to help get started:
				
func _is_in_input_hotzone(in_node, in_port, mouse_position):
					var port_size = Vector2(get_theme_constant("port_grab_distance_horizontal"), get_theme_constant("port_grab_distance_vertical"))
					var port_pos = in_node.get_position() + in_node.get_input_port_position(in_port) - port_size / 2
					var rect = Rect2(port_pos, port_size)

					return rect.has_point(mouse_position)

### `_is_in_output_hotzone(in_node: Object, in_port: int, mouse_position: Vector2) virtual`

Returns whether the `mouse_position` is in the output hot zone. For more information on hot zones, see `_is_in_input_hotzone`.
				Below is a sample code to help get started:
				
func _is_in_output_hotzone(in_node, in_port, mouse_position):
					var port_size = Vector2(get_theme_constant("port_grab_distance_horizontal"), get_theme_constant("port_grab_distance_vertical"))
					var port_pos = in_node.get_position() + in_node.get_output_port_position(in_port) - port_size / 2
					var rect = Rect2(port_pos, port_size)

					return rect.has_point(mouse_position)

### `_is_node_hover_valid(from_node: StringName, from_port: int, to_node: StringName, to_port: int) virtual`

This virtual method can be used to insert additional error detection while the user is dragging a connection over a valid port.
				Return `true` if the connection is indeed valid or return `false` if the connection is impossible. If the connection is impossible, no snapping to the port and thus no connection request to that port will happen.
				In this example a connection to same node is suppressed:
				

```gdscript
func _is_node_hover_valid(from, from_port, to, to_port):
					return from != to
```

				
```csharp
public override bool _IsNodeHoverValid(StringName fromNode, int fromPort, StringName toNode, int toPort)
				{
					return fromNode != toNode;
				}
```

### `add_valid_connection_type(from_type: int, to_type: int)`

Allows the connection between two different port types. The port type is defined individually for the left and the right port of each slot with the `GraphNode.set_slot` method.
				See also `is_valid_connection_type` and `remove_valid_connection_type`.

### `add_valid_left_disconnect_type(type: int)`

Allows to disconnect nodes when dragging from the left port of the [GraphNode](class_graphnode.md)'s slot if it has the specified type. See also `remove_valid_left_disconnect_type`.

### `add_valid_right_disconnect_type(type: int)`

Allows to disconnect nodes when dragging from the right port of the [GraphNode](class_graphnode.md)'s slot if it has the specified type. See also `remove_valid_right_disconnect_type`.

### `arrange_nodes()`

Rearranges selected nodes in a layout with minimum crossings between connections and uniform horizontal and vertical gap between nodes.

### `attach_graph_element_to_frame(element: StringName, frame: StringName)`

Attaches the `element` [GraphElement](class_graphelement.md) to the `frame` [GraphFrame](class_graphframe.md).

### `clear_connections()`

Removes all connections between nodes.

### `connect_node(from_node: StringName, from_port: int, to_node: StringName, to_port: int, keep_alive: bool = false)`

Create a connection between the `from_port` of the `from_node` [GraphNode](class_graphnode.md) and the `to_port` of the `to_node` [GraphNode](class_graphnode.md). If the connection already exists, no connection is created.
				Connections with `keep_alive` set to `false` may be deleted automatically if invalid during a redraw.

### `detach_graph_element_from_frame(element: StringName)`

Detaches the `element` [GraphElement](class_graphelement.md) from the [GraphFrame](class_graphframe.md) it is currently attached to.

### `disconnect_node(from_node: StringName, from_port: int, to_node: StringName, to_port: int)`

Removes the connection between the `from_port` of the `from_node` [GraphNode](class_graphnode.md) and the `to_port` of the `to_node` [GraphNode](class_graphnode.md). If the connection does not exist, no connection is removed.

### `force_connection_drag_end()`

Ends the creation of the current connection. In other words, if you are dragging a connection you can use this method to abort the process and remove the line that followed your cursor.
				This is best used together with `connection_drag_started` and `connection_drag_ended` to add custom behavior like node addition through shortcuts.
				**Note:** This method suppresses any other connection request signals apart from `connection_drag_ended`.

### `get_attached_nodes_of_frame(frame: StringName)`

Returns an array of node names that are attached to the [GraphFrame](class_graphframe.md) with the given name.

### `get_closest_connection_at_point(point: Vector2, max_distance: float = 4.0) const`

Returns the closest connection to the given point in screen space. If no connection is found within `max_distance` pixels, an empty [Dictionary](class_dictionary.md) is returned.
				A connection is represented as a [Dictionary](class_dictionary.md) in the form of:
				
{
					from_node: StringName,
					from_port: int,
					to_node: StringName,
					to_port: int,
					keep_alive: bool
				}

				For example, getting a connection at a given mouse position can be achieved like this:
				

```gdscript
var connection = get_closest_connection_at_point(mouse_event.get_position())
```

### `get_connection_count(from_node: StringName, from_port: int)`

Returns the number of connections from `from_port` of `from_node`.

### `get_connection_line(from_node: Vector2, to_node: Vector2) const`

Returns the points which would make up a connection between `from_node` and `to_node`.

### `get_connection_list_from_node(node: StringName) const`

Returns an [Array](class_array.md) containing a list of all connections for `node`.
				A connection is represented as a [Dictionary](class_dictionary.md) in the form of:
				
{
					from_node: StringName,
					from_port: int,
					to_node: StringName,
					to_port: int,
					keep_alive: bool
				}

				**Example:** Get all connections on a specific port:
				
func get_connection_list_from_port(node, port):
					var connections = get_connection_list_from_node(node)
					var result = []
					for connection in connections:
						var dict = {}
						if connection["from_node"] == node and connection["from_port"] == port:
							dict["node"] = connection["to_node"]
							dict["port"] = connection["to_port"]
							dict["type"] = "left"
							result.push_back(dict)
						elif connection["to_node"] == node and connection["to_port"] == port:
							dict["node"] = connection["from_node"]
							dict["port"] = connection["from_port"]
							dict["type"] = "right"
							result.push_back(dict)
					return result

### `get_connections_intersecting_with_rect(rect: Rect2) const`

Returns an [Array](class_array.md) containing the list of connections that intersect with the given [Rect2](class_rect2.md).
				A connection is represented as a [Dictionary](class_dictionary.md) in the form of:
				
{
					from_node: StringName,
					from_port: int,
					to_node: StringName,
					to_port: int,
					keep_alive: bool
				}

### `get_element_frame(element: StringName)`

Returns the [GraphFrame](class_graphframe.md) that contains the [GraphElement](class_graphelement.md) with the given name.

### `get_menu_hbox()`

Gets the [HBoxContainer](class_hboxcontainer.md) that contains the zooming and grid snap controls in the top left of the graph. You can use this method to reposition the toolbar or to add your own custom controls to it.
				**Warning:** This is a required internal node, removing and freeing it may cause a crash. If you wish to hide it or any of its children, use their `CanvasItem.visible` property.

### `is_node_connected(from_node: StringName, from_port: int, to_node: StringName, to_port: int)`

Returns `true` if the `from_port` of the `from_node` [GraphNode](class_graphnode.md) is connected to the `to_port` of the `to_node` [GraphNode](class_graphnode.md).

### `is_valid_connection_type(from_type: int, to_type: int) const`

Returns whether it's possible to make a connection between two different port types. The port type is defined individually for the left and the right port of each slot with the `GraphNode.set_slot` method.
				See also `add_valid_connection_type` and `remove_valid_connection_type`.

### `remove_valid_connection_type(from_type: int, to_type: int)`

Disallows the connection between two different port types previously allowed by `add_valid_connection_type`. The port type is defined individually for the left and the right port of each slot with the `GraphNode.set_slot` method.
				See also `is_valid_connection_type`.

### `remove_valid_left_disconnect_type(type: int)`

Disallows to disconnect nodes when dragging from the left port of the [GraphNode](class_graphnode.md)'s slot if it has the specified type. Use this to disable a disconnection previously allowed with `add_valid_left_disconnect_type`.

### `remove_valid_right_disconnect_type(type: int)`

Disallows to disconnect nodes when dragging from the right port of the [GraphNode](class_graphnode.md)'s slot if it has the specified type. Use this to disable a disconnection previously allowed with `add_valid_right_disconnect_type`.

### `set_connection_activity(from_node: StringName, from_port: int, to_node: StringName, to_port: int, amount: float)`

Sets the coloration of the connection between `from_node`'s `from_port` and `to_node`'s `to_port` with the color provided in the `activity` theme property. The color is linearly interpolated between the connection color and the activity color using `amount` as weight.

### `set_selected(node: Node)`

Sets the specified `node` as the one selected.

# VisualShaderNodeGroupBase

> **Bólú Engine (AXIM-OS) Class Reference** — [All Classes](README.md) | [Bólú Docs](../ARCHITECTURE.md)

**Inherits:** [VisualShaderNodeResizableBase](class_visualshadernoderesizablebase.md)

**Base class for a family of nodes with variable number of input and output ports within the visual shader graph.**

## Description

Currently, has no direct usage, use the derived classes instead.

## Methods

| Return | Signature |
| :--- | :--- |
| `void` | `add_input_port(id: int, type: int, name: String)` |
| `void` | `add_output_port(id: int, type: int, name: String)` |
| `void` | `clear_input_ports()` |
| `void` | `clear_output_ports()` |
| [int](class_int.md) | `get_free_input_port_id() const` |
| [int](class_int.md) | `get_free_output_port_id() const` |
| [int](class_int.md) | `get_input_port_count() const` |
| [String](class_string.md) | `get_inputs() const` |
| [int](class_int.md) | `get_output_port_count() const` |
| [String](class_string.md) | `get_outputs() const` |
| [bool](class_bool.md) | `has_input_port(id: int) const` |
| [bool](class_bool.md) | `has_output_port(id: int) const` |
| [bool](class_bool.md) | `is_valid_port_name(name: String) const` |
| `void` | `remove_input_port(id: int)` |
| `void` | `remove_output_port(id: int)` |
| `void` | `set_input_port_name(id: int, name: String)` |
| `void` | `set_input_port_type(id: int, type: int)` |
| `void` | `set_inputs(inputs: String)` |
| `void` | `set_output_port_name(id: int, name: String)` |
| `void` | `set_output_port_type(id: int, type: int)` |
| `void` | `set_outputs(outputs: String)` |

## Method Descriptions

### `add_input_port(id: int, type: int, name: String)`

Adds an input port with the specified `type` (see `VisualShaderNode.PortType`) and `name`.

### `add_output_port(id: int, type: int, name: String)`

Adds an output port with the specified `type` (see `VisualShaderNode.PortType`) and `name`.

### `clear_input_ports()`

Removes all previously specified input ports.

### `clear_output_ports()`

Removes all previously specified output ports.

### `get_free_input_port_id() const`

Returns a free input port ID which can be used in `add_input_port`.

### `get_free_output_port_id() const`

Returns a free output port ID which can be used in `add_output_port`.

### `get_input_port_count() const`

Returns the number of input ports in use. Alternative for `get_free_input_port_id`.

### `get_inputs() const`

Returns a [String](class_string.md) description of the input ports as a colon-separated list using the format `id,type,name;` (see `add_input_port`).

### `get_output_port_count() const`

Returns the number of output ports in use. Alternative for `get_free_output_port_id`.

### `get_outputs() const`

Returns a [String](class_string.md) description of the output ports as a colon-separated list using the format `id,type,name;` (see `add_output_port`).

### `has_input_port(id: int) const`

Returns `true` if the specified input port exists.

### `has_output_port(id: int) const`

Returns `true` if the specified output port exists.

### `is_valid_port_name(name: String) const`

Returns `true` if the specified port name does not override an existed port name and is valid within the shader.

### `remove_input_port(id: int)`

Removes the specified input port.

### `remove_output_port(id: int)`

Removes the specified output port.

### `set_input_port_name(id: int, name: String)`

Renames the specified input port.

### `set_input_port_type(id: int, type: int)`

Sets the specified input port's type (see `VisualShaderNode.PortType`).

### `set_inputs(inputs: String)`

Defines all input ports using a [String](class_string.md) formatted as a colon-separated list: `id,type,name;` (see `add_input_port`).

### `set_output_port_name(id: int, name: String)`

Renames the specified output port.

### `set_output_port_type(id: int, type: int)`

Sets the specified output port's type (see `VisualShaderNode.PortType`).

### `set_outputs(outputs: String)`

Defines all output ports using a [String](class_string.md) formatted as a colon-separated list: `id,type,name;` (see `add_output_port`).
